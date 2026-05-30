# JARVIS - Student Productivity Assistant

A terminal-based productivity assistant developed in **C** as part of the **CSE115: Programming Language I Lab Project** at **North South University (NSU)**.

This project was completed during our **first year, first semester** as a team project by:

* Muhammad Farhan Akil Ibn Rayyan
* Raiyan Rasel
* Arshad Zaman Raccin

JARVIS combines educational tools, productivity utilities, and interactive games within a colorful ANSI-powered command-line interface. The application was designed to demonstrate fundamental programming concepts while providing a practical and engaging user experience.

---

## Table of Contents

- Project Overview
- Features
- Technologies Used
- Learning Outcomes
- How to Compile
- Course Information
- Acknowledgements
- License

---

## Project Overview

The goal of this project was to apply the concepts learned in CSE115, including:

* Functions and modular programming
* Arrays and strings
* Structures (`struct`)
* Data management using arrays and structures
* Loops and conditional statements
* Input validation
* Random number generation
* User interaction through terminal interfaces
* Cross-platform compatibility considerations

The project follows a menu-driven architecture where users can navigate through different modules and utilities.

---

## Screenshots

### Intro

![Intro](screenshots/intro.png)

### Main Menu

![Main Menu](screenshots/main-menu.png)

### Calculator

![Calculator](screenshots/calculator.png)

### Hangman

![Hangman](screenshots/hangman.png)

### Spreadsheet

![Spreadsheet](screenshots/spreadsheet.png)

---

## Features

### Mathematics Module

A collection of tools designed to assist students with common mathematical tasks.

#### Calculator

* Addition
* Subtraction
* Multiplication
* Division
* Error handling for division by zero

#### Algebra Solver

* Quadratic equation solver
* Real and complex root detection
* Cubic equation helper

#### Unit Converter

* Kilometers ↔ Miles
* Celsius ↔ Fahrenheit

#### Math Quiz

* Easy and hard difficulty questions
* Score tracking
* Personalized feedback

---

### Game Room

A collection of interactive games built using core C programming concepts.

#### Number Guessing Game

* Random number generation
* Limited attempts
* Hint system (higher/lower)

#### Hangman

* Word guessing challenge
* ASCII hangman graphics
* Lives system
* Letter tracking

#### Rock Paper Scissors

* Play against JARVIS
* Randomized computer choices

#### Coin Toss

* Heads or Tails prediction
* Randomized outcomes

---

### Spreadsheet Viewer

A simple spreadsheet-style table viewer that allows users to:

* Create custom columns
* Enter row data
* Display formatted tables
* View information in a clean tabular format

Features include:

* Dynamic column creation
* Dynamic row creation
* Unicode box-drawing characters
* Centered table formatting
* Alternating row colors

---

### Mental Wellbeing Check-In

A simple interactive wellbeing module that:

* Checks the user's current mood
* Provides encouraging responses
* Demonstrates basic conversational interaction

---

### User Experience Features

#### Animated Startup Screen

* Starfield animation
* System initialization sequence
* Dynamic terminal effects

#### ANSI Color Interface

* Colored menus
* Styled headers
* Enhanced readability
* Interactive visual experience

#### Input Validation

* Protected numeric input handling
* Error messages for invalid entries
* Buffer management

#### Cross-Platform Support

* Windows compatibility
* Linux/macOS compatibility

---

## Technologies Used

* C Programming Language
* Standard C Libraries

  * stdio.h
  * stdlib.h
  * string.h
  * math.h
  * time.h
* ANSI Escape Codes
* UTF-8 Terminal Rendering

---

## Learning Outcomes

Through this project, we gained practical experience in:

* Designing modular C programs
* Function decomposition and code organization
* Struct-based data organization
* Terminal UI design
* Debugging and testing
* Team collaboration
* Software project planning

This project represents one of our first complete software applications developed during our undergraduate studies at North South University.

---

## How to Compile

### GCC

```bash
gcc src/main.c -o jarvis -lm
```

### Run

```bash
./jarvis
```

### Windows (MinGW)

```bash
gcc src\main.c -o jarvis.exe -lm
jarvis.exe
```

---

## Course Information

**Course:** CSE115 - Programming Language I Lab
**Institution:** North South University (NSU)
**Semester:** First Year, First Semester (Spring 2026)

---

## Acknowledgements

We would like to thank our instructors and teaching assistants of CSE115 at North South University for their guidance and support throughout the development of this project.

This project was created purely for educational purposes as part of our undergraduate coursework.

---

## Notes

This project was developed as part of a university coursework assignment. During development, publicly available programming references, tutorials, documentation, and online resources may have been consulted for learning purposes and implementation guidance.

The project was assembled, modified, tested, and integrated by the project team as part of the CSE115 Programming Language I Lab course.

---

## License

This project is licensed under the MIT License. See the LICENSE file for details.