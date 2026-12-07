#include <iostream>
#include <print>
#include <algorithm>
#include <ranges>
#include <array>
#include <string>

constexpr std::array<char, 6> stops{'r', 'o', 'y', 'g', 'b', 'v'};

int distance_raw(char from, char to) {
    auto from_ = std::ranges::find(stops, from);
    auto to_ = std::ranges::find(stops, to);
    return to_ - from_;
}

int calculate_program_distance(const auto& program) {
    int distance_total = 0;
    char prev = 'r';
    for (const char &next_step : program) {
        int step = distance_raw(prev, next_step);
        distance_total +=  step > 0 ? step : step + stops.size();
        prev = next_step;
    }
    return distance_total;
}

int main() {
    std::string program;
    std::cin >> program;

    std::println("answer 1: {} ", calculate_program_distance(program));

    // taking the largest steps from the starting R means rrrrrr, then second largest step is to v, then again vvvvv and so on
    // reorder in such a way, then compute with previous solution
    // could be done without sorting, but is good enough (compute # of each color, but have to account for missing colors)
    std::array<char, 6> biggest_steps{stops};
    std::ranges::reverse(biggest_steps | std::views::drop(1));
    std::ranges::sort(program, [&](char a, char b) {
        return std::ranges::find(biggest_steps, a) < std::ranges::find(biggest_steps, b);
    });

    std::println("answer 2: {}", calculate_program_distance(program));
    return 0;
}