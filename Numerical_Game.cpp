#include "Numerical_Game.h"
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::is_valid_number(const int num) const {
    if (num < 1 || num > 9) {
        return false;
    }
    if (used_numbers.count(num) > 0) {
        return false;
    }
    const int expected_parity = (n_moves % 2 == 0) ? 1 : 0;
    return (num % 2) == expected_parity;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK || !is_valid_number(num)) {
        return false;
    }

    board[x][y] = num;
    used_numbers.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    (void)player;

    auto check_line = [](const int a, const int b, const int c) -> bool {
        return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
    };

    for (int i = 0; i < 3; ++i) {
        if (check_line(board[i][0], board[i][1], board[i][2])) return true;
        if (check_line(board[0][i], board[1][i], board[2][i])) return true;
    }

    if (check_line(board[0][0], board[1][1], board[2][2])) return true;
    if (check_line(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9) && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(const int player_id) const {
    std::vector<bgf::Move<int>> valid_moves;

    std::vector<int> available_nums;
    const int start = (player_id == 1) ? 1 : 2;
    for (int num = start; num <= 9; num += 2) {
        if (used_numbers.count(num) == 0) {
            available_nums.push_back(num);
        }
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                for (const int num : available_nums) {
                    valid_moves.emplace_back(r, c, num);
                }
            }
        }
    }

    return valid_moves;
}

NumericalConsoleUI::NumericalConsoleUI() = default;

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    std::cout << "\n     0   1   2\n";
    std::cout << "   +---+---+---+\n";
    for (size_t i = 0; i < matrix.size(); ++i) {
        std::cout << " " << i << " |";
        for (const int val : matrix[i]) {
            if (val == NumericalBoard::BLANK) {
                std::cout << "   |";
            } else {
                std::cout << " " << val << " |";
            }
        }
        std::cout << "\n   +---+---+---+\n";
    }
    std::cout << '\n';
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, const int player_id) -> std::shared_ptr<bgf::Player<int>> {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            return std::make_shared<bgf::Player<int>>(name, player_id, bgf::PlayerType::HUMAN);
        }
        if (type == bgf::PlayerType::AI) {
            display_message("Notice: Smart AI is not supported for Numerical Tic-Tac-Toe. Defaulting to Random Player.");
        }
        return std::make_shared<bgf::RandomPlayer<int>>(name, player_id);
    };

    const auto p1 = create_player("Player 1 (Odd: 1, 3, 5, 7, 9)", 1);
    const auto p2 = create_player("Player 2 (Even: 2, 4, 6, 8)", 2);
    return {p1, p2};
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player){
    const int player_id = player.get_symbol();
    std::set<int> available_nums;

    if (const bgf::Board<int>* board_ptr = player.get_board_ptr()) {
        for (const auto& move : board_ptr->get_valid_moves(player_id)) {
            available_nums.insert(move.get_symbol());
        }
    }

    std::cout << player.get_name() << " (" << (player_id == 1 ? "Odd" : "Even") << ") - Available numbers: ";
    for (const int num : available_nums) {
        std::cout << num << " ";
    }
    std::cout << "\nEnter row (0-2), column (0-2), and number: ";

    int x, y, num;
    if (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return bgf::Move<int>(-1, -1, NumericalBoard::BLANK);
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return bgf::Move<int>(x, y, num);
}