#include <print>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <tuple>

using RobotMap = std::vector<std::string>;

constexpr char WALL = '#';
constexpr char FREE = '.';
constexpr char ROBOT = '@';
constexpr char STATION = 'S';
constexpr char VISITED = 'v';

using Coord = std::pair<long, long>;

int64_t find_moves(RobotMap robot_map)
{
    // for (const auto& row: robot_map) {
    //     std::println("{}", row);
    // }

    auto height = std::ssize(robot_map);
    auto width = std::ssize(robot_map.at(0));

    int64_t steps = 0;

    for (decltype(height) row = 0; row < height; ++row)
    {
        for (decltype(width) col = 0; col < width; ++col)
        {
            if (robot_map[row][col] != ROBOT)
                continue;

            robot_map[row][col] = VISITED;
            std::queue<std::pair<Coord, int64_t>> next;
            next.push({{row, col}, 0});
            bool done = false;
            while (!done && !next.empty())
            {
                auto [pos, iteration] = next.front();
                next.pop();
                auto [r, c] = pos;

                for (auto [dr, dc] : std::array<Coord, 4>{Coord{0, 1}, {1, 0}, {0, -1}, {-1, 0}})
                {
                    auto rn = r + dr;
                    auto cn = c + dc;
                    if (rn >= 0 && rn < height && cn >= 0 && cn < width && (robot_map[rn][cn] == FREE || robot_map[rn][cn] == STATION))
                    {
                        auto &cur = robot_map[rn][cn];
                        if (cur == STATION)
                        {
                            steps += iteration + 1;
                            done = true;
                            break;
                        }
                        cur = VISITED;
                        next.push({{rn, cn}, iteration + 1});
                    }
                }
            }
        }
    }

    return steps;
}

int main()
{
    std::string line;
    RobotMap map;

    auto is_wall = [&](const std::string &l)
    { return std::ranges::all_of(l, [&](char c)
                                 { return c == WALL; }); };

    bool was_prev_wall = false;
    int64_t moves_mult = 1;
    while (std::cin >> line)
    {
        bool is_line_wall = is_wall(line);
        if (was_prev_wall && is_line_wall)
        {
            // end of previous map and start of the new one
            moves_mult *= find_moves(std::move(map));
            map = {};
        }
        was_prev_wall = is_line_wall;
        map.push_back(line);
    }

    moves_mult *= find_moves(std::move(map));

    std::println("answer 1: {}", moves_mult);

    return 0;
}