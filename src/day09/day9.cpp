#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

struct grid_t {
    std::string tiles;
    int width = 0;
    int height = 0;
    char outside = '#';
    
    char& operator()(int x, int y){ 
        if(x >= 0 && x < width && y >= 0 && y < height){
            return tiles[y*width+x]; 
        }else{
            return outside;
        }
    }
};

grid_t load_input(const std::string& file) {
    grid_t ret;
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)){
        ret.width = std::max(ret.width, (int)line.size());
        for(auto c : line){
            ret.tiles.push_back(c);
        }
        ret.height++;
    }
    return ret;
}

struct trace_t {
    char tile;
    bool up, down, left, right;
};

trace_t traces[] = {
    { '7', 0, 1, 1, 0 },
    { 'F', 0, 1, 0, 1 },
    { 'J', 1, 0, 1, 0 },
    { 'L', 1, 0, 0, 1 },
    { '|', 1, 1, 0, 0 },
    { '-', 0, 0, 1, 1 }
};

bool coonection_allowed(char neighbour, bool expected, bool actual) {
    if(neighbour == '.'){
        return true;
    }
    return expected == actual;
}

std::vector<char> valid_moves(grid_t& grid, int x, int y)
{
    std::vector<char> moves;

    char tile = grid(x, y);
    if(tile == '.'){
        char up    = grid(x, y-1);
        char down  = grid(x, y+1);
        char left  = grid(x-1, y);
        char right = grid(x+1, y);

        bool can_move_up    = up    == 'F' || up    == '7' || up    == '|';
        bool can_move_down  = down  == 'L' || down  == 'J' || down  == '|';
        bool can_move_left  = left  == 'F' || left  == 'L' || left  == '-';
        bool can_move_right = right == '7' || right == 'J' || right == '-';

        for(auto& trace : traces)
        {
            if(
                !coonection_allowed(up,    can_move_up,    trace.up)   ||
                !coonection_allowed(down,  can_move_down,  trace.down) ||
                !coonection_allowed(left,  can_move_left,  trace.left) ||
                !coonection_allowed(right, can_move_right, trace.right)
            ) continue;

            moves.push_back(trace.tile);
        }
    }

    return moves;
}

size_t print_time(grid_t& grid){
    size_t score = 0;
    for(int y=0; y<grid.height; ++y) {
        for(int x=0; x<grid.width; ++x) {
            char tile = grid(x, y);
            if(tile != '.'){
                size_t factor = x *1000 + (y+1);
                size_t ms = (tile == '|') ? 2 : (tile == '-') ? 3 : (tile == 'F') ? 5 : (tile == '7') ? 7 : (tile == 'L') ? 11 : (tile == 'J') ? 13 : 0;
                score += ms * factor;
            }
        }
    }
    return score;
}

bool propagate(grid_t& grid)
{
    bool changed;

    do {
        changed = false;

        for(int y=0; y<grid.height; ++y) {
            for(int x=0; x<grid.width; ++x) {

                if(grid(x, y) == '.')    
                {
                    auto moves = valid_moves(grid, x, y);

                    if(moves.empty()){
                        return false;
                    }

                    if(moves.size() == 1){
                        grid(x, y) = moves.front();
                        changed = true;
                    }
                }

            }
        }
    } while (changed);

    return true;
}

enum dir_t { e_left = 0, e_down, e_right, e_up };
enum result_t { e_unfinished, e_finished, e_invalid};

bool is_valid(char c){
    return c != '#' && c != '.';
}

bool connects(char c, dir_t dir) {
    switch (c) {
        case '-': return dir == e_left  || dir == e_right;
        case '|': return dir == e_up    || dir == e_down;
        case 'F': return dir == e_down  || dir == e_right;
        case '7': return dir == e_down  || dir == e_left;
        case 'L': return dir == e_up    || dir == e_right;
        case 'J': return dir == e_up    || dir == e_left;
        default:  return false;
    }
}

result_t is_complete_circuit(grid_t& grid, size_t target_len)
{
    const int dx[] = { -1, 0, 1, 0 };
    const int dy[] = { 0, 1, 0, -1 };
    const dir_t opposite[] = { e_right, e_up, e_left, e_down };

    std::vector<char> visited(grid.tiles.size(), 0);
    std::vector<int> pending;

    for(int y=0; y<grid.height; ++y) {
        for(int x=0; x<grid.width; ++x) {

            int start = y * grid.width + x;
            if(visited[start] || !is_valid(grid(x, y))){
                continue;
            }

            pending.push_back(start);
            visited[start] = 1;

            size_t count = 0;
            bool closed = true;

            while(!pending.empty()) {
                int pos = pending.back();
                pending.pop_back();

                int cx = pos % grid.width;
                int cy = pos / grid.width;
                char tile = grid(cx, cy);
                count++;

                for(int d=0; d<4; ++d) {
                    int nx = cx + dx[d];
                    int ny = cy + dy[d];

                    char next = grid(nx, ny);
                    bool out = connects(tile, dir_t(d));

                    if(next == '.') {
                        if(out){
                            closed = false;
                        }
                        continue;
                    }

                    if(out != connects(next, opposite[d])){
                        return e_invalid;
                    }

                    if(!out){
                        continue;
                    }

                    int i = ny * grid.width + nx;
                    if(!visited[i]) {
                        visited[i] = 1;
                        pending.push_back(i);
                    }
                }
            }

            if(closed){
                return count == target_len ? e_finished : e_invalid;
            }
        }
    }

    return e_unfinished;
}

bool solve(grid_t& grid, size_t target_len)
{
    if(!propagate(grid)){
        return false;
    }

    switch(is_complete_circuit(grid, target_len)) {
        case e_finished:    return true;
        case e_invalid:     return false;
    }

    for(int y=0; y<grid.height; ++y) {
        for(int x=0; x<grid.width; ++x) {

            if(grid(x, y) == '.')
            {
                for(auto move : valid_moves(grid, x, y)) {
                    grid_t next = grid;

                    next(x, y) = move;

                    if(solve(next, target_len)) {
                        grid = std::move(next);
                        return true;
                    }
                }

                return false;
            }

        }
    }

    return false;
}

size_t part1(grid_t grid) 
{
    propagate(grid);
    return print_time(grid);
}

size_t part2(grid_t grid) 
{
    size_t target_len = grid.tiles.size() - std::count(grid.tiles.begin(), grid.tiles.end(), '#');
    solve(grid, target_len);
    return print_time(grid);
}

void main()
{
    auto test_values = load_input("../src/day09/test_input.txt");
    auto test_values1 = load_input("../src/day09/test_input1.txt");
    auto actual_values = load_input("../src/day09/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(test_values1) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2(test_values) << std::endl;
    std::cout << "part2: " << part2(test_values1) << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}