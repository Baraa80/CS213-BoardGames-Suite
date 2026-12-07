#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK), score_S(0), score_U(0) {
}

int SUSBoard::count_new_sus(const int x, const int y) const {
    int count = 0;
    char placed = board[x][y];

    // الحالة 1: اللاعب وضع 'U' -> نفحص هل أصبحت منتصف S-U-S (أفقياً، رأسياً، أو قطرياً)
    if (placed == 'U') {
        if (y == 1 && board[x][0] == 'S' && board[x][2] == 'S') count++; // صف
        if (x == 1 && board[0][y] == 'S' && board[2][y] == 'S') count++; // عمود
        if (x == 1 && y == 1) { // المركز: نفحص القطرين
            if (board[0][0] == 'S' && board[2][2] == 'S') count++;
            if (board[0][2] == 'S' && board[2][0] == 'S') count++;
        }
    }
    // الحالة 2: اللاعب وضع 'S' -> نفحص هل أصبحت طرفاً لـ S-U-S في أي اتجاه
    else if (placed == 'S') {
        // أفقياً (يمين أو يسار)
        if (y == 0 && board[x][1] == 'U' && board[x][2] == 'S') count++;
        if (y == 2 && board[x][1] == 'U' && board[x][0] == 'S') count++;
        // رأسياً (أعلى أو أسفل)
        if (x == 0 && board[1][y] == 'U' && board[2][y] == 'S') count++;
        if (x == 2 && board[1][y] == 'U' && board[0][y] == 'S') count++;
        // قطرياً (الزوايا الأربع)
        if (x == 0 && y == 0 && board[1][1] == 'U' && board[2][2] == 'S') count++;
        if (x == 2 && y == 2 && board[1][1] == 'U' && board[0][0] == 'S') count++;
        if (x == 0 && y == 2 && board[1][1] == 'U' && board[2][0] == 'S') count++;
        if (x == 2 && y == 0 && board[1][1] == 'U' && board[0][2] == 'S') count++;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    // حساب النقاط المكتسبة من هذه الحركة وإضافتها لصاحب الرمز
    const int pts = count_new_sus(x, y);
    if (sym == 'S') score_S += pts;
    else score_U += pts;

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    // خصم النقاط التي كانت قد أُضيفت بسبب هذه الحركة قبل مسحها
    const int pts = count_new_sus(x, y);
    if (sym == 'S') score_S -= pts;
    else score_U -= pts;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;

    char s = player.get_symbol();
    if (s == 'S') return score_S > score_U;
    return score_U > score_S;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;

    char s = player.get_symbol();
    if (s == 'S') return score_S < score_U;
    return score_U < score_S;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && score_S == score_U;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== SUSSmartPlayer ====================

SUSSmartPlayer::SUSSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSSmartPlayer::minimax(SUSBoard& sim_board, const int depth, const bool is_maximizing) const {
    if (sim_board.get_n_moves() == 9) {
        const int my_score = sim_board.get_score(this->symbol);
        const int opp_score = sim_board.get_score(opponent_symbol());
        return (my_score - opp_score) * 10 - depth;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    const bgf::Board<char>* base_board = this->get_board_ptr();
    if (!base_board) return std::nullopt;

    const auto cloned = base_board->clone();
    auto* sim_board = dynamic_cast<SUSBoard*>(cloned.get());
    if (!sim_board) return std::nullopt;

    const auto candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        const int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSSmartPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (const auto* sus_board = dynamic_cast<const SUSBoard*>(player.get_board_ptr())) {
        std::cout << "Current Score -> S: " << sus_board->get_score('S')
                  << " | U: " << sus_board->get_score('U') << "\n";
    }

    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}