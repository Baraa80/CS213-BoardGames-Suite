#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_S = 0; // نقاط اللاعب صاحب حرف S
    int score_U = 0; // نقاط اللاعب صاحب حرف U

    // دالة مساعدة تحسب عدد الـ SUS الجديدة التي تكونت بسبب آخر حركة في (x, y)
    [[nodiscard]] int count_new_sus(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    [[nodiscard]] bool is_win(const bgf::Player<char>& player) const override;
    [[nodiscard]] bool is_lose(const bgf::Player<char>& player) const override;
    [[nodiscard]] bool is_draw(const bgf::Player<char>& player) const override;

    [[nodiscard]] std::unique_ptr<bgf::Board<char>> clone() const override;
    [[nodiscard]] std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    [[nodiscard]] int get_score(char symbol) const { return (symbol == 'S') ? score_S : score_U; }
};

class SUSSmartPlayer : public bgf::Player<char> {
private:
    [[nodiscard]] char opponent_symbol() const;
    int minimax(SUSBoard& sim_board, int depth, bool is_maximizing) const;

public:
    SUSSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUSConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};