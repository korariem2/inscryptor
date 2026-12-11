#!/usr/bin/env bash
# Checks the git-guard hook: blocked commands exit 2, allowed ones exit 0.
# GIT_GUARD_BRANCH fakes the current branch so the result does not depend on it.

HOOK="$(dirname "$0")/../.claude/hooks/git-guard.py"
fails=0
total=0

check() {
    local expected="$1" branch="$2" cmd="$3"
    local input got
    input=$(python3 -c 'import json, sys; print(json.dumps({"tool_input": {"command": sys.argv[1]}}))' "$cmd")
    echo "$input" | GIT_GUARD_BRANCH="$branch" python3 "$HOOK" 2>/dev/null
    got=$?
    total=$((total + 1))
    if [ "$got" -ne "$expected" ]; then
        echo "FAIL: [$branch] '$cmd' -> exit $got, expected $expected"
        fails=$((fails + 1))
    fi
}

# Blocked
check 2 feature/x "git push origin main"
check 2 feature/x "git push origin HEAD:main"
check 2 feature/x "git push --force origin feature/x"
check 2 feature/x "git push -f"
check 2 feature/x "git push --force-with-lease origin feature/x"
check 2 feature/x "git push origin +feature/x"
check 2 main      "git push"
check 2 main      "git push origin"
check 2 main      "git merge feature/x"
check 2 feature/x "gh pr merge 3 --squash"
check 2 feature/x "cat .env"
check 2 feature/x "cd src && cat ../.env.local"
check 2 feature/x "grep KEY < .env"
check 2 feature/x "make && git push origin main"
check 2 feature/x $'make\ngit push origin main'
check 2 feature/x "git checkout main && git merge feature/x"
check 2 feature/x "git switch main; git push"
check 2 main      "git push origin HEAD"
check 2 feature/x "git push --all"
check 2 feature/x "git push --mirror origin"
check 2 feature/x "/usr/bin/git push origin main"
check 2 feature/x "bash -c 'git push origin main'"
check 2 feature/x "env -i git push origin main"
check 2 feature/x "timeout 10 git push origin main"
check 2 feature/x "sed -n p .env"
check 2 feature/x "cp .env /tmp/copy"
check 2 feature/x "base64 config/.env"

# Allowed (including false positives to avoid)
check 0 feature/x "git status"
check 0 feature/x "git push -u origin feature/x"
check 0 feature/x "git push"
check 0 feature/x "git merge main"
check 0 main      "git pull --ff-only"
check 0 feature/x "cat .env.example"
check 0 feature/x "echo \"git push origin main\""
check 0 feature/x "gh pr create --base main"
check 0 feature/x "ls -a"
check 0 feature/x "grep -n .env .gitignore"
check 0 feature/x "git checkout -b feature/y && git push -u origin feature/y"
check 0 feature/x $'git commit -m "title\n\ngit push origin main"'

# Bad hook input must block, not let the command through
for bad in 'not json' '[1, 2]'; do
    echo "$bad" | python3 "$HOOK" 2>/dev/null
    got=$?
    total=$((total + 1))
    if [ "$got" -ne 2 ]; then
        echo "FAIL: bad input '$bad' -> exit $got, expected 2"
        fails=$((fails + 1))
    fi
done

echo "git-guard: $((total - fails))/$total checks passed"
[ "$fails" -eq 0 ]
