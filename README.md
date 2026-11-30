# Watopoly

A text-based, Monopoly-style board game set on the University of Waterloo campus, written in C++20 with modules. Two to six players take turns moving around a 40-square board, buying and improving campus buildings and charging each other tuition. The last player who has not gone bankrupt wins.

## Features

- A 40-square board drawn in the terminal, showing every player's piece and each building's improvements
- Academic buildings grouped into monopolies, with up to five improvements each
- Residences and gyms with their own rent rules
- SLC and Needles Hall squares with random outcomes, and rare Roll Up the Rim cups
- The DC Tims Line: leave by rolling doubles, paying $50 or using a cup
- Auctions, trading, mortgages and bankruptcy
- Saving and loading games

## Building

Requires GCC 15 with C++20 module support.

```bash
make
```

## Running

```bash
./watopoly [-load <file>] [-testing] [-seed <n>]
```

| Option | Effect |
| --- | --- |
| `-load <file>` | Resume a saved game |
| `-testing` | Allow `roll <die1> <die2>` to choose the dice |
| `-seed <n>` | Seed the random number generator for repeatable games |

## Commands

| Command | Effect |
| --- | --- |
| `roll` | Roll the dice and move |
| `next` | End your turn |
| `trade <name> <give> <receive>` | Offer a trade; each side is an amount of money or a property |
| `improve <property> buy/sell` | Buy or sell an improvement |
| `mortgage <property>` | Mortgage a property for half its cost |
| `unmortgage <property>` | Unmortgage a property |
| `bankrupt` | Drop out when you owe more than you have |
| `assets` | Show your money and properties |
| `all` | Show every player's money and properties |
| `pay` / `cup` | Leave the DC Tims Line by paying $50 or using a cup |
| `board` | Redraw the board |
| `save <file>` | Save the game |
| `help` | List the commands |
| `quit` | Exit |

## Tests

Each test in the `tests` folder is a set of command-line arguments (`.args`), an input script (`.in`) and the expected output (`.out`). After building, run them all with:

```bash
tests/run.sh
```

`tests/run.sh -u` regenerates the expected outputs.

## Sample games

The `tests` folder has saved games and input scripts, for example:

```bash
./watopoly -testing -load tests/midgame.sav
```
