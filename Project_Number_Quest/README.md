# Number Quest – Guess the Secret Number

A console-based number guessing game written in C for the **FOCP-I (C Programming) Mini Project**.

## Team Information

**Team Name:** Team Quest Coders  |  **Section:** D

| Name | Roll No. | Role / Contribution |
|------|----------|---------------------|
| Siya Saini | 26CSU140 | Coding – wrote the C program (game logic, functions, scoring) |
| Khushi Gaur | 26CSU138 | Testing – tested all levels, invalid inputs and fixed bugs |
| Alba Ahuja | 26CSU164 | Documentation – project report, README and screenshots |

## Project Description

The computer picks a random secret number and the player has to guess it within a limited number of attempts. After every wrong guess the game gives a **Too HIGH** or **Too LOW** hint. A win earns points based on the difficulty level and the attempts left, and scores are added up in a session score that can be viewed from the menu.

## Features

- Title banner and menu-driven interface (Play Game, Instructions, View Session Score, Exit)
- Three difficulty levels with a random secret number for every round
- Higher / lower hints and an attempt counter
- Score calculation based on difficulty and remaining attempts
- Session score tracking (rounds played, won, lost, total score, best score)
- Input validation: letters, symbols, empty or decimal input, numbers outside the range and wrong menu choices are rejected (invalid guesses do not use up an attempt)
- Play multiple rounds by returning to the menu after each round
- Organised with user-defined functions and comments

## Difficulty Levels

| Level | Number Range | Attempts | Base Points |
|-------|--------------|----------|-------------|
| Easy | 1 – 50 | 10 | 50 |
| Medium | 1 – 100 | 7 | 100 |
| Hard | 1 – 500 | 8 | 150 |

**Score (on a win) = base points + 10 × unused attempts.** A lost round scores 0.

## How to Compile

```bash
gcc -Wall Number_Quest.c -o number_quest
```

The program compiles with no errors and no warnings.

## How to Run

```bash
./number_quest          # Linux / macOS / MinGW
number_quest.exe        # Windows
```

## C Concepts Used

Functions, loops, if/else conditions, switch-case, random number generation (`srand`, `rand`, `time`), pointers (call by reference), character arrays with `fgets`/`sscanf` for input validation, constants (`#define`) and global variables.

## Project Structure

```
Project_Number_Quest/
├── Number_Quest.c
├── README.md
├── screenshots/
│   ├── menu.png
│   ├── gameplay.png
│   └── result.png
└── docs/
    ├── Mini_Project_Documentation.docx
    └── Mini_Project_Documentation.pdf
```

## Screenshots

The screenshots show the real output of the program (captured from an actual run and rendered as images).

| Menu | Gameplay | Result |
|------|----------|--------|
| ![Menu](screenshots/menu.png) | ![Gameplay](screenshots/gameplay.png) | ![Result](screenshots/result.png) |
