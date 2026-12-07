#include <iostream>
#include <print>
#include <algorithm>
#include <ranges>
#include <array>
#include <string>
#include <vector>

constexpr char SQUARE_SIGN = '#';

bool square_sign_at(const auto& lines, int row, int col) {
    return row >= 0 && col >= 0 && row < lines.size() && col < lines[row].size() && lines[row][col] == SQUARE_SIGN;
}


int main() {
    std::vector<std::string> lines{};

    std::string line{};

    while (std::cin >> line) {
        lines.push_back(line);
    }

    int squares = 0;

    for (int row = 0; row < lines.size(); ++row) {
        auto possible_square_starts = std::views::iota(0, (int)lines[row].size())
            | std::views::filter([&](int i){return lines[row][i] == SQUARE_SIGN; })
            | std::ranges::to<std::vector>();

        for (int i = 0; i < possible_square_starts.size(); ++i) {
            int col = possible_square_starts[i];
            for (int j = i + 1; j < possible_square_starts.size(); ++j) {
                int size_len = possible_square_starts[j] - possible_square_starts[i];
                // now verify if actually a square
                if (square_sign_at(lines, row, col) 
                    && square_sign_at(lines, row + size_len, col)
                    && square_sign_at(lines, row, col + size_len) 
                    && square_sign_at(lines, row + size_len, col + size_len)) {
                    squares++;
                }
            }   
        }
    }

    int squares_rotated = 0;


    for (int row = 0; row < lines.size(); ++row) {
        const auto& line = lines[row];
        
        for (int col = 0; col < line.size(); ++col) {
            if (line[col] != SQUARE_SIGN) {
                continue;                
            }
            
            for (int row_end = row; row_end < lines.size(); ++row_end) {
                for (int col_end = col; col_end < lines[0].size(); ++col_end) {
                    if (row == row_end && col == col_end) {
                        // not counting 1x1 squares
                        continue;
                    }

                    int drow = row_end - row;
                    int dcol = col_end - col;

                    if (square_sign_at(lines, row, col)
                        && square_sign_at(lines, row + drow, col + dcol)
                        && square_sign_at(lines, row + drow + dcol, col + dcol - drow)
                        && square_sign_at(lines, row + dcol, col -drow)
                    ) {
                        squares_rotated++;
                    }
                }
            } 
        }
    }


    std::println("answer 1: {}", squares);
    // this way, every not rotated square is counted twice - we need to substract one for every not rotated
    // that is already given by problem 1
    std::println("answer 2: {}", squares_rotated - squares);
    return 0;
}