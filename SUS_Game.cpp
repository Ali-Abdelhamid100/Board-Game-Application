#include"SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

int SUSBoard::count_new_SUS(int x,int y)const{
int count=0;
if(board[x][0]=='S' && board [x][1]=='U'&& board [x][2]=='S')
++count;
if(board[0][y]=='S' && board [1][y]=='U'&& board [2][y]=='S')
++count;
if(x==y && board[0][0]=='S' && board [1][1]=='U'&& board [2][2]=='S')
++count;
if(x+y==2 && board[2][0]=='S' && board [1][1]=='U'&& board [0][2]=='S')
++count;
return count;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? scoreS : scoreU;}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    int newPoints=count_new_SUS(x,y);
    if(sym=='S')
    scoreS+=newPoints;
    else
    scoreU+=newPoints; 
    ++n_moves;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


    
        if (n_moves !=9) {return false;}
        if(s=='S') return scoreS > scoreU;
        if(s=='U') return scoreU > scoreS;     
        return false ;

}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();


    
        if (n_moves !=9) {return false;}
        if(s=='S') return scoreS < scoreU;
        if(s=='U') return scoreU < scoreS;     
        return false ;

}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player) && !is_lose(player);
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {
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

// ==================== SUSMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(
        std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(
    SUSBoard& sim_board,
    int depth,
    bool is_maximizing) const {

    if(sim_board.get_n_moves()==9)
        return sim_board.get_score(this->symbol)-sim_board.get_score(opponent_symbol());

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move :
        
            sim_board.get_valid_moves(this->symbol)) {
                SUSBoard child = sim_board;
                child.update_board(move);
                best_score=std::max(best_score,minimax(child, depth + 1, false));
        }

        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :
             
            sim_board.get_valid_moves(opponent_symbol())) {
                SUSBoard child = sim_board;
                child.update_board(move);
                best_score=std::min(best_score,minimax(child, depth + 1, true));
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>>
SUSMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board) return std::nullopt;

    SUSBoard base = dynamic_cast <const SUSBoard&>(*board);


    std::vector<bgf::Move<char>> candidates =
        base.get_valid_moves(this->symbol);

    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move = std::nullopt;
    for (const auto& move : candidates) {
        SUSBoard child = base;
        child.update_board(move);
        int score = minimax(child, 0, false);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(
                name, symbol);

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    };
}

std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||  y < 0 || y > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n');

        std::cout <<
            "Invalid input. Please enter two numbers "
            "between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
