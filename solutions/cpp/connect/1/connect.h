#pragma once
#include <string>
#include <vector>

namespace connect {

// TODO: add your solution here
std::string remove_spaces(const std::string& str);
std::vector<std::string> remove_spaces(const std::vector<std::string>& board);
std::vector<std::string> transpose_board(const std::vector<std::string>& board);
bool check_connection_up_down(const std::vector<std::string>& board, char player);
std::string winner(const std::vector<std::string>& board);
}  // namespace connect
