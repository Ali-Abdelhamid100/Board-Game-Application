#include "BoardGame_Framework.h"
#include "Pyramid_XO_Game.h"
#include "Infinity_Game.h"
#include "4_x_4_XO_Game.h"
#include "Numerical_Game.h"
#include "Memory_Game.h"
#include "SUS_Game.h"
#include "Four-in-a-row_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "5_5_XO_Game.h"
#include "Word_Game.h"
#include <iostream>
#include <limits>
#include <memory>

void play_pyramid_tic_tac_toe() {
    auto ui = std::make_shared<Pyramid_XOConsoleUI>();
    auto board = std::make_shared<Pyramid_XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity_tic_tac_toe() {
    auto ui = std::make_shared<InfinityBoardUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_x_four_tic_tac_toe() {
    auto ui = std::make_shared<four_x_four_XOConsoleUI>();
    auto board = std::make_shared<four_x_four_XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_tic_tac_toe() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical_tic_tac_toe() {
    auto ui = std::make_shared<NumericalBoardUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_5_5_XO() {

    auto ui = std::make_shared<five_by_five_XOConsoleUI>();
    auto board = std::make_shared<five_by_five_XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_word_tic_tac_toe(){
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_tic_tac_toe() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_tic_tac_toe() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_SUS() {

    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Four_in_a_row() {

    auto ui = std::make_shared<FourConsoleUI>();
    auto board = std::make_shared<FourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==================================\n"
                    << "       FCAI Board Games Menu       \n"
                    << "==================================\n"
                    << "1. SUS (3x3)\n"
                    << "2. Four-in-a-Row (6x7)\n"
                    << "3. 5x5 Tic-Tac-Toe\n"
                    << "4. Word Tic-Tac-Toe (3x3)\n"
                    << "5. Misere Tic-Tac-Toe (3x3)\n"
                    << "6. Diamond Tic-Tac-Toe (7x7)\n"
                    << "7. 4x4 Tic-Tac-Toe\n"
                    << "8. Pyramid Tic-Tac-Toe\n"
                    << "9. Numerical Tic-Tac-Toe (3x3)\n"
                    << "10. Infinity Tic-Tac-Toe (3x3)\n"
                    << "11. Memory Tic-Tac-Toe (3x3)\n"
                    << "0. Exit\n"
                    << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {
        case 1:
            play_SUS();
            break;
        case 2:
            play_Four_in_a_row();    
            break;
        case 3:
            play_5_5_XO();
            break;
        case 4:
            play_word_tic_tac_toe();
            break;
        case 5:
            play_misere_tic_tac_toe();
            break;
        case 6:
            play_diamond_tic_tac_toe();
            break;
        case 7:
            play_four_x_four_tic_tac_toe();
            break;
        case 8:
            play_pyramid_tic_tac_toe();
            break;
        case 9:
            play_numerical_tic_tac_toe();
            break;
        case 10:
            play_Infinity_tic_tac_toe();
            break;
        case 11:
            play_memory_tic_tac_toe();
            break;
        

        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }

    return 0;
}
