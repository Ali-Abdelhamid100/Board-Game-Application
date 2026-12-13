#include "Word_Game.h"
#include<algorithm>
#include <iostream>
#include <fstream>
#include <limits>
#include <cctype>
#include <utility>

using namespace std;


// ==================== WordBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {

    load_dictionary();
}


void WordBoard::load_dictionary() {

    ifstream file("dic.txt");

    if (!file.is_open()) {
        cerr << "Error: Could not open dic.txt\n";
        return;
    }

    string word;

    while (file >> word) {

        for (char& c : word) {
            c = static_cast<char>(
                toupper(static_cast<unsigned char>(c))
            );
        }

        if (word.length() == 3) {
            dictionary.insert(word);
        }
    }

    file.close();
}


// Check whether 3 cells form a valid dictionary word
bool WordBoard::is_valid_word(
    int x, int y,
    int dx, int dy
) const {

    string word;

    for (int k = 0; k < 3; k++) {

        int row = x + k * dx;
        int col = y + k * dy;

        if (!in_bounds(row, col))
            return false;

        char letter = board[row][col];

        if (letter == BLANK)
            return false;

        word += letter;
    }
   if (dictionary.find(word) != dictionary.end())
    return true;

reverse(word.begin(), word.end());

return dictionary.find(word) != dictionary.end(); 


}


// Check all possible directions
bool WordBoard::has_valid_word() const {

    // Horizontal
    for (int i = 0; i < 3; i++) {

        if (is_valid_word(i, 0, 0, 1))
            return true;
    }


    // Vertical
    for (int j = 0; j < 3; j++) {

        if (is_valid_word(0, j, 1, 0))
            return true;
    }


    // Diagonal: top-left to bottom-right
    if (is_valid_word(0, 0, 1, 1))
        return true;


    // Diagonal: top-right to bottom-left
    if (is_valid_word(0, 2, 1, -1))
        return true;


    return false;
}


// Update board
bool WordBoard::update_board(
    const bgf::Move<char>& move
) {

    int x = move.get_x();
    int y = move.get_y();

    char letter = move.get_symbol();

    // Check boundaries
    if (!in_bounds(x, y))
        return false;

    // Check if cell is empty
    if (board[x][y] != BLANK)
        return false;

    // Check if the input is an English letter
    if (!isalpha(static_cast<unsigned char>(letter)))
        return false;

    // Store uppercase letter
    board[x][y] = static_cast<char>(
        toupper(static_cast<unsigned char>(letter))
    );

    ++n_moves;

    return true;
}


// Check winner
bool WordBoard::is_win(
    const bgf::Player<char>& player
) const {

    return has_valid_word();
}


// Check draw
bool WordBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return n_moves == 9 && !has_valid_word();
}


// Get all valid moves for RandomPlayer
vector<bgf::Move<char>> WordBoard::get_valid_moves(
    char symbol
) const {

    vector<bgf::Move<char>> moves;

    // Find all empty cells
    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < columns; j++) {

            if (board[i][j] == BLANK) {

                // Try all English letters
                for (char letter = 'A'; letter <= 'Z'; letter++) {

                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }

    return moves;
}


// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
WordConsoleUI::setup_players() {

    string player1_name;
    string player2_name;

    int choice1, choice2;


    // Player 1
    cout << "\nEnter Player 1 name: ";

    getline(cin >> ws, player1_name);

    cout << "\nChoose Player 1 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    while (!(cin >> choice1) ||
           (choice1 != 1 && choice1 != 2)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << "Invalid choice. Enter 1 or 2: ";
    }


    // Player 2
    cout << "\nEnter Player 2 name: ";

    getline(cin >> ws, player2_name);

    cout << "\nChoose Player 2 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    while (!(cin >> choice2) ||
           (choice2 != 1 && choice2 != 2)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        cout << "Invalid choice. Enter 1 or 2: ";
    }


    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;


    // Create Player 1
    if (choice1 == 1) {

        player1 = make_shared<bgf::Player<char>>(
            player1_name,
            'X',
            bgf::PlayerType::HUMAN
        );
    }
    else {

        player1 = make_shared<bgf::RandomPlayer<char>>(
            player1_name,
            'X'
        );
    }


    // Create Player 2
    if (choice2 == 1) {

        player2 = make_shared<bgf::Player<char>>(
            player2_name,
            'O',
            bgf::PlayerType::HUMAN
        );
    }
    else {

        player2 = make_shared<bgf::RandomPlayer<char>>(
            player2_name,
            'O'
        );
    }


    return { player1, player2 };
}


// Get human move
optional<bgf::Move<char>>
WordConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int x, y;

    string input;

    const bgf::Board<char>* current_board =
        player.get_board_ptr();


    cout << "\n" << player.get_name()
         << "'s turn\n";


    while (true) {

        // Get row
        cout << "Enter row (0-2): ";

        if (!(cin >> x)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Invalid row. Try again!\n";

            continue;
        }


        // Get column
        cout << "Enter column (0-2): ";

        if (!(cin >> y)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Invalid column. Try again!\n";

            continue;
        }


        // Check boundaries
        if (x < 0 || x >= 3 ||
            y < 0 || y >= 3) {

            cout << "Position must be between 0 and 2.\n";

            continue;
        }


        // Check if cell is empty
        if (current_board->get_cell(x, y) != ' ') {

            cout << "This cell is already occupied!\n";

            continue;
        }


        // Get letter
        cout << "Enter a letter (A-Z): ";

        cin >> input;


        // Check exactly one character
        if (input.length() != 1 ||
            !isalpha(static_cast<unsigned char>(input[0]))) {

            cout << "Please enter one English letter only.\n";

            continue;
        }


        char letter = static_cast<char>(
            toupper(static_cast<unsigned char>(input[0]))
        );


        // Return valid move
        return bgf::Move<char>(
            x,
            y,
            letter
        );
    }
}