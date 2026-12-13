#include "Pyramid_XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Pyramid_XOBoard ====================
// Board: A pyramid structure with a base of five squares, a middle row of three, and one square at the top.
Pyramid_XOBoard::Pyramid_XOBoard()
    : bgf::Board<char>(3, 5) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                board[i][j] = BLANK;
            }
        }
}

bool Pyramid_XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || (x == 0 && y == 0) || (x == 0 && y == 1) ||
        (x == 1 && y == 0) || (x == 0 && y == 3) || (x == 0 && y == 4) || (x == 1 && y == 4)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Pyramid_XOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Pyramid_XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    if ((board[1][1] == s && board[1][2] == s && board[1][3] == s) ||
        (board[0][2] == s && board[1][2] == s && board[2][2] == s) ||
        (board[2][0] == s && board[2][1] == s && board[2][2] == s) ||
        (board[2][1] == s && board[2][2] == s && board[2][3] == s) ||
        (board[2][2] == s && board[2][3] == s && board[2][4] == s)){
        return true;
    }

    return ((board[0][2] == s && board[1][1] == s && board[2][0] == s) ||
        (board[0][2] == s && board[1][3] == s && board[2][4] == s));
}

bool Pyramid_XOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Pyramid_XOBoard::clone() const {
    return std::make_unique<Pyramid_XOBoard>(*this);
}


std::vector<bgf::Move<char>> Pyramid_XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        int start = (i == 0) ? 2 : (i == 1) ? 1 : 0; // Starting column index for each row
        int end = (i == 0) ? 2 : (i == 1) ? 3 : 4; // Ending column index for each row

        for (int j = start; j <= end; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== Pyramid_XOMinimaxPlayer ====================

Pyramid_XOMinimaxPlayer::Pyramid_XOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) { 
}

char Pyramid_XOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// Minimax algorithm for the 4x4 XO game with a depth limit to prevent excessive computation time
int Pyramid_XOMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    // Create temporary player objects for evaluation
    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    // Create a temporary opponent player object for evaluation
    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self_probe))
        return 10 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 10;

    const int MAX_DEPTH = 6;

    if (depth >= MAX_DEPTH)
        return 0;

    char current_symbol = is_maximizing
        ? this->symbol
        : opponent_symbol();

    auto moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    // If maximizing, try to get the highest score
    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth + 1, false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth + 1, true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}

 
std::optional<bgf::Move<char>>
Pyramid_XOMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    // Get all valid moves for the current player
    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    // Every fourth move is random
    if (smart_moves_count == 3) {

        smart_moves_count = 0;

        std::uniform_int_distribution<int> dist(
            0, static_cast<int>(candidates.size()) - 1
        );

        return candidates[dist(rng)];
    }

    // Smart move using Minimax
    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {

        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    if (best_move)
        ++smart_moves_count;

    return best_move;
}

// ==================== Pyramid_XOConsoleUI ====================

Pyramid_XOConsoleUI::Pyramid_XOConsoleUI()
    : bgf::ConsoleUI<char>(3) { // Initialize with 3 rows
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Pyramid_XOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Pyramid_XOMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


void Pyramid_XOConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int cell_width = 3;
    int slot_width = cell_width + 2; // Width of each slot including borders

    // Print column headers
    std::cout << "\n    ";

    for (int j = 0; j < 5; ++j) 
        std::cout << "  " << j << "  ";

    std::cout << "\n";

    // Print pyramid rows
    for (int i = 0; i < 3; ++i) {

        int start = (i == 0) ? 2 : (i == 1) ? 1 : 0; // Starting column index for each row
        int end = (i == 0) ? 2 : (i == 1) ? 3 : 4; // Ending column index for each row

        int count = end - start + 1; // Number of cells in the current row

        // Indentation
        std::string spaces(slot_width * start, ' ');

        // Print separator with exact row width
        std::cout << (i == 0 ? "    " : "\n    ") << spaces
                  << std::string(slot_width * count + 1, '-') << "\n"; 

        // Print row number and cells
        std::cout << std::setw(2) << i << "  " << spaces << "|";

        for (int j = start; j <= end; ++j) 
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";

        // Print separator after the last row
        if (i == 2) {
            std::cout << "\n    " << spaces
                      << std::string(slot_width * count + 1, '-') << "\n";
        }
    }

    std::cout << std::endl;
}

std::optional<bgf::Move<char>> Pyramid_XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), Enter x (0 to 2) and inside the boundies of the pyramid: ";

    while (!(std::cin >> x) || x < 0 || x > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), Enter y (0 to 4) and inside the boundies of the pyramid: ";

    while (!(std::cin >> y) || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}