
#pragma once
 
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <random>

// 7\. 4 x 4 XO Game: An extended version of Tic Tac Toe on a 4x4 board where players move their tokens to create a three-in-a-row alignment.

// ✓ Introduction: An extended version on a larger board where players move their tokens to create a three-in-a-row alignment.

// ✓ Board: A 4x4 grid. Each player starts with four tokens placed in specific starting positions.

// ✓ Rules: Players take turns moving one of their tokens to an adjacent (horizontal or vertical) empty square. Tokens cannot move diagonally or jump over other tokens.

// ✓ Winning Condition: The first player to align three of their tokens in a row, column, or diagonal wins.

class four_x_four_XOBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    four_x_four_XOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class four_x_four_XOMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

    int smart_moves_count = 0; // Count of smart moves made by the AI player
    std::mt19937 rng{ std::random_device{}() }; // Random number generator for random moves

public:
    four_x_four_XOMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class four_x_four_XOConsoleUI : public bgf::ConsoleUI<char> {
public:
    four_x_four_XOConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};