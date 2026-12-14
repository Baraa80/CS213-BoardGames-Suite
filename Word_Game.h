#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary;   

    void load_dictionary(const std::string& filename);
    bool is_word(const std::string& s) const;     

public:
    WordBoard(const std::string& dictionary_file = "dic.txt");

    bool has_word() const;                       

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 3;         

    std::mt19937 rng{ std::random_device{}() }; 

    int minimax(WordBoard& board, int depth, int alpha, int beta, bool maximizing) const;

public:
    WordMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
