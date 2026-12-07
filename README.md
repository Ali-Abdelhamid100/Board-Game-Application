🎮 Board Game Application

A C++ Board Game Application developed as part of CS213 – Object-Oriented Programming (OOP), Assignment 3 at the Faculty of Computing and Artificial Intelligence, Cairo University.

The project demonstrates the design and implementation of a reusable Board Game Framework using Object-Oriented Programming principles. It provides a common structure for developing different board games while keeping game logic separate from user interaction.

📌 Project Overview

The application is built around a reusable Board Game Framework (BGF) that allows multiple games to share the same core architecture.

The framework consists of four main components:

- Board: Stores the game state and handles game rules, moves, winning conditions, and drawing conditions.
- Player: Stores player information and provides the interface for selecting moves.
- UI: Handles user interaction, input, and displaying the game.
- GameEngine: Connects all components, manages turns, submits moves, and controls the game flow.

Using this framework, we implemented two different board games.

🕹️ Implemented Games

1. Numerical Tic-Tac-Toe (3×3)

A numerical version of the classic Tic-Tac-Toe game.

Game Rules:

- The board consists of a 3×3 grid.
- Player 1 uses odd numbers: "1, 3, 5, 7, 9".
- Player 2 uses even numbers: "2, 4, 6, 8".
- Each number can be used only once.
- The first player to make a row, column, or diagonal with a sum of 15 wins.
- The game ends in a draw if the board is full without a winner.

Features:

- Human vs Human.
- Human vs Random Computer.
- Input validation.
- Random valid move generation.

2. Memory Tic-Tac-Toe (3×3)

A modified Tic-Tac-Toe game where players cannot see the actual symbols placed on the board.

Game Rules:

- The board consists of a 3×3 grid.
- Players place their X or O marks normally.
- All occupied cells are displayed as "#" instead of showing the actual symbols.
- Players must remember the positions of their own and their opponent's marks.
- Three identical marks in a row, column, or diagonal result in a win.
- The game ends in a draw when all nine cells are occupied without a winner.

Features:

- Hidden board marks.
- Separate actual and display board states.
- Human vs Human.
- Human vs Random Computer.
- Input validation.
- Random valid move generation.
- Board cloning.

🧠 Object-Oriented Programming Concepts

The project applies the four main OOP principles:

1. Abstraction: Using abstract base classes such as "Board<T>" and "UI<T>" to define common interfaces.
2. Polymorphism: Overriding virtual functions to implement game-specific behavior.
3. Inheritance: Extending framework classes to reuse existing functionality.
4. Encapsulation: Protecting internal data and controlling access through public member functions.

Other C++ concepts used include:

- Templates.
- Virtual Functions.
- Function Overriding.
- STL Containers.
- Smart Pointers.
- Dynamic Memory Management.

🏗️ Framework Reusability

Both games reuse the same Board Game Framework without modifying "BoardGame_Framework.h".

Each game implements its own board and user interface classes while relying on the shared "GameEngine" to manage the execution flow.

This design makes the application modular, reusable, and easy to extend with additional games.

📂 Project Structure

All project files are located directly in the root directory.

Board Game Application/
│
├── BoardGame_Framework.h
│
├── Numerical_Game.h
├── Numerical_Game.cpp
│
├── Memory_Game.h
├── Memory_Game.cpp
│
├── main.cpp
├── TEAM.txt
└── README.md

File Description

File| Description
"BoardGame_Framework.h"| Contains the reusable Board Game Framework.
"Numerical_Game.h"| Numerical Tic-Tac-Toe class declarations.
"Numerical_Game.cpp"| Numerical Tic-Tac-Toe implementation.
"Memory_Game.h"| Memory Tic-Tac-Toe class declarations.
"Memory_Game.cpp"| Memory Tic-Tac-Toe implementation.
"main.cpp"| Main application entry point.
"TEAM.txt"| Team members' information.
"README.md"| Project documentation.

🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- PlantUML (UML Class Diagrams)

👥 Team Members

Name| Student ID
Jana Abdelnaby Ali Mohamed| 20250144
Habiba Nader Hussein Ali| 20250193
Seif El-Deen Ismail Mostafa| 20251201
Ali Abdelhamid Ali Abdelhamid| 20251258

Course: CS213 – Object-Oriented Programming

Course Instructor: Dr. Mohammad El-Ramly

Section: 29

Academic Year: 2026–2027 (First Semester)

🎯 Learning Outcomes

Through this project, we gained practical experience in:

- Designing reusable software frameworks.
- Applying OOP principles in C++.
- Separating game logic from user interfaces.
- Implementing different games using a shared architecture.
- Handling user input and validating moves.
- Working with templates, inheritance, and polymorphism.
- Designing UML class diagrams.

🏁 Conclusion

This project demonstrates how a reusable C++ framework can simplify the development of different board games while maintaining clean code organization and separation of responsibilities.

By implementing Numerical Tic-Tac-Toe and Memory Tic-Tac-Toe, we strengthened our understanding of Object-Oriented Programming and learned how to build extensible applications using reusable components.

---

Developed with C++ and Object-Oriented Programming at FCAI – Cairo University.