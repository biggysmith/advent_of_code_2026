#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <queue>

struct pos_t { int x, y; };
bool operator!=(const pos_t& a, const pos_t& b){ return std::tuple(a.x, a.y) != std::tuple(b.x, b.y); }
pos_t operator+(const pos_t& a, const pos_t& b){ return { a.x + b.x, a.y + b.y }; }
pos_t operator-(const pos_t& a, const pos_t& b){ return { a.x - b.x, a.y - b.y }; }
std::ostream& operator<<(std::ostream& os, pos_t p){ os << p.x << "," << p.y; return os; }

using adjacency_map_t = std::map<int, std::set<int>>;
using dist_map_t = std::map<int, int>;
using coord_map_t = std::map<int, pos_t>;

adjacency_map_t load_input(const std::string& file){
    adjacency_map_t adj;
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)) {
        size_t dash = line.find_first_of('-');
        int src = std::stoi(line.substr(0, dash));
        std::string token;
        std::string rest = line.substr(dash+1);
        std::stringstream ss(rest);
        while(std::getline(ss, token, ',')) {
            int dst = std::stoi(token);
            adj[src].insert(dst);
            adj[dst].insert(src);
        }
    }
    return adj;
}

dist_map_t bfs(const adjacency_map_t& adj, int node)
{
    std::queue<int> q;
    q.push(node);

    dist_map_t dist;
    dist[node] = 0;

    while(!q.empty()) 
    {
        int u = q.front();
        q.pop();

        for(int v : adj.at(u)) {
            if(!dist.count(v)) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

struct grid_t{
    std::map<int, pos_t> points;
    int width, height;
};

grid_t fill_grid(const adjacency_map_t& adj_map) 
{
    int corner_a;
    for(auto& [node, connections] : adj_map) {
        if(connections.size() == 2) {
            corner_a = node;
            break;
        }
    }
    dist_map_t dist_map_a = bfs(adj_map, corner_a);

    int corner_b;
    int dist = INT_MAX;
    for(auto& [node, connections] : adj_map) {
        if(node != corner_a && connections.size() == 2) {
            if(dist_map_a[node] < dist) {
                corner_b = node;
                dist = dist_map_a[node];
            }
        }
    }
    dist_map_t dist_map_b = bfs(adj_map, corner_b);

    grid_t grid;
    grid.width = dist + 1;
    grid.height = (int)adj_map.size() / grid.width;
    for(auto& [node, _] : adj_map) {
        int x = (dist_map_a[node] - dist_map_b[node] + dist) / 2;
        int y = dist_map_a[node] - x;
        grid.points[node] = { x, y };
    }

    return grid;
}

pos_t transform(pos_t p, int op) {
    switch (op) {
        case 0: return {  p.x,  p.y };
        case 1: return { -p.x,  p.y };
        case 2: return {  p.x, -p.y };
        case 3: return { -p.x, -p.y };
        case 4: return {  p.y,  p.x };
        case 5: return { -p.y,  p.x };
        case 6: return {  p.y, -p.x };
        case 7: return { -p.y, -p.x };
    }
    return { -1, -1 };
}

size_t part1(const adjacency_map_t& adj_map)
{
    grid_t grid = fill_grid(adj_map);
    for(auto& [id, pos] : grid.points){
        if(pos.x == grid.width/2 && pos.y == grid.height/2){
            return id;
        }
    }
    return -1;
}

pos_t part2(const adjacency_map_t& adj_map, int id, const coord_map_t& coords)
{
    grid_t grid = fill_grid(adj_map);

    int node_a = coords.begin()->first;

    for(int i=0; i<8; ++i) // 4 rotations + 4 reflections
    {
        pos_t pos_a = transform(grid.points.at(node_a), i);
        pos_t trans = coords.at(node_a) - pos_a;

        bool valid = true;
        for(auto& [node, pos] : coords) {
            pos_t new_pos = transform(grid.points.at(node), i);
            if(new_pos + trans != pos){
                valid = false;
                break;
            }
        }

        if(!valid){
            continue;
        }

        return transform(grid.points[id], i) + trans;
    }

    return { -1, -1 };
}


void main()
{
    auto test_values = load_input("../src/day06/test_input.txt");
    auto actual_values = load_input("../src/day06/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2(test_values, 7, { { 1, {11,20} }, { 2, {10,22} }, { 3, {12,20} } }) << std::endl;
    std::cout << "part2: " << part2(actual_values, 2026, { { 1, {47,30} }, { 2, {29,59} }, { 3, {56,35} } } ) << std::endl;
}