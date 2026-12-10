#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <array>
#include <numeric>
#include <queue>

struct pos_t { int x, y; };
bool operator<(const pos_t& a, const pos_t& b){ return std::make_tuple(a.x, a.y) < std::make_tuple(b.x, b.y); }
bool operator==(const pos_t& a, const pos_t& b){ return std::make_tuple(a.x, a.y) == std::make_tuple(b.x, b.y); }
pos_t operator+(const pos_t& a, const pos_t& b){ return { a.x + b.x, a.y + b.y }; }
pos_t& operator+=(pos_t& a, const pos_t& b){ a.x += b.x; a.y += b.y; return a; }

struct grid_t {
    std::string tiles;
    int width = 0;
    int height = 0; 

    char operator()(const pos_t& p) const { return tiles[p.y * width + p.x]; }
};

using grids_t = std::vector<grid_t>;
using dist_map_t = std::map<pos_t, int>;

grids_t load_input(const std::string& file) {
    grids_t ret;
    ret.push_back(grid_t());
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)){
        if(line.empty()){
            ret.push_back(grid_t());
            continue;
        }
        ret.back().width = std::max(ret.back().width, (int)line.size());
        for(auto c : line){
            ret.back().tiles.push_back(c);
        }
        ret.back().height++;
    }
    return ret;
}

std::vector<pos_t> find_tiles(const grid_t& grid, char c){
    std::vector<pos_t> tiles;
    auto it = grid.tiles.begin();
    while((it = std::find(it, grid.tiles.end(), c)) != grid.tiles.end()) {
        int dist = (int)std::distance(grid.tiles.begin(), it);
        tiles.push_back({ dist % grid.width, dist / grid.width });
        ++it;
    }
    return tiles;
}

std::array<pos_t, 4> dirs {{ {0,-1}, {1,0}, {0,1}, {-1,0} }};

dist_map_t shortest_distances(const grid_t& grid, const std::vector<pos_t>& shelters)
{
    dist_map_t dists;
    std::queue<pos_t> q;

    for(auto& pos : shelters) {
        dists[pos] = 0;
        q.push(pos);
    }

    while(!q.empty()) {
        auto curr = q.front();
        q.pop();

        int dist = dists.at(curr);

        for(auto& dir : dirs) 
        {
            auto next = curr + dir;
            if (grid(next) == '#'){
                continue;
            }

            if(dists.count(next)){
                continue;
            }

            dists[next] = dist + 1;
            q.push(next);
        }
    }

    return dists;
}

size_t part1(const grids_t& grids) 
{
    size_t sum = 1;
    for(auto& grid : grids){
        std::vector<pos_t> robots = find_tiles(grid, '@');
        std::vector<pos_t> shelters = find_tiles(grid, 'S');

        auto dists = shortest_distances(grid, shelters);

        int grid_sum = 0;
        for(auto& robot : robots){
            grid_sum += dists[robot];
        }
        sum *= grid_sum;
    }
    return sum;
}

struct node_t {
    std::vector<pos_t> pos;
    int g = 0;
    int h = 0;
    int f() const { return g + h; }
};

bool operator<(const node_t& a, const node_t& b){
    if(a.f() == b.f()){
        return a.h > b.h;
    }
    return a.f() > b.f();
}

auto shortest_broadcast_distance(const grid_t& grid, const std::vector<pos_t>& src, const dist_map_t& dists)
{
    auto max_dist_h = [&](const std::vector<pos_t>& positions) {
        int h = 0;
        for(auto& p : positions) {
            h = std::max(h, dists.at(p));
        }
        return h;
    };

    std::priority_queue<node_t> q;
    q.push({ src, 0, max_dist_h(src)} );

    std::set<std::vector<pos_t>> visited;

    while(!q.empty())
    {
        auto curr = q.top();
        q.pop();

        if(visited.count(curr.pos)){
            continue;
        }
        visited.insert(curr.pos);

        if(curr.h == 0) {
            return curr.g;
        }

        for(auto& dir : dirs) 
        {
            auto new_pos = curr.pos;
            for(auto& pos : new_pos) {
                if (grid(pos + dir) != '#') {
                    pos += dir;
                }
            }

            int g = curr.g + 1;
            int h = max_dist_h(new_pos);
            q.push({ new_pos, g, h });
        }
    }

    return -1;
}

size_t part2(const grids_t& grids) 
{
    size_t sum = 1;
    for(auto& grid : grids){
        std::vector<pos_t> robots = find_tiles(grid, '@');
        std::vector<pos_t> shelters = find_tiles(grid, 'S');

        auto dists = shortest_distances(grid, shelters);
        sum *= shortest_broadcast_distance(grid, robots, dists);
    }
    return sum;
}

void main()
{
    auto test_values = load_input("../src/day10/test_input.txt");
    auto actual_values = load_input("../src/day10/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2(test_values) << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}