#pragma once
// Game 3: 5x5 Tic-Tac-Toe
// Players fill the board until only ONE cell is empty (24 moves).
// Score = number of 3-in-a-row sequences. The higher score wins.

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <random>
#include <optional>
#include <vector>

class TTT5Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    // Looks at every group of 3 cells in a line. Counts the groups that contain
    // exactly 'need' cells of symbol s and the rest empty.
    // need = 3 -> finished sequences, need = 2 -> "almost" sequences, ...
    int count_windows(char s, int need) const;
    char other_symbol(char s) const { return (s == 'X') ? 'O' : 'X'; }

public:
    static constexpr int TOTAL_MOVES = 24;      // the game ends after 24 moves

    TTT5Board();

    int get_score(char s) const;                // finished 3-in-a-rows of s (the real score)
    int get_potential(char s) const;            // "almost" sequences of s (used by the AI only)

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// Smart AI: Minimax with Alpha-Beta pruning, limited depth.
class TTT5MinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 3;         // how many moves ahead the AI looks (4 is stronger but slower)

    std::mt19937 rng{ std::random_device{}() }; // to pick randomly between equally good moves

    char opponent_symbol() const;
    int evaluate(const TTT5Board& board) const;
    int minimax(TTT5Board& board, int depth, int alpha, int beta, bool maximizing) const;

public:
    TTT5MinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class TTT5ConsoleUI : public bgf::ConsoleUI<char> {
public:
    TTT5ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
