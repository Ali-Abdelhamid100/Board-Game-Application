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
    int symbol = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        symbol < 1 || symbol > 9 ||
        is_number_used(symbol)) {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;

    return true;
}
std::vector<bgf::Move<int>>
NumericalBoard::get_valid_moves(int symbol) const{
    std::vector<bgf::Move<int>> moves;
    for(int i=0 ; i < rows ; i++){
        for(int j=0 ; j < columns ; j++){
            if (board[i][j] == BLANK)
            {
                for(int num = 1; num <= 9 ; num++){
                    if((symbol == 1 && num % 2 != 0) || (symbol == 2 && num % 2 == 0)){
                        if(!is_number_used(num)){
                            moves.push_back(bgf::Move<int>(i,j,num));
                        }
                    }
                }
            }
            
        }
    }
    return moves;
}

