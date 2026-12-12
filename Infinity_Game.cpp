#include "Infinity_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== InfinityBoard ====================

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::has_three(char symbol) const {
    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) ||
            (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)) {
            return true;
        }
    }

    return (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) ||
           (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol);
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || winner != '\0') {
        return false;
    }

    // Determine which deque to use based on the symbol
    std::deque<std::pair<int, int>> & moves = (sym == 'X') ? x_moves : o_moves;

    // If the player already has 3 moves on the board, remove the oldest one
    if (moves.size() == 3) {
        auto oldest_sym = moves.front();
        board[oldest_sym.first][oldest_sym.second] = BLANK;
        moves.pop_front();
    }

    // Place the new move on the board
    board[x][y] = sym;
    moves.push_back({x, y});

    n_moves++;

    // Check for a win after the move
    if (has_three(sym)) {
        winner = sym;
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return winner == player.get_symbol();
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false; // Infinity Tic-Tac-Toe cannot end in a draw
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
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

// ==================== InfinityBoardUI ====================

InfinityBoardUI::InfinityBoardUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityBoardUI::setup_players() {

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

std::optional<bgf::Move<char>> InfinityBoardUI::get_human_move(const bgf::Player<char>& player) {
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