# Tic-Tac-Toe Console Game (C++)

## Overview

This project is a console-based Tic-Tac-Toe game developed in C++. The application allows two players to play Tic-Tac-Toe using a clean text-based interface. It also includes persistent score tracking, match history storage, leaderboard functionality, and highest scorer statistics through file handling.

The project is implemented using functions only and does not use Object-Oriented Programming (OOP) concepts such as classes.

---

## Features

* Two-player gameplay
* Username-based player profiles
* Persistent score storage using files
* Match history tracking
* Leaderboard display
* Highest scorer detection
* Input validation
* Replayable game sessions
* Modular function-based design
* No classes used

---

## Technologies Used

* C++
* Standard Template Library (STL)
* File Handling (`ifstream`, `ofstream`)
* Maps (`std::map`)
* Arrays
* Functions

---

## Project Structure

```
Project Folder
│
├── main.cpp
├── scores.txt
├── history.txt
└── README.md
```

---

## File Descriptions

### main.cpp

Contains the complete source code of the game including:

* Board initialization
* Game logic
* Input validation
* File handling
* Leaderboard management
* Match history management

### scores.txt

Stores player names and their accumulated scores.

Example:

```
Ali 5
Ahmed 3
Sara 7
```

### history.txt

Stores all completed match results.

Example:

```
Ali defeated Ahmed
Sara defeated Ali
Draw : Ali vs Ahmed
```

---

## How the Game Works

### Starting a Match

1. Player 1 enters their username.
2. Player 2 enters their username.
3. The game assigns:
   * Player 1 → X
   * Player 2 → O

### Playing

Players take turns entering positions from 1 to 9.

Board Layout:

```
1 | 2 | 3
---------
4 | 5 | 6
---------
7 | 8 | 9
```

### Winning Conditions

A player wins if they place three identical symbols in:

* Any row
* Any column
* Any diagonal

### Draw Condition

If all cells are occupied and no player has won, the game is declared a draw.

---

## Main Menu

```
1. Play Game
2. Leaderboard
3. Highest Scorer
4. Match History
5. Exit
```

### Play Game

Starts a new Tic-Tac-Toe match.

### Leaderboard

Displays all registered players and their scores.

### Highest Scorer

Displays the player with the highest score.

### Match History

Displays all previous match results stored in `history.txt`.

### Exit

Terminates the program.

---

## Data Persistence

### Score Storage

Whenever a player wins:

1. Their score is incremented.
2. Updated scores are saved to `scores.txt`.

### History Storage

After every game:

* Winner information is stored.
* Draw results are stored.
* Data is appended to `history.txt`.

This allows game records to remain available even after the program closes.

---

## Functions Used

| Function            | Purpose                 |
| ------------------- | ----------------------- |
| initializeBoard()   | Initializes game board  |
| displayBoard()      | Displays current board  |
| makeMove()          | Places player move      |
| checkWin()          | Checks winner           |
| checkDraw()         | Checks draw             |
| loadScores()        | Loads scores from file  |
| saveScores()        | Saves scores to file    |
| updateScore()       | Updates winner score    |
| saveHistory()       | Saves match result      |
| showLeaderboard()   | Displays leaderboard    |
| showHighestScorer() | Displays highest scorer |
| showHistory()       | Displays match history  |
| playGame()          | Executes game logic     |

---

## Concepts Demonstrated

This project demonstrates the following programming concepts:

* Arrays
* Functions
* Loops
* Conditional Statements
* File Handling
* STL Maps
* Data Persistence
* Input Validation
* Modular Programming
* Console User Interface

---

## Compilation

### Using g++

```bash
g++ main.cpp -o TicTacToe
```

### Run

```bash
./TicTacToe
```

### Windows

```bash
g++ main.cpp -o TicTacToe.exe
TicTacToe.exe
```

---

## Future Improvements

* Single Player Mode (AI)
* Minimax Algorithm
* Colored Console Interface
* Player Statistics Dashboard
* Ranking System
* Tournament Mode
* Graphical User Interface (GUI)
* Online Multiplayer Support
