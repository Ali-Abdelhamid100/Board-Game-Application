#include "5_5_XO_Game.h"

#include <iostream>
#include <limits>
#include <utility>

using namespace std;


// ==================== five_by_five_XOBoard ====================

five_by_five_XOBoard::five_by_five_XOBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}


// Count all completed sequences of 3
int five_by_five_XOBoard::count_sequences(char symbol) const {

    int count = 0;

    auto check = [&](int x, int y, int dx, int dy) {

        if (board[x][y] == symbol &&
            board[x + dx][y + dy] == symbol &&
            board[x + 2 * dx][y + 2 * dy] == symbol) {

            count++;
        }
    };

    // Horizontal
    for (int i = 0; i < 5; i++)
        for (int j = 0; j <= 2; j++)
            check(i, j, 0, 1);

    // Vertical
    for (int i = 0; i <= 2; i++)
        for (int j = 0; j < 5; j++)
            check(i, j, 1, 0);

    // Diagonal: top-left to bottom-right
    for (int i = 0; i <= 2; i++)
        for (int j = 0; j <= 2; j++)
            check(i, j, 1, 1);

    // Diagonal: top-right to bottom-left
    for (int i = 0; i <= 2; i++)
        for (int j = 2; j < 5; j++)
            check(i, j, 1, -1);

    return count;
}


// Update board
bool five_by_five_XOBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;

    return true;
}
// Check winner
bool five_by_five_XOBoard::is_win(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) > count_sequences(opponent);
}


// Check loser
bool five_by_five_XOBoard::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) < count_sequences(opponent);
}


// Check draw
bool five_by_five_XOBoard::is_draw(const bgf::Player<char>& player) const {

    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();
    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) == count_sequences(opponent);
}

// Get empty cells
vector<bgf::Move<char>>
five_by_five_XOBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < columns; j++) {

            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// ==================== five_by_five_XOConsoleUI ====================

five_by_five_XOConsoleUI::five_by_five_XOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// Setup players
array<shared_ptr<bgf::Player<char>>, 2>
five_by_five_XOConsoleUI::setup_players() {

    string player1_name, player2_name;

    int choice1, choice2;

    // Player X
    cout << "Enter Player X name: ";
    getline(cin >> ws, player1_name);

    cout << "\nChoose Player X type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    cin >> choice1;

    while (choice1 != 1 && choice1 != 2) {

        cout << "Invalid choice. Enter 1 or 2: ";
        cin >> choice1;
    }


    // Player O
    cout << "\nEnter Player O name: ";
    getline(cin >> ws, player2_name);

    cout << "\nChoose Player O type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    cin >> choice2;

    while (choice2 != 1 && choice2 != 2) {

        cout << "Invalid choice. Enter 1 or 2: ";
        cin >> choice2;
    }


    shared_ptr<bgf::Player<char>> player1;
    shared_ptr<bgf::Player<char>> player2;


    // Create Player X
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


    // Create Player O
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
five_by_five_XOConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    const bgf::Board<char>* current_board =
        player.get_board_ptr();

    cout << "\n" << player.get_name()
         << "'s turn (" << player.get_symbol() << ")\n";


    while (true) {

        // Get row
        cout << "Enter row (0-4): ";

        if (!(cin >> x)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Invalid input, please try again!\n";

            continue;
        }


        // Get column
        cout << "Enter column (0-4): ";

        if (!(cin >> y)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Invalid input, please try again!\n";

            continue;
        }


        // Check boundaries
        if (x < 0 || x >= 5 || y < 0 || y >= 5) {

            cout << "Invalid position! Enter numbers from 0 to 4.\n";

            continue;
        }


        // Check if cell is empty
        if (current_board->get_cell(x, y) != ' ') {

            cout << "This cell is already used. Choose another one.\n";

            continue;
        }


        // Return valid move
        return bgf::Move<char>(
            x,
            y,
            player.get_symbol()
        );
    }
}