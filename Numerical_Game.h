#pragma once

#include "BoardGame_Framework.h"

// ==================== NumericalBoard ====================
class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    bool is_number_used(int num) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

// ==================== NumericalBoardUI ====================
class NumericalBoardUI : public bgf::ConsoleUI<int> {
public:
 NumericalBoardUI();
 std::array<std::shared_ptr<bgf::Player<int>>,2>
 setup_players() override;
 std::optional<bgf::Move<int>>
 get_human_move(const bgf::Player<int>& player) override;

};