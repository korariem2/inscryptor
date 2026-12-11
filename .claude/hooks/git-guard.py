"""PreToolUse hook on Bash: refuses the commands forbidden by CLAUDE.md.

Claude Code sends the tool call as JSON on stdin.
Exit code 2: the command is blocked and the message on stderr goes back to the agent.
Exit code 0: the command is allowed.

Only the leading command of each segment (split on ; & | ( ) and newlines) is
checked, so `echo "git push origin main"` is not blocked.

GIT_GUARD_BRANCH overrides the current branch name (used by the tests).
"""
import json
import os
import shlex
import subprocess
import sys

ENV_READERS = {"cat", "less", "more", "head", "tail", "grep", "source", ".",
               "bat", "nl", "strings", "xxd", "od"}
GIT_OPTS_WITH_ARG = {"-C", "-c", "--git-dir", "--work-tree"}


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
    lexer = shlex.shlex(command, posix=True, punctuation_chars=";&|()")
    lexer.whitespace_split = True
    lexer.commenters = ""
    segments, current = [], []
    for token in lexer:
        if token and all(ch in ";&|()" for ch in token):
            if current:
                segments.append(current)
            current = []
        else:
            current.append(token)
    if current:
        segments.append(current)
    return segments


def strip_prefix(tokens):
    i = 0
    while i < len(tokens) and ("=" in tokens[i] and not tokens[i].startswith("-")
                               or tokens[i] in ("sudo", "env", "command", "exec")):
        i += 1
    return tokens[i:]


def git_subcommand(tokens):
    """Return (subcommand, args) for a git command, skipping global options."""
    i = 1
    while i < len(tokens) and tokens[i].startswith("-"):
        i += 2 if tokens[i] in GIT_OPTS_WITH_ARG else 1
    if i >= len(tokens):
        return None, []
    return tokens[i], tokens[i + 1:]


def is_force(arg):
    if arg in ("--force", "-f") or arg.startswith("--force-with-lease"):
        return True
    if arg.startswith("-") and not arg.startswith("--") and "f" in arg[1:]:
        return True
    return arg.startswith("+") and len(arg) > 1


def targets_main(arg):
    dest = arg.lstrip("+").split(":")[-1]
    return dest in ("main", "refs/heads/main")


def check_push(args):
    if any(is_force(a) for a in args):
        return "no git push --force (CLAUDE.md, Guards)"
    positional = [a for a in args if not a.startswith("-")]
    if any(targets_main(a) for a in positional[1:]):
        return "no push to main: push a feature/fix/docs/chore branch and open a PR"
    if len(positional) <= 1 and current_branch() == "main":
        return "no push from main: create a branch and open a PR"
    return None


def check_git(tokens):
    sub, args = git_subcommand(tokens)
    if sub == "push":
        return check_push(args)
    if sub == "merge" and current_branch() == "main":
        return "no merge into main: only the human merges, through a PR"
    return None


def is_env_file(token):
    name = os.path.basename(token)
    if name == ".env.example":
        return False
    return name == ".env" or name.startswith(".env.")


def check_env(tokens):
    if tokens and tokens[0] in ENV_READERS:
        if any(is_env_file(t) for t in tokens[1:]):
            return "never read a .env file (CLAUDE.md, Guards)"
    for prev, tok in zip(tokens, tokens[1:]):
        if prev == "<" and is_env_file(tok):
            return "never read a .env file (CLAUDE.md, Guards)"
    return None


def check_segment(tokens):
    tokens = strip_prefix(tokens)
    if not tokens:
        return None
    if tokens[0] == "git":
        return check_git(tokens)
    if tokens[0] == "gh" and tokens[1:3] == ["pr", "merge"]:
        return "no gh pr merge: only the human merges into main"
    return check_env(tokens)


def main():
    try:
        payload = json.load(sys.stdin)
    except json.JSONDecodeError as err:
        print(f"git-guard: invalid hook input: {err}", file=sys.stderr)
        return 1
    command = payload.get("tool_input", {}).get("command", "")
    try:
        segments = split_segments(command)
    except ValueError:
        segments = [command.split()]
    for tokens in segments:
        reason = check_segment(tokens)
        if reason:
            print(f"Blocked by git-guard hook: {reason}.", file=sys.stderr)
            return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
