---
name: new-step
description: Starts a roadmap step from CLAUDE.md - branch, failing tests first, code, review, PR. Use when starting a new roadmap step or feature.
---
# Start a roadmap step

1. Read the step in the Roadmap section of CLAUDE.md, especially its "Done when" criterion, and the "Open questions" tied to it. Ask the human about any open question before coding.
2. Plan in plan mode first; wait for the human to approve the plan.
3. Create the branch `feature/<short-name>` from an up-to-date `main`.
4. Write the test(s) that express the "Done when" criterion first. Run `make tests_run` and show that they fail, with the exact output.
5. Write the minimal code to make them pass, then run the whole suite (`make re && make tests_run`).
6. Run the `reviewer` agent, handle its BLOCKING and SHOULD FIX points, and explain the ones you reject.
7. Push the branch and open a PR with `gh pr create --base main`.
8. Summarize for the human: what changed, how to check the "Done when" criterion by hand, what was not tested.
9. Never merge: the human reviews and squash-merges.
