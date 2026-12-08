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

using Links = std::map<int, std::set<int>>;

constexpr std::array IDS_CONSIDERED{1, 2, 3, 2026};

void update_links(Links& links, std::string_view line) {
    auto pos = line.find("-");
    int id = std::stoi(std::string{line.substr(0, pos)});

    std::stringstream ss(line.substr(pos+1));
    std::string part;
    while(getline(ss, part, ',')) {
        int part_id = std::stoi(part);
        links[id].insert(part_id);
        links[part_id].insert(id);
    }
}

int find_corner(const Links &links) {
    // i assume corner always exist
    auto it = std::ranges::find_if(links, [](const auto&val){return val.second.size() == 2;});
    return it->first;
}

using Coord = std::tuple<int, int>;


auto fill_map(const Links &links, int side_width) {
    std::map<Coord, int> full_map;
 
    int corner = find_corner(links);

    // {row, column}
    full_map[{0, 0}] = corner;
    int neighbor_smaller = std::ranges::min(links.at(corner));
    int neighbor_larger = std::ranges::max(links.at(corner));
    full_map[{0, 1}] = neighbor_larger;
    full_map[{1, 0}] = neighbor_smaller;
    // from now on, everything is given exactly    


    for (auto [dr, dc] : {Coord{0, 1}, Coord{1, 0}}) {
        auto at = [&](int i) { return Coord{dr * i, dc * i};};
    for (int i = 2; i < side_width; ++i) {
        auto coord = at(i);
        if (full_map.contains(coord)) {
            // already filled
            continue;
        }

        auto prev_coord = at(i-1);
        int prev = full_map[prev_coord];
        // no id is 0 in the input
        if (prev == 0) {
            throw std::logic_error("invalid path");
        }
        auto prev_prev_coord = at(i-2);
        const auto& next = links.at(prev);
        int next_node = *std::ranges::find_if(next, [&](auto neighbour){return links.at(neighbour).size() <= 3 && neighbour != prev && neighbour != full_map.at(prev_prev_coord);});
        full_map[coord] = next_node;
    }
    }

    for (int row = 0; row < side_width; ++row) {
        for (int col = 0; col < side_width; ++col) {
            Coord current{row, col};
            if (full_map.contains(current)) {
                continue;
            }

            int top = full_map.at({row-1, col});
            int left = full_map.at({row, col-1});
            int diag_top_left = full_map.at({row - 1, col - 1}); 
            
            std::vector<int> possible_diagonals;
            std::ranges::set_intersection(links.at(top), links.at(left), std::back_inserter(possible_diagonals));
            int diag_bot_right = *std::ranges::find_if(possible_diagonals, [&diag_top_left](int val){ return val != diag_top_left; });
            full_map[current] = diag_bot_right;
        }
    }

    return full_map;
}

int main() {
    std::string line;
    Links links{};

    while(std::cin >> line) {
        update_links(links, line);
    }

    std::map<int, int> count_neigbours;
    for (const auto &[k,v]: links) {
        count_neigbours[v.size()]++;
    }

    auto edges = std::ranges::count(links | std::views::values, 3, &std::set<int>::size);

    // edges have exactly 3 neighbours, apart from the corners. 
    // so edges/4 is one edge minus the corners
    int map_edge_size = edges / 4 + 2;
    int midpoint = map_edge_size / 2;

    auto filled = fill_map(links, map_edge_size);
    std::println("answer 1: {}", filled[{midpoint, midpoint}]);

    std::map<int, std::tuple<int, int>> exact_positions;
    

    for (const auto &[pos, id] : filled) {
        if (std::ranges::contains(IDS_CONSIDERED, id)) {
            exact_positions[id] = pos;
        }
    }
            
    
    // here i manually draw the points, figured the transformation and applied
    // the same transformation to vector 1->2026
    std::println("positions for answer 2: {}", exact_positions);
    return 0;
}