#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>

struct pos_t{
    int x, y;
};

bool operator==(const pos_t& a, const pos_t& b){ return std::tuple(a.x, a.y) == std::tuple(b.x, b.y); }
bool operator<(const pos_t& a, const pos_t& b){ return std::tuple(a.x, a.y) < std::tuple(b.x, b.y); }
pos_t operator-(const pos_t& a, const pos_t& b){ return { a.x - b.x, a.y - b.y }; }

struct pos_hash {
    size_t operator()(const pos_t& p) const noexcept {
        return (uint64_t(uint32_t(p.x)) << 32) | uint32_t(p.y);
    }
};

using points_t = std::unordered_set<pos_t,pos_hash>;
bool contains(const points_t& points, const pos_t& p) {
    return points.find(p) != points.end();
}

points_t load_input(const std::string& file){
    points_t ret;
    std::ifstream fs(file);
    std::string line;
    int y = 0;
    while (std::getline(fs, line)) {
        for(int x=0; x<line.size(); ++x){
            if(line[x] == '#'){
                ret.insert({x, y});
            }
        }
        y++;
    }
    return ret;
}

size_t part1(const points_t& points)
{
    size_t squares = 0;

    for(auto a0 = points.begin(); a0 != points.end(); ++a0) {
        for(auto b0 = std::next(a0); b0 != points.end(); ++b0) {
            pos_t a = std::min(*a0, *b0); // ensure ordering
            pos_t b = std::max(*a0, *b0);

            pos_t ba = b - a;

            if(ba.x != ba.y || ba.x == 0) // axis aligned only
                continue;

            pos_t c = { a.x, b.y };
            pos_t d = { b.x, a.y };

            if(contains(points, c) && contains(points, d)){
                squares++;
            }
        }
    }

    return squares;
}

size_t part2(const points_t& points)
{
    size_t squares = 0;

    for(auto a0 = points.begin(); a0 != points.end(); ++a0) {
        for(auto b0 = std::next(a0); b0 != points.end(); ++b0) {
            pos_t a = std::min(*a0, *b0); // ensure ordering
            pos_t b = std::max(*a0, *b0);

            if(a.y < b.y || a.x >= b.x) // only use right and down dirs for rotation
                continue;

            pos_t ba = b - a;

            pos_t c = { a.x - ba.y, a.y + ba.x };
            pos_t d = { b.x - ba.y, b.y + ba.x };

            if(contains(points, c) && contains(points, d)){
                squares++;
            }
        }
    }

    return squares;
}

void main()
{
    auto actual_values = load_input("../src/day03/input.txt");

    std::cout << "part1: " << part1(actual_values) << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}