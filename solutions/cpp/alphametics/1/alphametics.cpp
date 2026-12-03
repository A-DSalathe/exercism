#include "alphametics.h"
#include <array>
#include <cctype>
#include <cstdint>
#include <vector>

namespace alphametics {

// TODO: add your solution here
struct ParsedPuzzle {
    std::vector<char> letters;
    std::vector<int64_t> weights;
    std::vector<bool> leading;
};

ParsedPuzzle parse(const std::string& puzzle) {
    std::array<int64_t, 26> char_weight{};
    std::array<bool, 26> seen{};
    std::array<bool, 26> is_leading{};

    std::size_t eq_pos = puzzle.find("==");
    std::string lhs = puzzle.substr(0, eq_pos);
    std::string rhs = puzzle.substr(eq_pos + 2);

    auto process_side = [&](const std::string& side, int sign) {
        std::vector<std::string> words;
        std::string current;
        for (char c : side) {
            if (std::isalpha(static_cast<unsigned char>(c))) {
                current += c;
            } else if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        }
        if (!current.empty()) {
            words.push_back(current);
        }

        for (const auto& word : words) {
            if (word.size() > 1) {
                is_leading[word[0] - 'A'] = true;
            }
            int64_t place = 1;
            for (auto it = word.rbegin(); it != word.rend(); ++it) {
                int idx = *it - 'A';
                seen[idx] = true;
                char_weight[idx] += sign * place;
                place *= 10;
            }
        }
    };

    process_side(lhs, 1);
    process_side(rhs, -1);

    ParsedPuzzle data;
    for (int i = 0; i < 26; ++i) {
        if (seen[i]) {
            data.letters.push_back(static_cast<char>('A' + i));
            data.weights.push_back(char_weight[i]);
            data.leading.push_back(is_leading[i]);
        }
    }
    return data;
}

bool backtrack(std::size_t idx, int64_t current_sum, const ParsedPuzzle& data,
               std::array<bool, 10>& used, std::vector<int>& assigned) {
    if (idx == data.letters.size()) {
        return current_sum == 0;
    }

    for (int d = 0; d <= 9; ++d) {
        if (used[d] || (d == 0 && data.leading[idx])) {
            continue;
        }
        used[d] = true;
        assigned[idx] = d;
        if (backtrack(idx + 1, current_sum + data.weights[idx] * d, data, used, assigned)) {
            return true;
        }
        used[d] = false;
    }
    return false;
}


std::optional<std::map<char, int>> solve(const std::string& puzzle) {
    ParsedPuzzle data = parse(puzzle);
    if (data.letters.size() > 10) {
        return std::nullopt;
    }

    std::array<bool, 10> used{};
    std::vector<int> assigned(data.letters.size(), 0);

    if (!backtrack(0, 0, data, used, assigned)) {
        return std::nullopt;
    }

    std::map<char, int> result;
    for (std::size_t i = 0; i < data.letters.size(); ++i) {
        result[data.letters[i]] = assigned[i];
    }
    return result;
}

}  // namespace alphametics
