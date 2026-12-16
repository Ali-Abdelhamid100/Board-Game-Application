=====================================================================
  FCAI BOARD GAME APPLICATION - FINAL SUBMISSION (PART 2)
  Cairo University - Faculty of Computers and Artificial Intelligence
  CS213: Object Oriented Programming - Assignment 3 (Version 6.0)
  Instructor: Dr. Mohammad El-Ramly
=====================================================================

1. ABOUT
---------------------------------------------------------------------
This project is a board game suite with 11 games, built on the
reusable Board Game Framework (BoardGame_Framework.h) given in the
assignment. Each game only extends the framework classes; the
framework file and GameEngine are NOT modified.

It is written in standard C++ and comes in two front ends that share
the same game classes:

  * Console application  - menu-driven text interface.
  * Qt GUI application   - graphical interface (bonus task).

Players can be Human, Random Computer or Smart AI (Minimax) where a
smart player is implemented.


2. GAMES
---------------------------------------------------------------------
  #   Game                   Rule in one line
  --  ---------------------  -----------------------------------------
  1   SUS (3x3)              Place S or U. Each S-U-S you complete is a
                             point. Most points on a full board wins.
  2   Four-in-a-row (6x7)    Marks fall to the lowest free square in a
                             column. Four in a row wins.
  3   5x5 Tic-Tac-Toe        24 moves are played. Most three-in-a-row
                             sequences wins.
  4   Word Tic-Tac-Toe       Place one letter per turn. First valid
                             3-letter word (dic.txt) wins.
  5   Misere Tic-Tac-Toe     Making three in a row LOSES. Full board
                             with no line is a draw.
  6   Diamond Tic-Tac-Toe    Diamond-shaped 7x7 board. Win by completing
                             a line of 3 and a line of 4 in different
                             directions.
  7   4x4 Tic-Tac-Toe        Move your tokens to adjacent empty squares.
                             Three in a row wins.
  8   Pyramid Tic-Tac-Toe    Pyramid board (1, 3 and 5 squares). First
                             to align three marks wins.
  9   Numerical Tic-Tac-Toe  Player 1 uses odd numbers, Player 2 even.
                             A line that sums to 15 wins.
  10  Infinity Tic-Tac-Toe   Only the 3 newest marks of each player stay
                             on the board. Three in a row wins.
  11  Memory Tic-Tac-Toe     Marks are hidden (#) after being placed.
                             Three in a row wins.

Smart AI (Minimax): SUS, Four-in-a-row, 4x4 and Pyramid.
  * Four-in-a-row searches a limited number of moves ahead, so it
    never freezes the window.
  * 4x4 and Pyramid play a random move after every 3 smart moves.


3. CLASS DESIGN
---------------------------------------------------------------------
Framework classes (namespace bgf, not modified):
  Move<T>        Target cell (x, y), symbol and optional origin.
  Board<T>       Abstract board: update_board, is_win, is_lose,
                 is_draw, get_valid_moves, clone, undo_move,
                 get_display_matrix.
  Player<T>      Name, symbol and type. choose_move() is overridden by
                 computer players.
  RandomPlayer   Picks a random move from get_valid_moves().
  UI<T>          Abstract interface for display and human input.
  ConsoleUI<T>   Ready-made console grid and player prompts.
  GameEngine<T>  Turn control: run() for console, submit_move() for GUI.

Every game adds its own classes (for example SUSBoard,
SUSMinimaxPlayer, SUSConsoleUI):
  XxxBoard         Extends Board<T>: game rules and valid moves.
  XxxMinimaxPlayer Extends Player<T>: Minimax search on a board clone
                   (SUS, Four-in-a-row, 4x4, Pyramid).
  XxxConsoleUI     Extends ConsoleUI<T>: setup and human input.

GUI classes (Qt Widgets):
  MainWindow     Menu screen, game screen, setup dialog, turn logic.
  Page           Draws the background, header and footer.
  GameCard       One game card on the menu.
  BoardView      Draws the board and handles clicks.
  ScaledView     Scales the fixed 1672x915 design to any window size.
  Picker         Letter / number tile dialog with keyboard input.
  GameSession    Hides the char / int type of GameEngine<T> so the GUI
                 treats all 11 games the same way. Also does Undo by
                 replaying the saved moves.

The GUI only talks to GameEngine (submit_move) and the game classes, so
the game rules never depend on Qt.


4. PROJECT STRUCTURE
---------------------------------------------------------------------
  Board-Game-Application/
  |-- CMakeLists.txt
  |-- README.txt
  |-- dic.txt                 Dictionary for Word Tic-Tac-Toe
  |-- BoardGame_Framework.h   Framework (not modified)
  |-- *_Game.h / *_Game.cpp   One pair of files per game
  |-- console.cpp             Console entry point and menu
  |-- main.cpp                Qt entry point
  |-- MainWindow.h / .cpp     Qt GUI
  `-- Games.h / Games.cpp     Connects the GUI to the games

The GUI build must contain only ONE main(). CMakeLists.txt leaves out
console.cpp automatically.


5. REQUIREMENTS
---------------------------------------------------------------------
  * A C++17 compiler (MinGW 13.1 recommended on Windows)
  * CMake 3.16 or newer
  * Qt 6 with the Widgets module (GUI version only)
  * Git and Visual Studio Code (or Qt Creator)

Install Qt with the Qt Online Installer (https://www.qt.io/download).
Select these components:
  * Qt 6.12.0 > MinGW 64-bit
  * Developer and Designer Tools > MinGW 13.1.0 64-bit
  * Developer and Designer Tools > CMake and Ninja
Qt is installed in C:\Qt by default.

The console version needs only a C++ compiler; no Qt.


6. HOW TO BUILD AND RUN - QT GUI
---------------------------------------------------------------------
Get the code:

  git clone https://github.com/Ali-Abdelhamid100/Board-Game-Application.git
  cd Board-Game-Application

Option A: Command line (PowerShell, tested)
  Run the lines one by one inside the project folder. If your Qt
  version or MinGW folder has another name, change the paths (look
  in C:\Qt and C:\Qt\Tools).

  $env:PATH = "C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;" + $env:PATH
  C:\Qt\Tools\CMake_64\bin\cmake.exe -S . -B build -G "MinGW Makefiles" "-DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64" "-DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe"
  C:\Qt\Tools\CMake_64\bin\cmake.exe --build build
  .\build\BoardGames.exe

  The first line must be run again in every new terminal.

  To run without commands, copy the Qt files next to the program once:

  windeployqt --compiler-runtime .\build\BoardGames.exe

  Then open build\BoardGames.exe by double-click. After changing the
  code, build again before running.

Option B: Qt Creator
  1. File > Open File or Project...
  2. Select the project's CMakeLists.txt.
  3. Choose a Desktop Qt MinGW kit and click "Configure Project".
  4. Press the green Run button (Ctrl+R).

Option C: VS Code
  Install the "C/C++" and "CMake Tools" extensions, open the project
  folder, and put the compiler and Qt paths in .vscode/settings.json
  (cmake.generator, CMAKE_PREFIX_PATH, CMAKE_CXX_COMPILER). Then run
  CMake: Delete Cache and Reconfigure, and Build.

dic.txt must stay in the project folder. The program looks for it
automatically.


7. HOW TO BUILD AND RUN - CONSOLE VERSION
---------------------------------------------------------------------
From the project root:

  g++ -std=c++17 console.cpp 4_x_4_XO_Game.cpp 5_5_XO_Game.cpp \
      Diamond_Game.cpp Four-in-a-row_Game.cpp Infinity_Game.cpp \
      Memory_Game.cpp Misere_Game.cpp Numerical_Game.cpp \
      Pyramid_XO_Game.cpp SUS_Game.cpp Word_Game.cpp -o console

  ./console             (Windows: console.exe)

Menu:
  1. SUS                    7.  4x4 Tic-Tac-Toe
  2. Four-in-a-Row          8.  Pyramid Tic-Tac-Toe
  3. 5x5 Tic-Tac-Toe        9.  Numerical Tic-Tac-Toe
  4. Word Tic-Tac-Toe       10. Infinity Tic-Tac-Toe
  5. Misere Tic-Tac-Toe     11. Memory Tic-Tac-Toe
  6. Diamond Tic-Tac-Toe    0.  Exit

Choose a game, then enter each player's name and type.


8. HOW TO USE THE GUI
---------------------------------------------------------------------
Menu screen
  Game cards      Click a card to start that game.
  Rules & Help    Shows the rules of every game.
  Player          Set the default names of Player 1 and Player 2.
  Settings        Set the delay of computer moves.
  Exit            Close the application.

Setup dialog
  Enter the two player names and choose Human, Random Computer or
  Smart AI for each player (Smart AI appears only for games that
  have it). Press "Start Game".

Game screen
  Left panel      Game name, current turn, status or score, player
                  types, and the buttons: Restart Game, Undo Move
                  and Main Menu.
  Center          The board. Click an empty square to play. The last
                  move is highlighted.
  Right panel     Rules of the game and the move history.
  Back to Menu    Returns to the menu and ends the current game.

Controls per game
  Word            Click a square, then tap a letter or press it on
                  the keyboard.
  Numerical       Click a square, then tap a number or press it on
                  the keyboard. Only your allowed, unused numbers
                  are enabled.
  4x4             Click one of your tokens, then click an adjacent
                  empty square.
  Four-in-a-row   Click any square in a column. The mark falls to the
                  lowest free square.
  Memory          Marks stay hidden until the game ends, so the move
                  list shows "(hidden)".

Typical session
  1. Click a game card, choose the players, press Start Game.
  2. Play by clicking squares. Computer players move by themselves.
  3. When the game ends, a message shows the winner or a draw.
  4. Click Restart Game to play again, or Main Menu to pick another
     game.


9. IMPLEMENTATION NOTES
---------------------------------------------------------------------
  * BoardGame_Framework.h and GameEngine are not modified. The GUI
    uses submit_move() for every move.
  * Undo replays the saved moves on a fresh board, so it works for
    every game. Against a computer it goes back to the human's turn.
  * Computer moves run on a timer, so the window never freezes and
    Back to Menu always works.
  * The design is drawn at a fixed size of 1672x915 and scaled to the
    window, so the layout looks the same on any screen.
  * Diamond: the 7x7 grid is shown as a diamond; cells outside the
    diamond are not drawn.
  * Pyramid: only the 9 pyramid cells are drawn.
  * Do not upload .exe files or the build folder in the submission zip.


10. TROUBLESHOOTING
---------------------------------------------------------------------
  CMAKE_CXX_COMPILER not set
      The MinGW compiler was not found. Check the -DCMAKE_CXX_COMPILER
      path, or install MinGW 13.1.0 64-bit from the Qt Maintenance Tool.

  ".\build\BoardGames.exe is not recognized"
      You are inside the build folder. Run .\BoardGames.exe there, or
      go back to the project folder first.

  A .dll is missing when starting the program
      Run the $env:PATH line first, or run windeployqt.

  Error: Could not open dic.txt
      Keep dic.txt in the project folder (Word Tic-Tac-Toe needs it).

  "multiple definition of main"
      Build only one main(). Do not add console.cpp to the GUI build.


11. TEAM
---------------------------------------------------------------------
  Section : 29
  GitHub  : https://github.com/Ali-Abdelhamid100/Board-Game-Application.git
  Team members (name - ID - role):
    Jana   - 20250144 - SUS, Four-in-a-row, Numerical Tic-Tac-Toe
    Habiba - 20250193 - 5x5, Word, Numerical Tic-Tac-Toe
    Seif   - 20251201 - Misere, Diamond, Memory Tic-Tac-Toe
    Ali    - 20251258 - 4x4, Pyramid, Memory Tic-Tac-Toe
    Infinity Tic-Tac-Toe and the GUI: All the team members

  Course  : CS213 - Programming II, 2026-2027, First Semester
  Version : 6.0
=====================================================================