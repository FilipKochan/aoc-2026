#include <print>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdint>

int64_t length_after_n_steps(int64_t starting_length, int64_t n_steps)
{
    // just an arithmetic series
    return starting_length + (n_steps + 1) * n_steps / 2;
}

int64_t how_many_steps_to_position(int64_t starting_length, int64_t position)
{
    auto length = position + 1;
    // result of a quadratic inequality starting_length + (n_steps + 1) * n_steps / 2 >= length
    // express n_steps from that, round up.
    return static_cast<int64_t>(std::ceil((std::sqrt((length - starting_length) * 8ll + 1ll) - 1ll) / 2ll));
}

int64_t find_previous_position(int64_t starting_length, int64_t actual_position)
{
    if (actual_position < starting_length)
    {
        return actual_position;
    }
    auto offset = how_many_steps_to_position(starting_length, actual_position);
    auto length_when_reached = length_after_n_steps(starting_length, offset);
    auto offset_from_back = length_when_reached - actual_position - 2;
    // the string is reversed - eg 3 chars from the back means 3 chars from the start of previous block
    return offset + offset_from_back;
}

std::string find_password(std::string_view seed, int64_t start, int64_t length)
{
    // input gives 1-based start, i want 0-based
    start--;

    auto seed_size = std::ssize(seed);
    std::string result;
    for (int64_t i = 0; i < length; ++i)
    {
        auto pos = start + i;
        while (pos >= seed_size)
        {
            pos = find_previous_position(seed_size, pos);
        }
        result.push_back(seed[pos]);
    }
    return result;
}

int main()
{
    // here i manually filled in the values, it seemed like
    // the easiest option
    std::string password{"qkftmdcw"};
    int64_t start = 1485;
    int64_t length = 16;

    std::println("answer 1: {}", find_password(password, start, length));
    std::println("answer 2: {}", find_password(password, start + 100000000000000ll, length));

    return 0;
}