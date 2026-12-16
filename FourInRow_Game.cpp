#include "FourInRow_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourBoard::FourBoard() : bgf::Board<char>(6, 7, BLANK) {}

int FourBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) return -1;
    for (int r = rows - 1; r >= 0; --r)
        if (board[r][col] == BLANK) return r;
    return -1;
}

bool FourBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    int row = lowest_empty_row(col);
    if (row == -1) return false;

    board[row][col] = move.get_symbol();
    ++n_moves;
    return true;
}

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
    return false;
}

bool FourBoard::has_four(char s) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                bool all_same = true;
                for (int k = 0; k < 4; ++k) {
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

std::vector<bgf::Move<char>> FourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    int center = columns / 2;
    for (int k = 0; k < columns; ++k) {
        int offset = (k + 1) / 2;
        int col = (k % 2 == 1) ? center - offset : center + offset;
        int row = lowest_empty_row(col);
        if (row != -1) moves.emplace_back(row, col, symbol);
    }
    return moves;
}

FourMinimaxPlayer::FourMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourMinimaxPlayer::window_score(int mine, int opp) const {
    if (mine > 0 && opp > 0) return 0;
    if (mine == 3) return 5;
    if (mine == 2) return 2;
    if (opp == 3) return -6;
    if (opp == 2) return -2;
    return 0;
}

int FourMinimaxPlayer::evaluate(const FourBoard& board) const {
    const auto& m = board.get_board_matrix();
    char me = symbol;
    char opp = opponent_symbol();
    int rows = board.get_rows();
    int cols = board.get_columns();
    int score = 0;

    for (int r = 0; r < rows; ++r) {
        if (m[r][cols / 2] == me) score += 3;
        else if (m[r][cols / 2] == opp) score -= 3;
    }

    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            for (int d = 0; d < 4; ++d) {
                int mine = 0, theirs = 0;
                bool inside = true;
                for (int k = 0; k < 4; ++k) {
                    int r = i + dr[d] * k;
                    int c = j + dc[d] * k;
                    if (!board.in_bounds(r, c)) { inside = false; break; }
                    if (m[r][c] == me) ++mine;
                    else if (m[r][c] == opp) ++theirs;
                }
                if (inside) score += window_score(mine, theirs);
            }
        }
    }
    return score;
}

int FourMinimaxPlayer::minimax(FourBoard& board, int depth, int alpha, int beta, bool maximizing) const {

    if (board.has_four(symbol)) return 100000 + depth;
    if (board.has_four(opponent_symbol())) return -(100000 + depth);
    if (depth == 0 || board.get_n_moves() == board.get_rows() * board.get_columns())
        return depth == 0 ? evaluate(board) : 0;

    char turn = maximizing ? symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = board.get_valid_moves(turn);

    if (maximizing) {
        int best = -1000000;
        for (const auto& move : moves) {
            board.update_board(move);
            best = std::max(best, minimax(board, depth - 1, alpha, beta, false));
            board.undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = 1000000;
        for (const auto& move : moves) {
            board.update_board(move);
            best = std::min(best, minimax(board, depth - 1, alpha, beta, true));
            board.undo_move(move);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FourMinimaxPlayer::choose_move() {

    const FourBoard* real = dynamic_cast<const FourBoard*>(get_board_ptr());
    if (!real) return std::nullopt;
    FourBoard sim(*real);

    std::vector<bgf::Move<char>> candidates = sim.get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -1000000;
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {
        sim.update_board(move);
        int score = minimax(sim, MAX_DEPTH - 1, -1000000, 1000000, false);
        sim.undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    std::uniform_int_distribution<int> pick(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[pick(rng)];
}

FourConsoleUI::FourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourMinimaxPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> FourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a column between 0 and 6: ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}
