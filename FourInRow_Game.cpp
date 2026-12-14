#include "FourInRow_Game.h"
#include <iostream>
#include <limits>

// ==================== FourBoard ====================

FourBoard::FourBoard() : bgf::Board<char>(6, 7, BLANK) {}

// Looks from the bottom up for the first empty cell in the column
int FourBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) return -1;
    for (int r = rows - 1; r >= 0; --r)
        if (board[r][col] == BLANK) return r;
    return -1;                                  // column is full
}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    int row = lowest_empty_row(col);            // the mark falls to this row
    if (row == -1) return false;                // bad column or column is full

    board[row][col] = move.get_symbol();
    ++n_moves;
    return true;
}

// Removes the TOP mark of the column (the last one that fell there)
bool FourBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;                               // column was empty
}

// Checks every cell and 4 directions: right, down, down-right, down-left
bool FourBoard::has_four(char s) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                bool all_same = true;
                for (int k = 0; k < 4; ++k) {           // the 4 cells starting at (i,j)
                    int r = i + dr[d] * k;
                    int c = j + dc[d] * k;
                    if (!in_bounds(r, c) || board[r][c] != s) {
                        all_same = false;
                        break;
                    }
                }
                if (all_same) return true;
            }
        }
    }
    return false;
}

bool FourBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourBoard::clone() const {
    return std::make_unique<FourBoard>(*this);
}

// One valid move per column that is not full (x = the row where the mark will land)
std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int col = 0; col < columns; ++col) {
        int row = lowest_empty_row(col);
        if (row != -1) moves.emplace_back(row, col, symbol);
    }
    return moves;
}

// ==================== FourConsoleUI ====================

FourConsoleUI::FourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI) {
            display_message("Smart AI is not available in this version, using Random Computer.");
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    // X plays first
    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

// The human only chooses a COLUMN. The row is not needed because the mark falls.
std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column between 0 and 6: ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());   // row 0 is ignored by the board
}
