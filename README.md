# Inscryptor

Inscryptor is a terminal companion app for playing Inscryption in real life, with physical cards, a mat, a bell and a
scale.

One person, the **host**, runs the app and controls the opponent side. The other, the **player**, plays at the table
with real cards. The host records each move in the app, and the app does the bookkeeping:

- it resolves attacks and sigils, and tracks the scale, the bones and the turns;
- it shuffles the deck, picks every card drawn and builds a fair opening hand;
- it warns the host when a recorded move breaks a rule (the host can override the warning);
- it keeps the player's run between battles: deck, items, teeth and lives;
- it knows which physical cards and items the host owns, so it never asks for a card the host does not have.

The goal is to save the host time and arguments over the rules. Inscryptor is a prototype with a text interface; the
game logic is kept free of any UI so it can later be ported to a 3D version.

It started as a project for the Epitech "Vibecoding" workshop (subject in `docs/Workshop_vibecoding.pdf`).

## Requirements

- Linux
- `gcc` (C11) and `make`
- ncurses (`libncurses-dev` on Debian or Ubuntu)
- Criterion, only to run the tests (`libcriterion-dev`)
- Python 3, only for the git-guard hook test
- A terminal of at least **160 x 63** characters (a smaller one shows a message instead of the board)

cJSON is vendored in `lib/cjson/` (MIT license), so there is nothing else to install.

## Build and run

```sh
make                # builds ./inscryptor
./inscryptor        # starts the app
make tests_run      # builds and runs every test
make clean          # removes object files
make fclean         # also removes the binaries
make re             # rebuilds from scratch
```

To print one card in the terminal without starting the app:

```sh
./inscryptor --print-card stoat
```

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

On any error (missing data file, broken stock file, unknown card), the app prints a message and exits with code 84.

## The game as the app plays it

The full rules, which the code follows exactly, are in `CLAUDE.md` under "Game rules". In short:

- **Board:** 4 lanes per side. The host side also has a queue row: queued cards move into the front row when their
  lane is free.
- **Decks:** the player has a main deck and a side deck of 10 Squirrels. The opening hand is 1 Squirrel and 3 main
  deck cards, with at least one playable card when the deck has one.
- **Turns:** the host places their first cards, then the player draws (main or side deck), plays cards and rings the
  bell. The player's cards attack, then the host's turn comes: queued cards move up, the host places new cards, and
  the host's cards attack.
- **Costs:** blood is paid by sacrificing your own cards on the board; bones are gained when the player's cards die.
  Host cards cost nothing.
- **Scale:** damage that reaches no card tips the scale. At 5 or more toward one side, that side loses the battle.
- **Runs:** a run starts with 2 lives and the starter deck. Losing a battle costs a life; winning gives 1 tooth per
  point the scale went past 5.
- **Sigils:** Airborne, Mighty Leap, Touch of Death, Fledgling, Bifurcated Strike, Worthy Sacrifice, Many Lives and Bone
  King.
- **Items:** Pliers, Hourglass, Squirrel Bottle and Scissors. The player holds 3 at most.

Every action prints a line in the battle log, naming each card's side, for example
`Lane 4 Stoat (player) attacked Lane 4 Cat (host) for 2 damage!`.

### Rule warnings

When the host records an illegal move, the app either:

- shows a **warning** (not enough blood, playing before drawing, acting out of turn...). The host presses `o` to apply
  the move anyway, and its log line ends with `[override]`;
- or refuses it with an **error** (a lane already taken, drawing from an empty deck, using an item the player does not
  hold...). Errors can never be overridden.

Warnings can be turned off in the Settings tab.

## The tabs

`Tab` moves to the next tab, `q` quits (`y` confirms) and `Esc` cancels any prompt. The bottom line of the screen
always shows the keys of the current tab.

### Battle

The board shows the host queue, the host front row and the player row as full cards, then the player's hand (4 cards
visible, scrolling) with the items numbered on its title row. The log is on the right, with the battle's random seed
in its title. The top bar shows the lives, teeth, turn, phase, scale and bones.

No battle runs at launch or after one ends: press `n` to start one (a new run starts first if the player has no lives
left).

| Key | Action |
| --- | --- |
| `Left` / `Right` | move the hand cursor |
| `d`, then `m` / `s` | draw from the main or side deck |
| `p`, then `1-4`, then `1-4`, `Enter` | play the selected card in a lane, choosing the sacrifices |
| `b` | ring the bell (ends the player's turn) |
| `i`, then `1-3` | use an item (Scissors then ask for a lane) |
| `h`, then `Up/Down` + `Enter`, `f` / `u`, `1-4` | place a host card in the front row or the queue |
| `e` | end the host setup or the host turn |
| `n` | start a battle when none is running |

### Deck

Edits the player's deck. Changes apply to the deck's copy of a card, never to the base card, and take effect from the
next battle.

| Key | Action |
| --- | --- |
| `Up` / `Down` | select a card |
| `a` | add a card from the catalog |
| `x` | remove the card (at least 1 stays) |
| `r` | reset the card to its base version |
| `e` | edit: `n` name, `a` ATK, `h` HP, `c` cost (`b` blood, `o` bones, `f` free), `s` sigils (`1-8` toggle) |

### Inventory

Shows the run: items, teeth, lives and the deck.

| Key | Action |
| --- | --- |
| `+` / `-` | adjust the teeth by hand |
| `s` | save the run under a name (an existing save is replaced) |
| `l` | load a saved run |
| `x` | end the run; a new one starts from the starter deck |

### Events

Events stand in for the map of the game. They are only available between battles.

| Key | Event |
| --- | --- |
| `1` | **Sacrifice:** a donor card gives all its sigils to a receiver, then leaves the deck. |
| `2` | **Campfire:** +1 ATK (`a`) or +1 HP (`h`) to a card. The first upgrade is safe; each further one in the same visit has a 1 in 2 chance of destroying the card. One visit between two battles. |
| `3` | **Items:** the player takes 1 of up to 3 different random items (`1-3`). |
| `4` | **Duplicate:** adds a copy of a deck card. If the host has no copy of it, the player gets 3 teeth instead. |
| `5` | **Merge:** fuses two copies of the same card: stats are added (up to 99) and sigils combined. |

### Stock

The stock is the host's physical collection, sorted in categories the host names. An entry is a card, one of the 4
items, or anything else ("Mat", "Bell"), with a quantity.

For each entry the tab shows the quantity, the copies in use (in the player's deck, on the host side, in the side
deck) and the copies still available. Once the stock holds at least one card, any card without a copy available is
hidden from the Deck catalog and from host placement, and Duplicate gives teeth instead. Items work the same way. An
empty stock means no limits.

| Key | Action |
| --- | --- |
| `Up` / `Down` | select a row |
| `k` | new category |
| `a` | new entry in the selected category: `c` card, `i` item, `o` other, then the quantity |
| `+` / `-` | change the quantity (never below the copies in use) |
| `x` | remove an entry or an empty category |
| `r` | rename a category |

### Settings

`w` turns the rule warnings on or off.

## Files

| Path | Content |
| --- | --- |
| `data/cards.json` | the base cards: 16 cards from Act I (Squirrel, Stoat, Wolf, Wolf Cub, Bullfrog, Sparrow, Raven, Raven Egg, Adder, Black Goat, Cat, Mantis, Grizzly, Coyote, Opossum, Turkey Vulture) |
| `data/starter-deck.json` | the deck and items every new run starts with |
| `saves/<name>.json` | saved runs (deck, items, teeth, lives; never the battle in progress) |
| `saves/stock.json` | the host's stock, saved after every edit and loaded at launch |

`saves/` is not tracked by git.

## Project layout

```
src/core/    game rules: cards, battles, sigils, items, runs, events, stock (no ncurses, no file access)
src/io/      JSON loading and saving (cards, starter deck, saves, stock)
src/ui/      the ncurses interface: input state machines and views
include/     headers
lib/cjson/   vendored cJSON
tests/       Criterion unit tests, plus shell tests for the command line and the git hook
data/        card and starter deck data
.claude/     the reviewer agent, the new-step skill and the git-guard hook used while developing
```

The rules in `src/core/` know nothing about the screen, so the same code can serve another interface later. The UI
input logic (`app*.c` and the `*-input.c` files) never calls ncurses either, so it is unit-tested; only the drawing
code (`*-view.c`, `screen.c`) is checked by hand.

All randomness (shuffles, fair hand, Campfire risk, Items offers) goes through a seeded generator, so every test is
reproducible.

## Tests

`make tests_run` runs:

- the Criterion unit tests (rules, sigils, items, events, stock, saves, and the UI input logic), including a scripted
  battle whose full log is compared line by line with an expected file;
- `tests/test-git-guard.sh`, which checks the git-guard hook;
- `tests/test-cli.sh`, which checks the command line (`--print-card`, exit code 84 on errors).

The same build and tests run on GitHub Actions for every pull request to `main`.

## Development

The project is built step by step, following the roadmap in `CLAUDE.md`, which also holds the rules, the style and
every decision taken so far.

- Never commit to `main`: one branch per change (`feature/...`, `fix/...`, `docs/...`, `chore/...`), merged by a
  human as a squash merge after review.
- Commits follow Conventional Commits (`feat:`, `fix:`, `test:`, `docs:`, `chore:`), and each one builds with no
  warnings (`gcc -Wall -Wextra -Werror`).
- Each change starts with a failing test.
- C code follows a light Epitech style: the Epitech header in every file, snake_case names, kebab-case file names and
  functions of 20 lines at most.
