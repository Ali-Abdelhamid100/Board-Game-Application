#include "Diamond_Game.h"

// DiamondBoard class implementation
// Constructor
DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, BLANK) {}

//checking if the cell is in the valid diamond shape
bool DiamondBoard::cell_validation(int x, int y) const {
if (x < 0 || x >= 7 || y < 0 || y >= 7) {
        return false;
    }

    int distance_from_center = (x >= 3) ? x - 3 : 3 - x;

    return (y >= distance_from_center && y <= 6 - distance_from_center);
    
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!cell_validation(x, y)) {
        return false;
    }
    
    if (this->board[x][y] != BLANK) {
        return false;
    }

    this->board[x][y] = move.get_symbol();
    this->n_moves++;
    return true;
}
    

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int x = 0; x < 7; ++x) {
        for (int y = 0; y < 7; ++y) {
            if (cell_validation(x, y) && this->board[x][y] == BLANK) {
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


bool DiamondBoard::check_lines(char symbol, int x, int y, int dx, int dy, int length) const {
for (int i = 0; i < length; ++i) {
        int new_x = x + i * dx;
        int new_y = y + i * dy;

        if (!cell_validation(new_x, new_y) || this->board[new_x][new_y] != symbol) {
            return false;
        }
    }
    return true;
}


bool DiamondBoard::check_winning(char symbol) const {
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    bool has_three [4] = {false, false, false, false};
    bool has_four [4] = {false, false, false, false};

    for (int x = 0; x < 7; ++x) {
        for (int y = 0; y < 7; ++y) {
            for (int d = 0; d < 4; ++d) {
                if (check_lines(symbol, x, y, dx[d], dy[d], 3)) {
                    has_three[d] = true;
                }
                if (check_lines(symbol, x, y, dx[d], dy[d], 4)) {
                    has_four[d] = true;
                }
            }
        }
    }
    
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (i != j && has_three[i] && has_four[j]) {
                return true;
            }
        }
    }
    return false;
}


bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return check_winning(player.get_symbol());
}



bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty() && !is_win(player);
}



std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}



std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(7, std::vector<char>(7, '#'));

    for (int x = 0; x < 7; ++x) {
        for (int y = 0; y < 7; ++y) {
            if (cell_validation(x, y)) {
                display[x][y] = this->board[x][y];
            }
        }
    }

    return display;
}


// DiamondConsoleUI class implementation

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string player1_name = prompt_player_name("Player 1");
    int choice1 ;
    std::cout << "Choose Player 1 type:\n"
                << "1. Human\n"
                << "2. Random Computer\n ";

    while(!(std::cin >> choice1) || choice1 < 1 || choice1 > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    bgf::PlayerType player1_type = (choice1 == 1) ? bgf::PlayerType::HUMAN : bgf::PlayerType::RANDOM;

    std::string player2_name = prompt_player_name("Player 2");
    int choice2 ;
    std::cout << "Choose Player 2 type:\n"
                << "1. Human\n"
                << "2. Random Computer\n ";

    while(!(std::cin >> choice2) || choice2 < 1 || choice2 > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    bgf::PlayerType player2_type = (choice2 == 1) ? bgf::PlayerType::HUMAN : bgf::PlayerType::RANDOM;

    if (player1_type == bgf::PlayerType::RANDOM) {
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(player1_name, 'X');
    } else {
        players[0] = std::make_shared<bgf::Player<char>>(player1_name, 'X', bgf::PlayerType::HUMAN);
    }

    if (player2_type == bgf::PlayerType::RANDOM) {
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(player2_name, 'O');
    } else {
        players[1] = std::make_shared<bgf::Player<char>>(player2_name, 'O', bgf::PlayerType::HUMAN);
    }
    return players;
}


std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    std::cout<< '\n' << player.get_name() << " (" << player.get_symbol() << ")" <<'\n';
    std::cout << "please enter row number (0 to 6): ";
    std::cin >> x;

    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    std::cout << "please enter column number (0 to 6): ";
    std::cin >> y;

    if (!std::cin) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }


const DiamondBoard* board = dynamic_cast<const DiamondBoard*>(player.get_board_ptr());
    if (board == nullptr || !board->cell_validation(x, y) || board->get_cell(x, y) != ' ') {
        return std::nullopt;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}    