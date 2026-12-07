#include <iostream>
#include <print>
#include <string>
#include <vector>
#include <map>

constexpr char ANY_CHAR = '?';

int min_barcode_cost(std::string_view barcode) {
    for (int modulo = 1; modulo <= std::ssize(barcode); ++modulo) {
        // assume there can exist an n-character barcode instruction
        // try to find if something would break it

        bool found_conflict = false;
        std::map<int, char> constraints{};
        for (int j = 0; j < std::ssize(barcode); ++j) {
            char code = barcode[j];
            if (code == ANY_CHAR) {
                continue;
            }

            int key = j % modulo;

            auto [it, inserted] = constraints.try_emplace(key, code);
            if (!inserted && it->second != code) {
                found_conflict = true;
                break;
            }
        }

        if (!found_conflict) {
            return modulo;
        }
    }

    std::unreachable();
}


int main() {
    std::string barcode_single_line;
    std::string barcode_joined;

    int total_min = 0;
    while (std::cin >> barcode_single_line) {
        total_min += min_barcode_cost(barcode_single_line);
        barcode_joined.append(barcode_single_line);
    }
    std::println("answer 1: {}", total_min);
    std::println("answer 2: {}", min_barcode_cost(barcode_joined));
    
    return 0;
}