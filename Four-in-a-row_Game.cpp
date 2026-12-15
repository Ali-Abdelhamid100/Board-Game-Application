#include "Four-in-a-row_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourBoard::FourBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int row= -1;
    int y = move.get_y();
    char sym = move.get_symbol();
    if(y<0 || y>= columns)return false;

 for(int i=rows-1 ; i>=0 ; i--){
    if(board[i][y]==BLANK){
        row=i;
        break;
    }
 }

 if(row==-1)
 return false;

    board[row][y] = sym;
    ++n_moves;
    return true;
}


bool FourBoard::undo_move(const bgf::Move<char>& move) {
    int y = move.get_y();

    for(int i=0;i<rows;i++){
    if ( board[i][y] =!BLANK) {
        board[i][y] =BLANK; 
        --n_moves;
        return true;
    }
}
return false;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < rows; ++i) {
        for(int j =0 ; j < columns ; ++j){
            if(board[i][j]!=s)continue;
        

        if (j+3 < columns && board[i][j] == s && board[i][j+1] == s && board[i][j+2] == s && board[i][j+3]== s )
           return true;

        if(i+3<rows && board[i][j] == s && board[i+1][j] == s && board[i+2][j] == s && board[i+3][j]==s)
           return true;

        if(i+3<rows && j+3 < columns && board[i][j] == s && board[i+1][j+1] == s && board[i+2][j+2] == s && board[i+3][j+3]==s)
           return true;

        if(i+3<rows && j-3>=0 && board[i][j] == s && board[i+1][j-1] == s && board[i+2][j-2] == s && board[i+3][j-3]==s)  
            return true;    
        }
    }
    return false;
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourBoard::clone() const {
    return std::make_unique<FourBoard>(*this);
}

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(42 - n_moves);
        for (int j = 0; j < columns; ++j) {
            if (board[0][j] == BLANK) {
                moves.emplace_back(0, j, symbol);
            }
        }
    return moves;
}

FourMinimaxPlayer::FourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self)) return 100 - depth;
    if (sim_board.is_win(opp)) return depth - 100;

    const int MAX_DEPTH = 5;   // stop searching here
    if (depth >= MAX_DEPTH || sim_board.is_draw(self)) return 0;

    int best = is_maximizing ? -1000 : 1000;
    char turn = is_maximizing ? symbol : opponent_symbol();
    for (const auto& move : sim_board.get_valid_moves(turn)) {
        auto child = sim_board.clone();   // try the move on a copy
        child->update_board(move);
        int score = minimax(*child, depth + 1, !is_maximizing);
        best = is_maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> FourMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;
    int best = -1000;
    for (const auto& move : board->get_valid_moves(symbol)) {
        auto child = board->clone();
        child->update_board(move);
        int score = minimax(*child, 0, false);
        // on equal scores, prefer the column nearer the centre
        if (!best_move || score > best ||
            (score == best && std::abs(move.get_y() - 3) < std::abs(best_move->get_y() - 3))) {
            best = score;
            best_move = move;
        }
    }
    return best_move;
}

FourConsoleUI::FourConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FourMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter y (0 to 6): ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter number between 0 and 6: ";
    }

    return bgf::Move<char>(0, y, player.get_symbol());
}
