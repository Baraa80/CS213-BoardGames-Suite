#pragma once
// Infinity Tic-Tac-Toe (Game 11) - built on top of BoardGame_Framework.h (not modified)

#include "BoardGame_Framework.h"
#include <array>
#include <deque>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

// Board: 3x3, only the last 6 marks stay on the board.
class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr std::size_t MAX_MARKS = 6;   // 3 marks per player at most

    // Order in which marks were placed (front = oldest).
    std::deque<std::pair<int, int>> history;

    bool has_line(char s) const;                  // does symbol s have 3 in a row?

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;   // always false (infinite game)

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    // Shows the mark that will vanish next in lowercase (x / o) as a warning.
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
