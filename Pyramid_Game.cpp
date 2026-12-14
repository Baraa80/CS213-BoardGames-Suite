#include "Pyramid_Game.h"
#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidBoard::is_pyramid_cell(int x, int y) const {
    if (x == 0) {
        return y == 0;
    }
    if (x == 1) {
        return y >= 0 && y <= 2;
    }
    if (x == 2) {
        return y >= 0 && y <= 4;
    }
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_pyramid_cell(x, y)) {
        return false;
    }
    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::has_three_in_a_row(char sym) const {
    if (board[1][0] == sym && board[1][1] == sym && board[1][2] == sym) {
        return true;
    }
    for (int c = 0; c <= 2; ++c) {
        if (board[2][c] == sym && board[2][c + 1] == sym && board[2][c + 2] == sym) {
            return true;
        }
    }
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }
    if (board[0][0] == sym && board[1][0] == sym && board[2][0] == sym) {
        return true;
    }
    if (board[0][0] == sym && board[1][2] == sym && board[2][4] == sym) {
        return true;
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool PyramidBoard::is_lose(const bgf::Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return has_three_in_a_row(opp);
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (!has_three_in_a_row('X') && !has_three_in_a_row('O') && n_moves >= 9);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_pyramid_cell(r, c) && board[r][c] == BLANK) {
                valid_moves.emplace_back(r, c, symbol);
            }
        }
    }
    return valid_moves;
}

PyramidConsoleUI::PyramidConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidConsoleUI::setup_players() {
    std::string p1_name = prompt_player_name("Player 1 (X)");
    bgf::PlayerType p1_type = prompt_player_type("Player 1 (X)");
    std::string p2_name = prompt_player_name("Player 2 (O)");
    bgf::PlayerType p2_type = prompt_player_type("Player 2 (O)");

    auto make_player = [](const std::string& name, char sym, bgf::PlayerType type) -> std::shared_ptr<bgf::Player<char>> {
        if (type == bgf::PlayerType::RANDOM || type == bgf::PlayerType::AI) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return {
        make_player(p1_name, 'X', p1_type),
        make_player(p2_name, 'O', p2_type)
    };
}

std::optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-2) and col (0-4): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}