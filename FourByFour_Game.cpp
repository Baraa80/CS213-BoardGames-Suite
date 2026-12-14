#include "FourByFour_Game.h"
#include <cmath>
#include <iostream>
#include <limits>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    for (int col = 0; col < columns; ++col) {
        board[0][col] = (col % 2 == 0) ? 'X' : 'O';
        board[3][col] = (col % 2 == 0) ? 'O' : 'X';
    }
}

bool FourByFourBoard::is_valid_step(int from_x, int from_y, int to_x, int to_y, char sym) const {
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) {
        return false;
    }
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK) {
        return false;
    }
    return (std::abs(to_x - from_x) + std::abs(to_y - from_y)) == 1;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    auto origin = move.get_origin();
    if (!origin.has_value()) {
        return false;
    }

    int from_x = origin->first;
    int from_y = origin->second;
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!is_valid_step(from_x, from_y, to_x, to_y, sym)) {
        return false;
    }

    board[to_x][to_y] = sym;
    board[from_x][from_y] = BLANK;
    ++n_moves;
    return true;
}

bool FourByFourBoard::has_three_in_a_row(char sym) const {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym) {
                return true;
            }
        }
    }
    for (int c = 0; c < columns; ++c) {
        for (int r = 0; r <= rows - 3; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym) {
                return true;
            }
        }
    }
    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym) {
                return true;
            }
        }
    }
    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym) {
                return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool FourByFourBoard::is_lose(const bgf::Player<char>& player) const {
    char opp = (player.get_symbol() == 'X') ? 'O' : 'X';
    return has_three_in_a_row(opp);
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return (!has_three_in_a_row('X') && !has_three_in_a_row('O') && n_moves >= 80);
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == symbol) {
                for (int dir = 0; dir < 4; ++dir) {
                    int nr = r + dx[dir];
                    int nc = c + dy[dir];
                    if (is_valid_step(r, c, nr, nc, symbol)) {
                        valid_moves.emplace_back(nr, nc, symbol, r, c);
                    }
                }
            }
        }
    }
    return valid_moves;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x = -1, from_y = -1, to_x = -1, to_y = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter move [from_row from_col to_row to_col] (0-3): ";
    if (!(std::cin >> from_x >> from_y >> to_x >> to_y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}