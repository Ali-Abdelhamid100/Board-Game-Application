#include "NumericalBoardUI.h"
using namespace std;

// Constructor
NumericalBoardUI::NumericalBoardUI()
    : ConsoleUI<int>(3) {
}

// Setup two players
array<shared_ptr<bgf::Player<int>>, 2>
NumericalBoardUI::setup_players() {

    string player1_name, player2_name;
    int choice1, choice2;

    cout << "Enter Player 1 name: ";
    getline(cin >> ws, player1_name);

    cout << "Choose Player 1 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    cin >> choice1;

    while (choice1 != 1 && choice1 != 2) {
        cout << "Invalid choice. Enter 1 or 2: ";
        cin >> choice1;
    }

    cout << "Enter Player 2 name: ";
    getline(cin >> ws, player2_name);

    cout << "Choose Player 2 type:\n";
    cout << "1. Human\n";
    cout << "2. Random Computer\n";

    cin >> choice2;

    while (choice2 != 1 && choice2 != 2) {
        cout << "Invalid choice. Enter 1 or 2: ";
        cin >> choice2;
    }

    shared_ptr<bgf::Player<int>> player1;
    shared_ptr<bgf::Player<int>> player2;

    if (choice1 == 1) {
        player1 = make_shared<bgf::Player<int>>(
            player1_name, 1, bgf::PlayerType::HUMAN
        );
    }
    else {
        player1 = make_shared<bgf::RandomPlayer<int>>(
            player1_name, 1
        );
    }

    if (choice2 == 1) {
        player2 = make_shared<bgf::Player<int>>(
            player2_name, 2, bgf::PlayerType::HUMAN
        );
    }
    else {
        player2 = make_shared<bgf::RandomPlayer<int>>(
            player2_name, 2
        );
    }

    return { player1, player2 };
}

// Get a move from the human player
optional<bgf::Move<int>>
NumericalBoardUI::get_human_move(const bgf::Player<int>& player) {

    int x, y, number;

    const bgf::Board<int>* current_board =
        player.get_board_ptr();

    cout << "\n" << player.get_name() << "'s turn\n";

    if (player.get_symbol() == 1) {
        cout << "Choose an ODD number (1,3,5,7,9)\n";
    }
    else {
        cout << "Choose an EVEN number (2,4,6,8)\n";
    }

    while (true) {

        cout << "Enter row (0-2): ";

        if (!(cin >> x)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, please try again!\n";
            continue;
        }

        cout << "Enter column (0-2): ";

        if (!(cin >> y)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, please try again!\n";
            continue;
        }

        cout << "Enter your number (1-9): ";

        if (!(cin >> number)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, please try again!\n";
            continue;
        }

        if (x < 0 || x >= 3 || y < 0 || y >= 3) {
            cout << "Invalid input, please try again!\n";
            continue;
        }

        if (current_board->get_cell(x, y) != 0) {
            cout << "This cell is already used.\n";
            continue;
        }

        if (number < 1 || number > 9) {
            cout << "Number must be between 1 and 9.\n";
            continue;
        }

        if ((player.get_symbol() == 1 && number % 2 == 0) ||
            (player.get_symbol() == 2 && number % 2 != 0)) {
            cout << "You can not use this number.\n";
            continue;
        }

        bool used = false;

        for (int i = 0; i < current_board->get_rows(); i++) {
            for (int j = 0; j < current_board->get_columns(); j++) {

                if (current_board->get_cell(i, j) == number) {
                    used = true;
                    break;
                }
            }

            if (used) {
                break;
            }
        }

        if (used) {
            cout << "This number is already used.\n";
            continue;
        }

        return bgf::Move<int>(x, y, number);
    }
}