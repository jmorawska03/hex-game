# Hex Game
An algorithmic analyzer and solver for the classic board game Hex, developed as part of an **Algorithms and Data Structures** course. The project focuses on graph traversal, board validation, winning path detection, and game tree search. It evaluates whether a player can force a victory within a specified number of moves against naive and perfect opponents.

## Rules of the Game
Hex is a two-player strategy game in which Red moves first. Players take turns placing pieces on unoccupied cells. Red aims to connect the top and bottom edges of the board, while Blue aims to connect the left and right edges. The first player to form a continuous path between their designated edges wins. The game cannot end in a draw.

## Key Features
* **Board Analysis:** Determines the board size and counts the pieces belonging to both players.
* **Board Validation:** Checks whether the number of red and blue pieces is consistent with the rules of the game.
* **Win Detection:** Determines whether a player has connected their two opposing edges with a continuous path of their own color.
* **Game State Validation:** Checks whether a board position could have been reached without overlooking an earlier victory.
* **Move Generation:** Generates possible successor game states by placing pieces on unoccupied cells.
* **Naive Opponent Analysis:** Evaluates whether a player can win within one or two moves against an opponent making suboptimal decisions.
* **Minimax Algorithm:** Analyzes possible moves and opponent responses to determine whether a player can force a win against optimal play.

## Input
The program reads a sequence of test cases, each containing a board representation followed by a series of queries. The board is provided via standard input as an ASCII-art hexagonal grid, with sizes ranging from 1 × 1 to 11 × 11. The characters `r` and `b` represent red and blue pieces, respectively, while empty cells by spaces between brackets `< >`.

```text
       ---
    --< r >--
 --< b >-<   >--
<   >-< b >-<   >
 --<   >-< r >--
    --< r >--
       ---
```

### Supported Queries

| Query | Description |
|---|---|
| `BOARD_SIZE` | Returns the board dimensions. |
| `PAWNS_NUMBER` | Counts the pieces on the board. |
| `IS_BOARD_CORRECT` | Checks whether the piece counts follow the rules. |
| `IS_GAME_OVER` | Detects whether either player has won. |
| `IS_BOARD_POSSIBLE` | Checks whether the board represents a reachable game state. |
| `CAN_*_WIN_IN_1_MOVE_WITH_NAIVE_OPPONENT` | Evaluates a one-move win against a naive opponent. |
| `CAN_*_WIN_IN_2_MOVES_WITH_NAIVE_OPPONENT` | Evaluates a two-move win against a naive opponent. |
| `CAN_*_WIN_IN_1_MOVE_WITH_PERFECT_OPPONENT` | Evaluates a one-move win against an optimal opponent. |
| `CAN_*_WIN_IN_2_MOVES_WITH_PERFECT_OPPONENT` | Evaluates a two-move win against an optimal opponent. |


## Setup and Execution
1. Clone the repository to your local machine.
2. Navigate to the project directory in your terminal.
3. Compile the source code using the command: g++ main.cpp -o hex -Wall -Wextra
4. Run the application and provide the input via standard input: ./hex < input.txt