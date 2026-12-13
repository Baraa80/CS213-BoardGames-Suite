#include "Diamond_Game.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
    constexpr int DIRECTIONS = 4;
    constexpr int DR[DIRECTIONS] = { 0, 1, 1,  1 };   
    constexpr int DC[DIRECTIONS] = { 1, 0, 1, -1 };  

    constexpr int WIN_SCORE = 10000;                  
    constexpr int INF = 1000000;                     
}


bool DiamondBoard::is_playable(int r, int c) {
    return std::abs(r - RADIUS) + std::abs(c - RADIUS) <= RADIUS;
}

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(SIZE, SIZE, INVALID) {
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (is_playable(r, c)) {
                board[r][c] = BLANK;
                ++playable_cells;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == INVALID) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int DiamondBoard::longest_run(char symbol, int d) const {
    int best = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] != symbol) continue;

            int pr = r - DR[d];
            int pc = c - DC[d];
            if (in_bounds(pr, pc) && board[pr][pc] == symbol) continue;   

            int length = 0;
            int cr = r;
            int cc = c;
            while (in_bounds(cr, cc) && board[cr][cc] == symbol) {
                ++length;
                cr += DR[d];
                cc += DC[d];
            }
            best = std::max(best, length);
        }
    }
    return best;
}

bool DiamondBoard::has_won(char symbol) const {
    int run[DIRECTIONS];
    for (int d = 0; d < DIRECTIONS; ++d) {
        run[d] = longest_run(symbol, d);
    }

    for (int four = 0; four < DIRECTIONS; ++four) {
        if (run[four] < 4) continue;
        for (int three = 0; three < DIRECTIONS; ++three) {
            if (three != four && run[three] >= 3) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_full() const {
    return n_moves == playable_cells;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_won(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return is_full() && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(playable_cells - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


namespace {
    std::vector<bgf::Move<char>> ordered_moves(const DiamondBoard& board, char symbol) {
        std::vector<bgf::Move<char>> moves = board.get_valid_moves(symbol);
        std::sort(moves.begin(), moves.end(),
            [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
                int da = std::abs(a.get_x() - DiamondBoard::RADIUS) + std::abs(a.get_y() - DiamondBoard::RADIUS);
                int db = std::abs(b.get_x() - DiamondBoard::RADIUS) + std::abs(b.get_y() - DiamondBoard::RADIUS);
                return da < db;
            });
        return moves;
    }

    constexpr int RUN_WEIGHT[8] = { 0, 1, 4, 20, 80, 80, 80, 80 };

    int position_score(const DiamondBoard& board, char symbol) {
        int score = 0;
        for (int d = 0; d < DIRECTIONS; ++d) {
            int run = std::min(board.longest_run(symbol, d), 7);
            score += RUN_WEIGHT[run];
        }
        return score;
    }
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::evaluate(const DiamondBoard& board) const {
    return position_score(board, this->symbol) - position_score(board, opponent_symbol());
}

int DiamondMinimaxPlayer::alphabeta(DiamondBoard& board, int depth, int alpha, int beta, bool is_maximizing) const {
    if (board.has_won(this->symbol))      return WIN_SCORE - depth;
    if (board.has_won(opponent_symbol())) return depth - WIN_SCORE;
    if (board.is_full())                  return 0;
    if (depth >= MAX_DEPTH)               return evaluate(board);

    if (is_maximizing) {
        int best_score = -INF;
        for (const auto& move : ordered_moves(board, this->symbol)) {
            board.update_board(move);                                   
            best_score = std::max(best_score, alphabeta(board, depth + 1, alpha, beta, false));
            board.undo_move(move);                                      
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;                                   
        }
        return best_score;
    }
    else {
        int best_score = INF;
        for (const auto& move : ordered_moves(board, opponent_symbol())) {
            board.update_board(move);
            best_score = std::min(best_score, alphabeta(board, depth + 1, alpha, beta, true));
            board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* real_board = this->get_board_ptr();
    if (!real_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = real_board->clone();
    DiamondBoard* diamond = dynamic_cast<DiamondBoard*>(sim_board.get());
    if (!diamond) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = ordered_moves(*diamond, this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -INF;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        diamond->update_board(move);
        int score = alphabeta(*diamond, 1, best_score, INF, false);   
        diamond->undo_move(move);

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n     ";
    for (int j = 0; j < cols; ++j) {
        std::cout << " " << j << "  ";
    }
    std::cout << "\n";

    for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
        std::cout << "  " << i << "  ";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == DiamondBoard::INVALID) {
                std::cout << "    ";                          
            }
            else {
                std::cout << "[" << matrix[i][j] << "] ";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const int last = DiamondBoard::SIZE - 1;
    int x, y;
    std::cout << "\n(Win = a line of 4 + a line of 3 in different directions)\n"
        << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to " << last << "): ";

    while (!(std::cin >> x >> y) || x < 0 || x > last || y < 0 || y > last) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and " << last << ": ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}