#include <iostream>
#include <print>
#include <string>
#include <vector>
#include <functional>
#include <set>
#include <ranges>
#include <algorithm>
#include <queue>
#include <map>
#include <sstream>
#include <algorithm>
#include <array>
#include <stack>
#include <numeric>

using Coord = std::tuple<int, int>;
using Between = std::tuple<std::string, std::string>;

Coord parse_commad_numbers(std::string_view raw)
{
    auto pos = raw.find(',');
    return {std::stoi(std::string{raw.substr(0, pos)}), std::stoi(std::string{raw.substr(pos + 1)})};
}

// works for part 1 only:
// Coord find_coords(std::string id, auto& at, auto& between, auto& from) {
//     if (auto it = at.find(id); it != at.end()) {
//         return it->second;
//     }

//     if (auto it = between.find(id); it != between.end()) {
//         auto [x1, y1] = find_coords(std::get<0>(it->second), at, between, from);
//         auto [x2, y2] = find_coords(std::get<1>(it->second), at, between, from);

//         return (at[id] = {std::midpoint(x1, x2), std::midpoint(y1, y2)});
//     }

//     if (auto it = from.find(id); it != from.end()) {
//         auto [x1, y1] = find_coords(std::get<0>(it->second), at, between, from);
//         auto [x2, y2] = std::get<1>(it->second);
//         return (at[id] = {x1 + x2, y1 + y2});
//     }

//     std::unreachable();
// };

int main()
{
    std::string identifier;

    std::map<std::string, Coord> at;
    std::map<std::string, std::vector<Between>> between;
    std::map<std::string, std::vector<std::tuple<std::string, Coord>>> from;
    std::map<std::string, std::vector<Between>> next_to_1;
    std::map<std::string, std::vector<Between>> next_to_2;
    std::map<std::string, std::set<std::string>> aliases;

    while (std::cin >> identifier)
    {
        std::string is;
        std::cin >> is;
        if (is != "is")
            throw std::runtime_error("invalid format for IS");

        std::string where;
        std::cin >> where;
        if (where == "at")
        {
            std::cin >> where;
            at[identifier] = parse_commad_numbers(where);
        }
        else if (where == "between")
        {
            std::string id1;
            std::cin >> id1;
            std::string id2;
            std::cin >> id2; // temporary flush of cin
            if (id2 != "and")
                throw std::runtime_error("invalid format for BETWEEN");
            std::cin >> id2;
            between[identifier].push_back({id1, id2});
            next_to_1[id1].push_back({id2, identifier});
            next_to_2[id2].push_back({id1, identifier});
        }
        else
        {
            auto [x, y] = parse_commad_numbers(where);
            std::string from_what;
            std::cin >> from_what;
            if (from_what != "from")
                throw std::runtime_error("invalid format for FROM");
            std::cin >> from_what;
            from[identifier].push_back({from_what, {x, y}});
            // also the other way around
            from[from_what].push_back({identifier, {-x, -y}});
        }
    }

    decltype(at.size()) prev_size = 0;

    while (at.size() != prev_size)
    {
        prev_size = at.size();

        for (const auto &[k, v] : between)
        {
            if (at.contains(k))
            {
                continue;
            }

            for (const auto &vv : v)
            {
                const auto &[a, b] = vv;
                if (auto itA = at.find(a); itA != at.end())
                {
                    if (auto itB = at.find(b); itB != at.end())
                    {
                        auto [x1, y1] = itA->second;
                        auto [x2, y2] = itB->second;
                        at[k] = {std::midpoint(x1, x2), std::midpoint(y1, y2)};
                    }
                }
            }
        }

        for (const auto &[k, v] : from)
        {
            if (at.contains(k))
            {
                continue;
            }

            for (const auto &vv : v)
            {

                const auto &[from_what, vector] = vv;
                if (auto it = at.find(from_what); it != at.end())
                {
                    auto [dx, dy] = vector;
                    auto [x, y] = it->second;
                    at[k] = {x + dx, y + dy};
                }
            }
        }

        for (const auto &[k, v] : next_to_1)
        {
            if (at.contains(k))
            {
                continue;
            }

            for (const auto &vv : v)
            {
                const auto &[edge, midpoint] = vv;
                if (auto itM = at.find(midpoint); itM != at.end())
                {
                    if (auto itE = at.find(edge); itE != at.end())
                    {
                        auto [xm, ym] = itM->second;
                        auto [xe, ye] = itE->second;
                        auto [dx, dy] = Coord{xm - xe, ym - ye};

                        at[k] = {xm + dx, ym + dy};
                    }
                }
            }
        }

        for (const auto &[k, v] : next_to_2)
        {
            if (at.contains(k))
            {
                continue;
            }

            for (const auto &vv : v)
            {
                const auto &[edge, midpoint] = vv;
                if (auto itM = at.find(midpoint); itM != at.end())
                {
                    if (auto itE = at.find(edge); itE != at.end())
                    {
                        auto [xm, ym] = itM->second;
                        auto [xe, ye] = itE->second;
                        auto [dx, dy] = Coord{xm - xe, ym - ye};

                        at[k] = {xm + dx, ym + dy};
                    }
                }
            }
        }
    }

    std::println("answer 1: {}", at["SHOVEL"]);
    std::println("answer 2: {}", at["X"]);

    return 0;
}