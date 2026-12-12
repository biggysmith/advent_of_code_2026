#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>
#include <map>
#include <queue>

struct pos_t { int x, y; };
bool operator<(const pos_t& a, const pos_t& b) { return std::tuple(a.x, a.y) < std::tuple(b.x, b.y); }
pos_t operator+(const pos_t& a, const pos_t& b) { return { a.x + b.x, a.y + b.y }; }

struct grid_t {
    std::string tiles;
    int width = 0, height = 0;

    char operator()(pos_t p) const {
        if(p.x < 0 || p.y < 0 || p.x >= width || p.y >= height){
            return '#';
        }
        return tiles[p.y * width + p.x];
    }

    std::array<pos_t, 4> openings() const {
        return {{ { 0, height/2 }, { width/2, 0 }, { width-1, height/2 }, { width/2, height-1 } }};
    }
};

struct room_t {
    grid_t recursive, mundane;
};

using rooms_t = std::map<char, room_t>;
using dists_t = std::map<std::pair<int, int>, uint64_t>;
using room_dists_t = std::map<char, dists_t>;

std::array<pos_t, 4> directions{{ {-1, 0}, {0, -1}, {1, 0}, {0, 1} }};

rooms_t load_input(const std::string& file) {
    rooms_t rooms;
    std::ifstream fs(file);
    grid_t* grid = nullptr;
    char name{};
    std::string line;
    while(std::getline(fs, line)) {
        if(line.find("Room") != std::string::npos) {
            name = line.at(6);
            rooms[name] = {};
            grid = nullptr;
        }else if(line.empty()) {
            grid = grid ? &rooms.at(name).mundane : &rooms.at(name).recursive;
        }else{
            grid->width = int(line.size());
            grid->tiles += line;
            ++grid->height;
        }
    }
    return rooms;
}

dists_t distances(const grid_t& grid)
{
    dists_t dists;
    auto openings = grid.openings();

    for(int from=0; from<4; ++from) {
        std::map<pos_t, uint64_t> visited{{ openings[from], 0 }};

        std::queue<pos_t> queue;
        queue.push(openings[from]);

        while(!queue.empty()) {
            auto pos = queue.front();
            queue.pop();

            for(auto& dir : directions) {
                auto next = pos + dir;
                if(grid(next) == '#' || visited.count(next)){
                    continue;
                }

                visited[next] = visited.at(pos) + 1;
                queue.push(next);
            }
        }

        for(int to=0; to<4; ++to){
            auto it = visited.find(openings[to]);
            if(it != visited.end()){
                dists[{from, to}] = it->second;
            }
        }
    }

    return dists;
}

dists_t nested_distances(const grid_t& grid, const room_dists_t& lower)
{
    using pos_state_t = std::pair<pos_t, int>;
    using node_t = std::pair<pos_state_t, uint64_t>;

    dists_t dists;
    auto openings = grid.openings();

    for(int from=0; from<4; ++from) {
        pos_state_t start = { openings[from], from };
        std::priority_queue<node_t, std::vector<node_t>, std::greater<node_t>> queue;
        queue.emplace(start, 0);

        std::map<pos_state_t, uint64_t> visited;

        while(!queue.empty()){
            auto [state, dist] = queue.top();
            queue.pop();

            if(visited.count(state)){
                continue;
            }
            visited[state] = dist;

            auto [pos, side] = state;
            auto& room = lower.at(grid(pos));

            for(int exit=0; exit<4; ++exit){
                auto it = room.find({side, exit});
                if(it != room.end()){
                    queue.emplace(pos_state_t{ pos, exit }, dist + it->second);
                }
            }

            auto next = pos + directions[side];
            if(lower.count(grid(next))){
                queue.emplace(pos_state_t{ next, (side+2)%4 }, dist + 1);
            }
        }

        for(int to=0; to<4; ++to) {
            auto it = visited.find({openings[to], to});
            if(it != visited.end()){
                dists[{ from, to }] = it->second;
            }
        }
    }

    return dists;
}

uint64_t part1(const rooms_t& rooms)
{
    room_dists_t dists;

    for(auto& [name, room] : rooms){
        dists[name] = distances(room.mundane);
    }

    for(int depth=0; depth<9; ++depth){
        room_dists_t next_dists;

        for(auto& [name, room] : rooms){
            next_dists[name] = nested_distances(room.recursive, dists);
        }

        dists.swap(next_dists);
    }

    return dists.at('T').at({0, 2});
}

void main()
{
    auto test_values = load_input("../src/day12/test_input.txt");
    auto actual_values = load_input("../src/day12/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << "merry christmas!" << std::endl;
}