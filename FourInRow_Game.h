#pragma once
// Game 2: Four-in-a-row (Connect 4)
// 6 rows x 7 columns. Players choose a COLUMN and the mark falls to the lowest
// empty cell of that column. The first to get 4 in a row (horizontal, vertical
// or diagonal) wins.

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int lowest_empty_row(int col) const;        // row where a mark would land (-1 if column is full)

public:
    FourBoard();                                // 6 rows, 7 columns

    bool has_four(char s) const;                // does symbol s have 4 in a row?

    // NOTE: only the COLUMN (move.get_y()) matters. The board finds the row itself
    // because the mark falls down.
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class FourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
