#include "4_x_4_XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== four_x_four_XOBoard ====================

four_x_four_XOBoard::four_x_four_XOBoard()
    : bgf::Board<char>(4, 4) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                board[i][j] = BLANK;
            }
        }
        board[0][0] = 'X'; board[0][1] = 'O'; board[0][2] = 'X'; board[0][3] = 'O';
        board[3][0] = 'O'; board[3][1] = 'X'; board[3][2] = 'O'; board[3][3] = 'X';
}

// Undo a move by moving the token back to its original position which is needed for the Minimax algorithm to work correctly
bool four_x_four_XOBoard::undo_move(
    const bgf::Move<char>& move) {

    if (!move.has_origin())
        return false;

    int x = move.get_x();
    int y = move.get_y();

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    char sym = move.get_symbol();

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y))
        return false;

    if (board[x][y] != sym || board[from_x][from_y] != BLANK)
        return false;

    board[from_x][from_y] = sym;
    board[x][y] = BLANK;

    return true;
}


// Rules: Players take turns moving one of their tokens to an adjacent (horizontal or vertical) empty square. Tokens cannot move diagonally or jump over other tokens.
bool four_x_four_XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (!move.has_origin()) {
        return false; // Move must have an origin for this game
    }

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();

    if (!in_bounds(from_x, from_y) || board[from_x][from_y] != sym) {
        return false;
    }

    // Check if the move is adjacent (horizontal or vertical)
    if (!((std::abs(from_x - x) == 1 && from_y == y) || (std::abs(from_y - y) == 1 && from_x == x))) {
        return false;
    }

    board[from_x][from_y] = BLANK; // Clear the original position
    board[x][y] = sym; // Place the symbol in the new position
    return true;
}

// Winning Condition: The first player to align three of their tokens in a row, column, or diagonal wins.
bool four_x_four_XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s) ||
            (board[i][1] == s && board[i][2] == s && board[i][3] == s) ||
            (board[1][i] == s && board[2][i] == s && board[3][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][3] == s && board[1][2] == s && board[2][1] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s) || 
        (board[0][1] == s && board[1][2] == s && board[2][3] == s) ||
        (board[1][0] == s && board[2][1] == s && board[3][2] == s) ||
        (board[1][3] == s && board[2][2] == s && board[3][1] == s) ||
        (board[1][1] == s && board[2][2] == s && board[3][3] == s) ||
        (board[1][2] == s && board[2][1] == s && board[3][0] == s);
}

bool four_x_four_XOBoard::is_draw(const bgf::Player<char>& player) const {
    // if there is no available moves
    return !is_win(player) && get_valid_moves(player.get_symbol()).empty();
}

std::unique_ptr<bgf::Board<char>> four_x_four_XOBoard::clone() const {
    return std::make_unique<four_x_four_XOBoard>(*this);
}

// Rules: Players take turns moving one of their tokens to an adjacent (horizontal or vertical) empty square. Tokens cannot move diagonally or jump over other tokens.

std::vector<bgf::Move<char>>
four_x_four_XOBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (board[i][j] != symbol)
                continue;

            for (int k = 0; k < 4; ++k) {

                int new_x = i + dx[k];
                int new_y = j + dy[k];

                if (in_bounds(new_x, new_y) &&
                    board[new_x][new_y] == BLANK) {

                    moves.emplace_back(
                        new_x, new_y, symbol, i, j
                    );
                }
            }
        }
    }

    return moves;
}


// ==================== four_x_four_XOMinimaxPlayer ====================

four_x_four_XOMinimaxPlayer::four_x_four_XOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) { 
}

char four_x_four_XOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// Minimax algorithm for the 4x4 XO game with a depth limit to prevent excessive computation time
int four_x_four_XOMinimaxPlayer::minimax(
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
four_x_four_XOMinimaxPlayer::choose_move() {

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

// ==================== four_x_four_XOConsoleUI ====================

four_x_four_XOConsoleUI::four_x_four_XOConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> four_x_four_XOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<four_x_four_XOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> four_x_four_XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    int from_x, from_y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), Enter the source positions: ";

    while (!(std::cin >> from_x >> from_y) || from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::cout << "Enter the destination positions: ";
    while (!(std::cin >> x >> y) || x < 0 || x > 3 || y < 0 || y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}