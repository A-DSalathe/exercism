#include "connect.h"
#include <array>
#include <queue>
#include <utility>

namespace connect {

std::string remove_spaces(const std::string& str) {
    std::string result;
    for (char c : str) {
        if (c != ' ') {
            result += c;
        }
    }
    return result;
}

std::vector<std::string> remove_spaces(const std::vector<std::string>& board) {
    std::vector<std::string> result;
    result.reserve(board.size());
    for (const auto& row : board) {
        result.push_back(remove_spaces(row));
    }
    return result;
}

std::vector<std::string> transpose_board(const std::vector<std::string>& board) {
    if (board.empty() || board[0].empty()) {
        return {};
    }
    std::size_t rows = board.size();
    std::size_t cols = board[0].size();
    std::vector<std::string> result(cols, std::string(rows, ' '));
    for (std::size_t r = 0; r < rows; ++r) {
        for (std::size_t c = 0; c < cols; ++c) {
            result[c][r] = board[r][c];
        }
    }
    return result;
}

bool check_connection_up_down(const std::vector<std::string>& board, char player) {
    if (board.empty() || board[0].empty()) {
        return false;
    }
    int rows = static_cast<int>(board.size());
    int cols = static_cast<int>(board[0].size());

    // The 6 adjacent neighbors in a skewed hexagonal grid
    constexpr std::array<std::pair<int, int>, 6> directions = {{
        {-1, 0}, {-1, 1},
        { 0, -1}, { 0, 1},
        { 1, -1}, { 1, 0}
    }};

    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::queue<std::pair<int, int>> q;

    // Seed BFS with all matching stones on the top row
    for (int c = 0; c < cols; ++c) {
        if (board[0][c] == player) {
            visited[0][c] = true;
            q.push({0, c});
        }
    }

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == rows - 1) {
            return true;  // Reached the bottom row
        }

        for (auto [dr, dc] : directions) {
            int nr = r + dr;
            int nc = c + dc;
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                !visited[nr][nc] && board[nr][nc] == player) {
                visited[nr][nc] = true;
                q.push({nr, nc});
            }
        }
    }

    return false;
}

std::string winner(const std::vector<std::string>& board) {
    if (board.empty()) {
        return "";
    }
    std::vector<std::string> clean_board = remove_spaces(board);
    if (check_connection_up_down(clean_board, 'O')) {
        return "O";
    }
    if (check_connection_up_down(transpose_board(clean_board), 'X')) {
        return "X";
    }
    return "";
}

}  // namespace connect