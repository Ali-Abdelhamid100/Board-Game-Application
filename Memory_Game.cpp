#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== MemoryBoard ====================

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] != BLANK) {
                display[i][j] = '#';
            }
        }
    }

    return display;
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== MemoryConsoleUI ====================

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {

    std::string player1_name, player2_name;
    int choice1, choice2;

    std::cout << "Enter Player 1 name: ";
    std::getline(std::cin >> std::ws, player1_name);

    std::cout << "Choose Player 1 type:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";

    std::cin >> choice1;

    while (choice1 != 1 && choice1 != 2) {
        std::cout << "Invalid choice. Enter 1 or 2: ";
        std::cin >> choice1;
    }

    std::cout << "Enter Player 2 name: ";
    std::getline(std::cin >> std::ws, player2_name);

    std::cout << "Choose Player 2 type:\n";
    std::cout << "1. Human\n";
    std::cout << "2. Random Computer\n";

    std::cin >> choice2;

    while (choice2 != 1 && choice2 != 2) {
        std::cout << "Invalid choice. Enter 1 or 2: ";
        std::cin >> choice2;
    }

    std::shared_ptr<bgf::Player<char>> player1;
    std::shared_ptr<bgf::Player<char>> player2;

    if (choice1 == 1) {
        player1 =std::make_shared<bgf::Player<char>>(
            player1_name, 'X', bgf::PlayerType::HUMAN
        );
    }
    else {
        player1 = std::make_shared<bgf::RandomPlayer<char>>(
            player1_name, 'X'
        );
    }

    if (choice2 == 1) {
        player2 = std::make_shared<bgf::Player<char>>(
            player2_name, 'O', bgf::PlayerType::HUMAN
        );
    }
    else {
        player2 = std::make_shared<bgf::RandomPlayer<char>>(
            player2_name, 'O'
        );
    }

    return { player1, player2 };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}