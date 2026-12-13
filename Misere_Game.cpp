#include "Misere_Game.h"
#include <iostream>
#include <limits>

// MisereBoard class implementation

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::check_3_in_a_row(char symbol) const {
    // Check rows
    for (int i = 0; i < rows; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < columns; ++j) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }

    return false;
}

// Update the board
bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // Check bound boudraries
    if (!in_bounds(x, y)) {
        return false; 
    }
    //check if the cell is already occupied
    if (board[x][y] != BLANK) {
        return false; 
    }
    // Check if the symbol is valid
    if (symbol != 'X' && symbol != 'O') {
        return false; 
    }
    //place player's move on the board
    board[x][y] = symbol;
    n_moves++;
    return true;
}

//checking winning condition
bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false; 
    // In Misère Tic-Tac-Toe, having 3 in a row causes the player to lose 
}

//checking losing condition
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return check_3_in_a_row(player.get_symbol());
}

//checking draw condition
bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    
    if (n_moves < 9) {
        return false;
    }

    if (check_3_in_a_row('X') || check_3_in_a_row('O')) {
        return false; 
    }

    return true;
}

//calculating valid moves
std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    moves.reserve(9 - n_moves);

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// Cloning the board
std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    auto new_board = std::make_unique<MisereBoard>();
    new_board->board = this->board;
    new_board->n_moves = this->n_moves;
    return new_board;
}




// MisereConsoleUI class implementation

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

// Setting up players
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)-> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        
        int choice ;
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n" ;

            while (!(std::cin >> choice) || choice < 1 || choice > 2) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid choice. Enter 1 or 2: ";
            }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
}
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
    create_player("Player 1", 'X') ,
    create_player("Player 2", 'O')
    };
}

//get human player's move
std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name()<< "'s turn (" << player.get_symbol() << ")\n";
    std::cout << "Enter x and y coordinates (0 to 2): \n" << std::flush;

    while (true) {
        if(!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input, please try again!\n";
            continue;
        }

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            std::cout << "Coordinates out of bounds. Please enter values between 0 and 2.\n";
            continue;
        }

        break;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

