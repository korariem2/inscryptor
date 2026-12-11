"""PreToolUse hook on Bash: refuses the commands forbidden by CLAUDE.md.

Claude Code sends the tool call as JSON on stdin.
Exit code 2: the command is blocked and the message on stderr goes back to the agent.
Exit code 0: the command is allowed.

The command is split into segments on ; & | ( ) and newlines (outside quotes),
and only the leading command of each segment is checked, so
`echo "git push origin main"` is not blocked. `bash -c "..."` is checked
recursively. A `git checkout`/`git switch` in an earlier segment changes the
branch seen by the later ones.

GIT_GUARD_BRANCH overrides the current branch name (used by the tests).
"""
import json
import os
import shlex
import subprocess
import sys

SEPARATORS = ";&|()\n"
ENV_READERS = {"cat", "less", "more", "head", "tail", "grep", "egrep", "rg",
               "source", ".", "bat", "nl", "strings", "xxd", "od", "sed",
               "awk", "cut", "sort", "uniq", "diff", "cp", "mv", "base64",
               "vi", "vim", "nano", "emacs", "tac", "rev", "python3", "python"}
PATTERN_FIRST = {"grep", "egrep", "rg"}
SHELLS = {"bash", "sh", "zsh", "dash"}
WRAPPERS = {"sudo", "command", "exec", "time", "nohup", "nice"}
GIT_OPTS_WITH_ARG = {"-C", "-c", "--git-dir", "--work-tree"}
MAIN_NAMES = ("main", "refs/heads/main")


class Blocked(Exception):
    pass


def current_branch():
    forced = os.environ.get("GIT_GUARD_BRANCH")
    if forced is not None:
        return forced
    try:
        out = subprocess.run(["git", "rev-parse", "--abbrev-ref", "HEAD"],
                             capture_output=True, text=True, check=False)
        return out.stdout.strip()
    except OSError:
        return ""


def split_segments(command):
    lexer = shlex.shlex(command, posix=True, punctuation_chars=SEPARATORS)
    lexer.whitespace = " \t\r"
    lexer.whitespace_split = True
    lexer.commenters = ""
    segments, current = [], []
    for token in lexer:
        if token and all(ch in SEPARATORS for ch in token):
            if current:
                segments.append(current)
            current = []
        else:
            current.append(token)
    if current:
        segments.append(current)
    return segments


def skip_options(tokens, with_arg=()):
    i = 0
    while i < len(tokens) and tokens[i].startswith("-"):
        i += 2 if tokens[i] in with_arg else 1
    return tokens[i:]


def strip_prefix(tokens):
    """Drop VAR=value, env, timeout and other wrappers before the command."""
    while tokens:
        name = os.path.basename(tokens[0])
        if "=" in tokens[0] and not tokens[0].startswith("-"):
            tokens = tokens[1:]
        elif name == "env":
            tokens = skip_options(tokens[1:], {"-u", "-C", "-S"})
        elif name == "timeout":
            tokens = skip_options(tokens[1:], {"-s", "-k"})[1:]
        elif name in WRAPPERS:
            tokens = skip_options(tokens[1:])
        else:
            return tokens
    return tokens


def git_subcommand(tokens):
    """Return (subcommand, args) for a git command, skipping global options."""
    rest = skip_options(tokens[1:], GIT_OPTS_WITH_ARG)
    if not rest:
        return None, []
    return rest[0], rest[1:]


def is_force(arg):
    if arg in ("--force", "-f") or arg.startswith("--force-with-lease"):
        return True
    if arg.startswith("-") and not arg.startswith("--") and "f" in arg[1:]:
        return True
    return arg.startswith("+") and len(arg) > 1


def targets_main(arg, branch):
    dest = arg.lstrip("+").split(":")[-1]
    if dest in ("HEAD", "@", ""):
        return branch == "main"
    return dest in MAIN_NAMES


def check_push(args, branch):
    if any(is_force(a) for a in args):
        raise Blocked("no git push --force (CLAUDE.md, Guards)")
    if "--all" in args or "--mirror" in args:
        raise Blocked("no git push --all/--mirror: push one feature branch")
    positional = [a for a in args if not a.startswith("-")]
    if any(targets_main(a, branch) for a in positional[1:]):
        raise Blocked("no push to main: push a feature/fix/docs/chore "
                      "branch and open a PR")
    if len(positional) <= 1 and branch == "main":
        raise Blocked("no push from main: create a branch and open a PR")


def switched_branch(args, branch):
    """Branch after `git checkout`/`git switch` with these args."""
    if "--" in args:
        return branch
    positional = skip_options(args, {"-b", "-B", "-c", "-C"})
    created = [args[i + 1] for i, a in enumerate(args[:-1])
               if a in ("-b", "-B", "-c", "-C")]
    if created:
        return created[0]
    return positional[0] if positional else branch


def check_git(tokens, branch):
    sub, args = git_subcommand(tokens)
    if sub == "push":
        check_push(args, branch)
    elif sub == "merge" and branch == "main":
        raise Blocked("no merge into main: only the human merges, "
                      "through a PR")
    elif sub in ("checkout", "switch"):
        return switched_branch(args, branch)
    return branch


def is_env_file(token):
    name = os.path.basename(token)
    if name == ".env.example":
        return False
    return name == ".env" or name.startswith(".env.")


def check_env(name, args):
    if name in ENV_READERS:
        files = [a for a in args if not a.startswith("-")]
        if name in PATTERN_FIRST:
            files = files[1:]
        if any(is_env_file(f) for f in files):
            raise Blocked("never read a .env file (CLAUDE.md, Guards)")
    for prev, tok in zip(args, args[1:]):
        if prev == "<" and is_env_file(tok):
            raise Blocked("never read a .env file (CLAUDE.md, Guards)")


def check_segment(tokens, branch):
    tokens = strip_prefix(tokens)
    if not tokens:
        return branch
    name = os.path.basename(tokens[0])
    if name in SHELLS and "-c" in tokens[1:-1]:
        return check_command(tokens[tokens.index("-c") + 1], branch)
    if name == "git":
        return check_git(tokens, branch)
    if name == "gh" and tokens[1:3] == ["pr", "merge"]:
        raise Blocked("no gh pr merge: only the human merges into main")
    check_env(name, tokens[1:])
    return branch


def check_command(command, branch):
    try:
        segments = split_segments(command)
    except ValueError:
        segments = [command.split()]
    for tokens in segments:
        branch = check_segment(tokens, branch)
    return branch


def read_command():
    try:
        payload = json.load(sys.stdin)
        command = payload["tool_input"]["command"]
    except (json.JSONDecodeError, KeyError, TypeError) as err:
        raise Blocked(f"unreadable hook input ({err!r}), refusing to guess")
    if not isinstance(command, str):
        raise Blocked("hook input command is not text")
    return command


def main():
    try:
        check_command(read_command(), current_branch())
    except Blocked as reason:
        print(f"Blocked by git-guard hook: {reason}.", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
