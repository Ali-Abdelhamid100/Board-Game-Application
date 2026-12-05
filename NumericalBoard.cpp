#include "NumericalBoard.h"

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, 0) {
}

bool NumericalBoard::is_number_used(int num) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == num) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        sym < 1 || sym > 9 
        is_number_used(sym)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}
