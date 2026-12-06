#pragma once
#include "BoardGame_Framework.h"

class NumericalBoardUI : public bgf::ConsoleUI<int> {
public:
 NumericalBoardUI();
 std::array<std::shared_ptr<bgf::Player<int>>,2>
 setup_players() override;
 std::optional<bgf::Move<int>>
 get_human_move(const bgf::Player<int>& player) override;

};