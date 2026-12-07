#include <iostream>
#include <map>
#include <algorithm>
#include <ranges>
#include <array>
#include <climits>

void print_map(const auto& map) {
    char sep = '{';
    for (const auto& [k, v]: map) {
        std::cout << sep << k << ':' << v;
        sep = ',';
    }
    std::cout << "}\n";
}

int main() {
    int num;
    std::map<int, int> counts{};

    while (std::cin >> num) {
        counts[num]++;
    }

    std::array<std::pair<int, int>, 4> highest{};
    std::array<std::pair<int, int>, 4> lowest{};
    lowest.fill({INT_MAX, 42});

    for (const auto &[k, count] : counts) {
        if (count > highest[0].first) {
            // highest[0] is always the smallest count
            highest[0] = {count, k};
            std::ranges::sort(highest);
        }

        if (count < lowest[3].first) {
            lowest[3] = {count, k};
            std::ranges::sort(lowest);
        }
    }


    // 3 highest - we drop the first element
    int max_ids_prod = std::ranges::fold_left(
        highest 
            | std::views::drop(1)
            | std::views::elements<1>, 1, std::multiplies{});

    // 3 lowest - we drop the last element
    int min_ids_prod = std::ranges::fold_left(
        lowest 
            | std::views::reverse
            | std::views::drop(1)
            | std::views::elements<1>, 1, std::multiplies{});

    std::println("answer 1: {} ", max_ids_prod);
    std::println("answer 2: {} ", min_ids_prod);

    return 0;
}