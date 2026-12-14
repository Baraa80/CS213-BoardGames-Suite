#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "Numerical_Game.h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>
#include "Memory_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "TTT5_Game.h"
#include "Word_Game.h"
#include "FourInRow_Game.h"


void play_sus() {
    const auto ui = std::make_shared<SUSConsoleUI>();
    const auto board = std::make_shared<SUSBoard>();
    const auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    const auto ui = std::make_shared<NumericalConsoleUI>();
    const auto board = std::make_shared<NumericalBoard>();
    const auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    const auto ui = std::make_shared<InfinityConsoleUI>();
    const auto board = std::make_shared<InfinityBoard>();
    const auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_ttt5() {
    const auto ui = std::make_shared<TTT5ConsoleUI>();
    const auto board = std::make_shared<TTT5Board>();
    const auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_word() {
    const auto ui = std::make_shared<WordConsoleUI>();
    const auto board = std::make_shared<WordBoard>();
    const auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_fourinrow() {
    const auto ui = std::make_shared<FourConsoleUI>();
    const auto board = std::make_shared<FourBoard>();
    const auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
int main() {
    while (true) {
        std::cout << "\n==============================\n"
                  << "   FCAI Board Games Menu\n"
                  << "==============================\n"
                  << "1. SUS Game (3x3)\n"
                  << "2. Numerical Tic-Tac-Toe (3x3)\n"
                  << "3. Infinity Tic-Tac-Toe (3x3)\n"
                  << "4. Memory Tic-Tac-Toe (3x3)\n"
                  << "5. Misere Tic Tac Toe (3x3)\n"
                  << "6. Diamond Tic-Tac-Toe (5x5)\n"
                  << "7. 4x4 Tic-Tac-Toe\n"
                  << "8. Pyramid Tic-Tac-Toe\n"
                  << "9. 5x5 Tic-Tac-Toe\n"
                  << "10. Word Tic-Tac-Toe\n"
                  << "11. Four-in-a-row\n"
                  << "0. Exit\n"
                  << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_sus();
                break;
            case 2:
                play_numerical();
                break;
            case 3:
                play_infinity();
                break;
            case 4:
                play_memory();
                break;
            case 5:
                play_misere();
                break;
            case 6:
                play_diamond();
                break;
            case 7:
                play_four_by_four();
                break;
            case 8:
                play_pyramid();
                break;
            case 9:
                play_ttt5();
                break;
            case 10:
                play_word();
                break;
            case 11:
                play_fourinrow();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
