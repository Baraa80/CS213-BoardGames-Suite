#include "Word_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

// ==================== WordBoard ====================

WordBoard::WordBoard(const std::string& dictionary_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dictionary_file);
}

// Reads every word from the file and stores it in UPPERCASE
void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Warning: could not open " << filename
                  << ". Put it next to the program. No word will be valid!\n";
        return;
    }
    std::string word;
    while (file >> word) {
        for (char& c : word) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        dictionary.insert(word);
    }
}

// A word counts if it reads correctly forward OR backward (e.g. TAC -> CAT)
bool WordBoard::is_word(const std::string& s) const {
    std::string reversed(s.rbegin(), s.rend());
    return dictionary.count(s) > 0 || dictionary.count(reversed) > 0;
}

bool WordBoard::has_word() const {
    // collect the 8 lines of the 3x3 board as 3-letter strings
    std::vector<std::string> lines;
    for (int i = 0; i < 3; ++i) {
        lines.push_back({ board[i][0], board[i][1], board[i][2] });   // row i
        lines.push_back({ board[0][i], board[1][i], board[2][i] });   // column i
    }
    lines.push_back({ board[0][0], board[1][1], board[2][2] });       // diagonal
    lines.push_back({ board[0][2], board[1][1], board[2][0] });       // anti-diagonal

    for (const std::string& line : lines) {
        if (line.find(BLANK) != std::string::npos) continue;          // line not full yet
        if (is_word(line)) return true;
    }
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (!std::isalpha(static_cast<unsigned char>(letter))) return false;   // letters only

    board[x][y] = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    ++n_moves;
    return true;
}

// Takes a move back (used by the AI while it searches)
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// The game ends at the FIRST word, so if a word exists now,
// the player who just moved is the one who made it.
bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// Any empty cell with any letter A-Z is valid.
// (The 'symbol' parameter is ignored, because in this game the "symbol" is a letter
//  chosen every turn, not a fixed X or O. RandomPlayer picks a random cell + letter.)
std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                for (char letter = 'A'; letter <= 'Z'; ++letter)
                    moves.emplace_back(i, j, letter);
    return moves;
}

// ==================== WordMinimaxPlayer ====================

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

// Minimax with alpha-beta pruning.
//   maximizing = true  -> it is MY turn,  false -> it is the OPPONENT's turn
//   depth = how many moves we are still allowed to look ahead
// This function is called right AFTER a move was played, so if there is a word
// on the board, the player who just moved is the one who made it.
// Values:  +100 = I win,  -100 = I lose,  0 = nothing decided yet.
int WordMinimaxPlayer::minimax(WordBoard& board, int depth, int alpha, int beta, bool maximizing) const {
    if (board.has_word()) {
        // if it is my turn now, the opponent just moved, so HE made the word
        // "+ depth" makes quick wins better and slow losses better
        return maximizing ? -(100 + depth) : (100 + depth);
    }
    if (depth == 0 || board.get_n_moves() == 9) return 0;   // looked far enough, or draw

    std::vector<bgf::Move<char>> moves = board.get_valid_moves(symbol);

    if (maximizing) {
        int best = -1000;
        for (const auto& move : moves) {
            board.update_board(move);                                   // try the move
            best = std::max(best, minimax(board, depth - 1, alpha, beta, false));
            board.undo_move(move);                                      // take it back
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;                                   // prune
        }
        return best;
    }
    else {
        int best = 1000;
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

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    // get the real board (as a WordBoard) and work on a private COPY of it
    const WordBoard* real = dynamic_cast<const WordBoard*>(get_board_ptr());
    if (!real) return std::nullopt;
    WordBoard sim(*real);

    std::vector<bgf::Move<char>> candidates = sim.get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = -1000;
    std::vector<bgf::Move<char>> best_moves;       // all moves that share the best score

    for (const auto& move : candidates) {
        sim.update_board(move);
        int score = minimax(sim, MAX_DEPTH - 1, -1000, 1000, false);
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

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    // 'X' and 'O' here are only labels for the two players
    return { create_player("Player 1", 'X'), create_player("Player 2", 'O') };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
              << ", enter row, column (0 to 2) and a letter (example: 1 1 A): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column (0-2) and a letter: ";
    }
    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}
