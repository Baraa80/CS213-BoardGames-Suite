#pragma once

#include "BoardGame_Framework.h"
#include <set>

class NumericalBoard : public bgf::Board<int> {
private:
    std::set<int> used_numbers;
    [[nodiscard]] bool is_valid_number(int num) const;

public:
    static constexpr int BLANK = 0;

    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    [[nodiscard]] bool is_win(const bgf::Player<int>& player) const override;
    [[nodiscard]] bool is_draw(const bgf::Player<int>& player) const override;
    [[nodiscard]] std::vector<bgf::Move<int>> get_valid_moves(int player_id) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};