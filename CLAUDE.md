# CLAUDE.md - Inscryptor

## Context
Inscryptor is a desktop companion app for people who play Inscryption in real life (physical cards, mat, bell, scale) and want to host runs.
The UI is for the **host** only. The **player** plays at the table; the host records each move in the app.
The app holds the rules: it resolves attacks, tracks the scale, builds a fair opening hand, and warns the host when a recorded move is illegal. The goal is to save the host time.
This is a prototype: a terminal (text) UI now, ported to Unity (3D) later. The game logic must stay UI-free so it can be ported.
Origin: Epitech workshop "Vibecoding" (subject: `docs/Workshop_vibecoding.pdf`).

## Glossary
- **Host**: the person using the app; controls the opponent side.
- **Player**: the person playing at the table.
- **Run**: a sequence of battles and events for one player, with a deck, items, teeth and lives.
- **Stock**: the physical items the host owns (cards, mat, bell, scale...), with quantities.
- **Availability**: stock quantity minus copies already in use (player deck, host side). Example: 2 Stoats in stock, 1 in the player's deck -> availability 1.
- **Teeth**: the run's currency.

## Game rules (source of truth for the code)
- **Board**: 4 lanes per side. The host side also has a queue row, one slot per lane, in front of nothing.
- **Decks**: the player has a main deck and a side deck of 10 Squirrels (0 cost, 0 ATK, 1 HP).
- **Fair hand**: the opening hand is 1 Squirrel from the side deck + 3 cards from the main deck. It is guaranteed to hold at least one playable card if the main deck has one. Playable means it costs 1 blood or nothing; bone-cost cards do not count (bones start at 0).
- **Battle start**: the host setup phase comes first: the host places cards in the queue or the front row. Then the player's first turn.
- **Player turn**: draw 1 card from the main deck or the side deck (player's choice), on every turn including the first; play cards; ring the bell. The player's cards then attack, lane 1 to lane 4.
- **Draws**: the app keeps the main deck shuffled and picks the drawn card; the host hands over the physical card it names. Drawing from an empty deck is refused.
- **Starvation**: at the start of a player turn where both decks are empty, there is no draw; a Starvation card (built into the app, never in stock) appears on the host side: in the queue of the first lane with a free queue slot, else in the first free front slot, else nowhere. The first one is 1 ATK / 1 HP, each next one has +1 ATK.
- **Host turn**: queued cards move into the front row when their lane is empty; the host places new cards into the queue or the front row (by hand, no cost paid); the host's cards attack, lane 1 to lane 4.
- **Costs**: blood is paid by sacrificing cards of your own on the board (1 card = 1 blood); it is never stored. The new card may go in a sacrificed card's lane. Bones are gained when one of the player's cards dies (1 per card) and kept for the whole battle. Host cards cost nothing and give no bones.
- **Attacks**: a card deals its ATK to the opposing card in its lane; if the lane is empty, the damage goes to the scale. Extra damage beyond a card's HP is lost. A card at 0 HP dies. A 0-ATK card does not attack.
- **Scale**: one shared balance starting at 0. The battle ends the moment it tips 5 or more toward one side (remaining attacks are skipped); that side loses.
- **Lives**: a run starts with 2 lives. Losing a battle costs 1 life. 0 lives ends the run.
- **Runs**: a new run starts with the deck and items of `data/starter-deck.json`, 0 teeth and 2 lives. A battle uses a copy of the run's deck and items. When it ends, the run's items become what is left in the battle (used items are gone); a lost battle costs 1 life; a won battle gives 1 tooth per point the scale went past 5 (scale 7 -> 2 teeth). A log line says so (`Run: battle lost, 1 life left.`, `Run: battle won, +2 teeth.`). Deck edits made during a battle apply from the next battle.
- **Deck copies**: the same limits as `data/cards.json`: name of 1-31 printable ASCII characters, ATK 0-99, HP 1-99, cost 0 if free, else 1-99. Teeth stay between 0 and 9999.
- **Stock and availability**: the stock is the host's physical inventory, in host-defined categories. An entry is a base card, one of the 4 items, or free text ("Mat", "Bell"; counted, never capped). Availability = stock quantity minus copies in use. Cards in use: same id in the run's deck, plus host cards on the board and in the queue during a battle; for Squirrels also the 10 of the side deck and the ones Squirrel Bottle added this battle. Items in use: the copies the run holds. Caps apply once the stock holds at least one card entry (cards) or one item entry (items); then a card or item without an entry has 0 available. With card caps, a battle cannot start without 10 Squirrels available, and Squirrel Bottle needs one more (else it is an error). A stock quantity cannot go below what is in use; a loaded save that uses more than the stock is accepted with a warning. The stock is kept in `saves/stock.json`, saved after every edit; a broken file stops the launch with exit 84.
- **Between battles**: no battle runs at launch or after one ends; the Battle tab's `n` starts one. Events and stock edits are refused while a battle is in progress.
- **Saves**: named, `saves/<name>.json` (1-32 letters, digits, `-`, `_`). A save holds the run only (deck, items, teeth, lives), never the battle in progress; loading a save (or ending the run) during a battle drops that battle with no life lost, and the status says so; `n` starts the next one.
- **Rule warnings**: an illegal move shows a warning; the host may override it. A setting turns warnings off (moves then apply without a warning). An overridden move's log line ends with `[override]`.
  - Warnings (overridable): not enough blood or bones, more sacrifices than needed, playing before drawing, drawing twice in a turn, acting out of turn (drawing, playing, placing or using an item), a second Hourglass while one is active.
  - Errors (never applied, even with override): bad lane or hand position, target lane occupied, drawing from an empty deck, using an item not held, holding a 4th item, ending a turn that is not yours (ringing the bell outside the player's turn, ending the host turn outside the host's turn), any move after the battle ended.
- **Battle log**: every resolved action prints a line. Every card is written with its side, e.g. `Lane 4 Stoat (player) attacked Lane 4 Cat (host) for 2 damage!`.

### Sigils (proof of concept, these 8 only)
- **Airborne**: attacks the scale directly, ignoring the opposing card, unless that card has Mighty Leap.
- **Mighty Leap**: blocks Airborne attacks: the Airborne attacker hits this card instead.
- **Touch of Death**: kills any card it deals damage to.
- **Fledgling**: at the start of its owner's next turn after the one it was placed in (host: front row only), becomes its evolved form (defined in the card data) with that card's full stats. A card with no evolved form becomes its Elder form instead: "Elder <name>" (cut to 31 characters), +1 ATK, +2 HP, at full health, without Fledgling. A host card becomes its evolved form only if the stock has a copy of it available; otherwise it becomes its Elder form.
- **Bifurcated Strike**: attacks the two diagonal lanes instead of the lane in front (only one in lane 1 or 4).
- **Worthy Sacrifice**: counts as 3 blood when sacrificed.
- **Many Lives**: does not die when sacrificed (its lane stays occupied).
- **Bone King**: gives 4 bones instead of 1 when it dies.

### Items (proof of concept, these 4 only; the player holds 3 at most)
- **Pliers**: deal 1 damage to the scale, against the host.
- **Hourglass**: the host skips their next turn entirely (no queue move, no placement, no attack).
- **Squirrel Bottle**: add a Squirrel to the player's hand.
- **Scissors**: destroy one host card in the front row (not in the queue).

### Events (in an Events tab; a map will replace it later)
- **Sacrifice**: pick a donor card and a receiver; the receiver gains the donor's sigils; the donor leaves the deck for good. A donor with no sigils, or the same card twice, is refused.
- **Campfire**: once between two battles (a visit counts once a card is upgraded). Give a card +1 ATK or +1 HP. Can be repeated on the same card: the first upgrade of a card in a visit is safe, each further one in the same visit has a 1 in 2 chance (seeded) of destroying it. 99 is the cap; the last card of the deck cannot be put at risk.
- **Items**: the player picks 1 item out of 3 different kinds picked at random (seeded) among the kinds with a copy available (fewer if fewer are available). The offer stays the same until an item is taken or the next battle starts. Refused when the player already holds 3 items.
- **Duplicate**: add a copy of a deck card (as it is now, edits included) to the deck. If the stock has no copy available, the player gets 3 teeth instead.
- **Merge**: fuse two copies of the same card (same id) into one: ATK and HP are added (capped at 99), sigils are combined; the first copy keeps its name and cost, the second leaves the deck.

## MVP features
1. **Battle tab**: run a battle against the host side, with fair hand, moves, attacks, scale, sigils, items, rule warnings and the battle log.
2. **Deck tab**: edit the player's deck (add cards from stock, remove cards, edit name, ATK, HP, cost, sigils of the deck's copy, reset a copy; never the base card).
3. **Inventory tab**: show items, teeth, the deck (read-only), lives. The host can end the run, or save it and load it later.
4. **Events tab**: the 5 events above.
5. **Stock tab**: host-defined categories, items with quantities, availability. Deck and host cards are capped by availability: a card with no copy available cannot be placed.
6. **Settings**: rule warnings on/off.

### Tabs: layout and keys
- Battle layout: top bar (tabs, lives, teeth, turn, phase, scale, bones); host queue, host front and player rows of full cards; the hand as full cards (4 visible, scrolling), with the numbered items on its title row; the log on the right, with the seed in its title; a status line and a key help line at the bottom.
- Global keys: `Tab` next tab (Battle, Deck, Inventory, Events, Stock, Settings), `q` quit (`y` confirms), `Esc` cancels a prompt.
- Battle keys: `Left/Right` hand cursor; `d` draw then `m`/`s`; `p` play -> `1-4` lane -> `1-4` toggle sacrifices -> `Enter`; `b` bell; `i` item -> `1-3` -> (Scissors) `1-4`; `h` host place -> `Up/Down` + `Enter` -> `f`/`u` front/queue -> `1-4`; `e` end host turn or setup; no battle in progress: `n` starts one (a new run first if 0 lives). Warning popup: `o` override, any other key cancels.
- Deck keys: `Up/Down` select a copy; `a` add -> `Up/Down` + `Enter` in the catalog; `x` remove, `r` reset (`y` confirms); `e` edit -> `n` name (type, `Enter`) / `a` ATK, `h` HP (type a number, `Enter`) / `c` cost -> `b` blood, `o` bones, `f` free -> number / `s` sigils -> `1-8` toggle, `Enter`.
- Inventory keys: `+`/`-` teeth; `s` save -> type a name, `Enter` (an existing save is replaced); `l` load -> `Up/Down` + `Enter` -> `y` confirms; `x` end run -> `y` confirms (a new run starts from the starter deck).
- Events keys: `1` Sacrifice, `2` Campfire, `3` Items, `4` Duplicate, `5` Merge; in a deck list `Up/Down` + `Enter` picks a card. Sacrifice: donor -> receiver -> `y`. Campfire: card -> `a` +1 ATK / `h` +1 HP, again `a`/`h` (risky) or `Enter` to leave. Items: `1-3` takes one. Duplicate: card. Merge: card -> other copy -> `y`.
- Stock keys: `Up/Down` select a row; `k` new category; `a` new entry in the row's category -> `c` card (catalog) / `i` item (`1-4`) / `o` other (type a name) -> quantity; `+`/`-` quantity; `x` remove an entry or an empty category (`y` confirms); `r` rename a category.
- Settings keys: `w` toggles warnings.

### Card display (text only for now)
Fixed width of 25 characters. Names longer than the space end with `..`. No portraits: the portrait area stays blank. Cost is shown as `[1 BLD]`, `[3 BNS]` or `[FREE]`. Sigils are listed comma-separated on two lines (`Airborne, Mighty Leap`), cut with `..` past that.
```
+-----------------------+
| STOAT          [1 BLD]|
+-----------------------+
|                       |
|                       |
|                       |
|                       |
|                       |
+-----------------------+
|   [ No Sigils ]       |
|                       |
|  1                 3  |
| ATK               HP  |
+-----------------------+
```

## Non-goals
Do not build or suggest these unless asked:
- Versus mode, online multiplayer, any server or network code.
- The map (the Events tab stands in for it).
- Customization (custom cards, events, items, areas, bosses).
- Pictures and portraits, image upload.
- Kaycee's Mod decks and rules.
- Opponent AI or scripted encounters: the host places host cards by hand.
- Replacing an unavailable card with a similar one.
- 3D, Unity, any graphical UI beyond the terminal.
- User accounts.

## Technical constraints
- Language: C (C11), compiled with `gcc -Wall -Wextra -Werror`.
- UI: ncurses (terminal UI).
- Libraries allowed: libc, ncurses, Criterion (tests), cJSON (vendored in `lib/cjson/`, MIT license). Nothing else without asking.
- Architecture: `src/core/` holds all game rules, with no ncurses and no file I/O; `src/ui/` holds ncurses code; `src/io/` handles JSON load and save. Tests target `src/core/`, `src/io/` and the UI state machine `src/ui/battle-input.c` (which never includes ncurses); the ncurses drawing code is checked by the demo.
- Data: JSON files. `data/cards.json` = seed of base cards (committed, the host reviews it). `data/starter-deck.json` = the deck and items used by the Battle tab until Step 4 brings runs. Saves and stock go to `saves/` (git-ignored).
- Randomness (fair hand, shuffles, campfire risk) goes through a seeded random generator so tests are reproducible.
- Build: `make` produces `./inscryptor`. Also `make clean`, `make fclean`, `make re`.
- Run: `./inscryptor` (Battle tab needs a terminal of at least 160 x 63 characters; smaller shows a message).
- Tests: `make tests_run` (Criterion). Must pass before any PR.
- Target: Linux first.

## Style
- English everywhere: code, comments, docs, UI text.
- File and folder names in kebab-case (C source files included, e.g. `fair-hand.c`).
- No emoji anywhere: code, commits, docs.
- No silent failure: every error gives the host a clear message.
- Light Epitech style for C code: the Epitech header comment in every `.c`/`.h`/`Makefile`, snake_case identifiers, function bodies of 20 lines max. No other Epitech rule. Vendored code (`lib/`) is exempt.
- Errors exit with code 84.

## Workflow
- `main`: never commit or push directly. One branch per change: `feature/...`, `fix/...`, `docs/...`, `chore/...`.
- Commits follow Conventional Commits (`feat:`, `fix:`, `test:`, `docs:`, `chore:`). Each commit builds with `make` with no warnings.
- For each change: first a test that fails (show its output), then the code, then the full test suite.
- Only the human merges into `main`, as a squash merge, after reading the diff.
- Priorities: 1. red tests on `main`; 2. the current roadmap step; 3. the rest.
- One roadmap step = one branch and one PR. Do not start the next step until a human has checked the current one.
- If time runs out, cut in this order: Stock, then Events, then Decks. Battles are never cut.
- CI (GitHub Actions), on PRs to `main` only: `make`, then `make tests_run`.

## Tools: when to use them
- After any code change, before the PR: run the `reviewer` agent and handle its findings.
- To start a roadmap step: use the `new-step` skill.
- Hook `.claude/hooks/git-guard.py` (runs before each shell command): blocks pushing to `main`, `git push --force`, merging into `main`, and reading `.env` files.
- An instruction given twice in a conversation is written here, under Decisions, with its date.

## Guards
- Never read, display or commit a `.env` file or a secret.
- Never run `git push --force`, and never merge into `main`.
- Ask before adding a dependency; check its license.
- No real personal data in examples, tests or logs.

## Roadmap

### Step 1: Foundation and tooling
- Goal: the project builds, tests run, the guard rails are in place, cards load and print.
- Deliverables: `Makefile`, Criterion setup, CI workflow, `.claude/` (reviewer agent, new-step skill, git-guard hook, settings), vendored cJSON, card model in `src/core/`, `data/cards.json` seed (about 15 Act I cards), card text renderer.
- Done when: `make tests_run` passes; `./inscryptor --print-card stoat` prints the Stoat box exactly as in "Card display"; the hook test `echo '{"tool_input": {"command": "git push origin main"}}' | python3 .claude/hooks/git-guard.py; echo $?` prints a reason and `2`.

### Step 2: Battle engine (core, no UI)
- Goal: every rule in "Game rules" plus the 8 sigils and 4 items, as tested functions.
- Deliverables: `src/core/` battle state, fair hand, draw, play/sacrifice/cost checks, attack resolution, scale, sigils, items, rule warnings, log lines.
- Done when: `make tests_run` passes, with at least one test per rule, sigil and item, and a scripted battle test whose full log matches an expected text file line by line.

### Step 3: Battle tab (ncurses)
- Goal: the host runs a full battle from the terminal.
- Deliverables: tab shell, Battle tab (board, hands, scale, log pane, item use), warning popup with override, Settings tab (warnings on/off).
- Done when (manual demo): start a battle with the seed deck; the opening hand holds a playable card; play a Stoat in lane 1, ring the bell; the log shows the attack line and the scale moves; an illegal play shows a warning that can be overridden; with warnings off, it shows nothing.

### Step 4: Run, deck and inventory
- Goal: a battle is part of a run that can be saved and resumed.
- Deliverables: run state (deck, items, teeth, lives), Deck tab, Inventory tab, save/load in `saves/`, end run.
- Done when: `make tests_run` passes (including save then load giving an identical run); demo: edit a deck card's HP, lose a battle (lives 2 -> 1), save, quit, relaunch, load: deck, lives, items and teeth are unchanged.

### Step 5: Events, then stock
- Goal: the 5 events work; the stock caps what can be used.
- Deliverables: Events tab (Sacrifice, Campfire, Items, Duplicate, Merge); Stock tab (categories, quantities, availability); availability checks in the Deck tab and on host placement.
- Done when: `make tests_run` passes with tests for each event and for availability (2 Stoats in stock, 1 in the deck -> 1 available; 0 available -> the card cannot be placed, and Duplicate gives teeth instead).

## Open questions (to settle before the step that needs them)
- None at the moment.

## Decisions taken
- 11/12: Versus mode dropped from the prototype: it needs server and multiplayer work. (origin: host, review of the first CLAUDE.md)
- 11/12: Stack is C + ncurses + Criterion + cJSON, not TypeScript or CSFML: a language the host can review, and a terminal UI fits text cards and the battle log. (origin: host, after the agent's recommendation)
- 11/12: The app warns about illegal moves but the host can override, and warnings can be turned off. (origin: host)
- 11/12: Cards are capped by stock availability; an unavailable card simply does not appear. (origin: host)
- 11/12: Base cards come from a seed `data/cards.json` written by the agent and reviewed by the host. (origin: host, question 13)
- 11/12: Cut order if late: Stock, Events, Decks; Battles never. (origin: host)
- 11/12: Battle rules for Step 2: draw on turn 1, the app picks drawn cards, host setup phase, Starvation card when both decks are empty. (origin: host, Step 2 planning)
- 11/12: Proposed by the agent, accepted with the Step 2 plan: warning/error split, Fledgling timing, Bifurcated edges, Mighty Leap blocking, the battle ends the moment the scale hits 5. (origin: Step 2 plan)
- 11/12: After the Step 2 review: ending a turn that is not yours stays an error; a second Hourglass while one is active is a warning; Scissors cut the front row only; log lines name each card's side. (origin: host, reviewer findings)
- 11/12: Light Epitech style (header, snake_case, 20-line functions), nothing else from the Epitech norm. (origin: host, Step 1 planning)
- 15/12: Code style stays the light Epitech style in this repo, even though the host's global instructions ask for the full style elsewhere. (origin: host, Step 3 planning)
- 15/12: Battle tab: moves by keys and selection (no typed commands); full 25x14 cards on the board. (origin: host, Step 3 planning)
- 15/12: Teeth come from scale overkill when the player wins (1 per point past 5); the host can also adjust them by hand. (origin: host, Step 4 planning)
- 15/12: Saves are named (`saves/<name>.json`) and hold the run only, never the battle in progress. (origin: host, Step 4 planning)
- 15/12: Step 5 open questions settled: Campfire 1st upgrade safe then 50% per further upgrade in a visit; Duplicate gives 3 teeth; Items event offers 3 different random kinds. (origin: host, Step 5 planning)
- 15/12: Stock: an empty stock means no caps; entries are cards, items or free text; the side deck uses 10 Squirrels. (origin: host, Step 5 planning)
- 15/12: A Fledgling with no evolved form becomes an Elder (+1 ATK, +2 HP), so Fledgling no longer needs an evolved form. (origin: host, Step 5 planning)
- 15/12: Events and stock edits only between battles; battles start on `n`, never by themselves. (origin: host and agent, Step 5 planning)
- 15/12: After the Step 5 review: one Campfire visit between two battles; the Items offer stays until an item is taken or a battle starts; loading or ending the run during a battle is allowed with a notice; a host Fledgling evolves into its evolved form only if the stock has a copy, else into an Elder. (origin: host, reviewer findings)
- 15/12: The Deck tab can also remove a card (at least 1 stays), edit a copy's cost and reset a copy to its base card. (origin: host, Step 4 planning)
