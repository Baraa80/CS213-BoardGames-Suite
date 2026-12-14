#include "TTT5_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>



TTT5Board::TTT5Board() : bgf::Board<char>(5, 5, BLANK) {}

bool TTT5Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves >= TOTAL_MOVES || !in_bounds(x, y) || board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool TTT5Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int TTT5Board::count_windows(char s, int need) const {
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    int total = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                int mine = 0, blanks = 0;
                bool inside = true;
                for (int k = 0; k < 3; ++k) {          
                    int r = i + dr[d] * k;
                    int c = j + dc[d] * k;
                    if (!in_bounds(r, c)) { inside = false; break; }
                    if (board[r][c] == s) ++mine;
                    else if (board[r][c] == BLANK) ++blanks;
                }
                if (inside && mine == need && blanks == 3 - need) ++total;
            }
        }
    }
    return total;
}

int TTT5Board::get_score(char s) const {
    return count_windows(s, 3);
}

int TTT5Board::get_potential(char s) const {
    return 3 * count_windows(s, 2) + count_windows(s, 1);
}

bool TTT5Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < TOTAL_MOVES) return false;
    char me = player.get_symbol();
    return get_score(me) > get_score(other_symbol(me));
}

bool TTT5Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < TOTAL_MOVES) return false;
    char me = player.get_symbol();
    return get_score(me) < get_score(other_symbol(me));
}

bool TTT5Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < TOTAL_MOVES) return false;
    char me = player.get_symbol();
    return get_score(me) == get_score(other_symbol(me));
}

std::unique_ptr<bgf::Board<char>> TTT5Board::clone() const {
    return std::make_unique<TTT5Board>(*this);
}

std::vector<bgf::Move<char>> TTT5Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK) moves.emplace_back(i, j, symbol);
    return moves;
}


TTT5MinimaxPlayer::TTT5MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char TTT5MinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int TTT5MinimaxPlayer::evaluate(const TTT5Board& board) const {
    char me = symbol;
    char opp = opponent_symbol();
    return 10 * (board.get_score(me) - board.get_score(opp))
         + (board.get_potential(me) - board.get_potential(opp));
}


int TTT5MinimaxPlayer::minimax(TTT5Board& board, int depth, int alpha, int beta, bool maximizing) const {
    if (depth == 0 || board.get_n_moves() >= TTT5Board::TOTAL_MOVES)
        return evaluate(board);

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

std::optional<bgf::Move<char>> TTT5MinimaxPlayer::choose_move() {
    const TTT5Board* real = dynamic_cast<const TTT5Board*>(get_board_ptr());
    if (!real) return std::nullopt;
    TTT5Board sim(*real);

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


TTT5ConsoleUI::TTT5ConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> TTT5ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<TTT5MinimaxPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return { create_player("Player X", 'X'), create_player("Player O", 'O') };
}

std::optional<bgf::Move<char>> TTT5ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
