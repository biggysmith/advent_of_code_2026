#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cassert>

using waypoints_t = std::string;
using program_t = std::string;

waypoints_t load_input(const std::string& file){
    std::ifstream fs(file);
    std::string line;
    std::getline(fs, line);
    return line;
}

waypoints_t waypoints = "roygbv";

size_t part1(const program_t& program)
{
    size_t pos = 0;
    size_t sum = 0;
    for(auto c : program){
        bool found = false;
        while(!found){
            pos = (pos + 1) % waypoints.size();
            sum++;
            if(waypoints[pos] == c){
                found = true;
            }
        }
    }
    return sum;
}

size_t part2(const program_t& program)
{
    std::map<char, int> count_map;
    for(char c : program){
        count_map[c]++;
    }

    size_t pos = 0;
    size_t sum = 0;
    for(size_t i=0; i<program.size(); ++i) {
        for(size_t j=waypoints.size(); j>0; --j) {
            size_t next = (pos + j) % waypoints.size();
            if(count_map[waypoints[next]] > 0) {
                sum += j;
                count_map[waypoints[next]]--;
                pos = next;
                break;
            }
        }
    }
    return sum;
}

void main()
{
    auto test_values = load_input("../src/day02/test_input.txt");
    auto actual_values = load_input("../src/day02/input.txt");

    std::cout << "part1: " << part1("obbvb") << std::endl;
    std::cout << "part1: " << part1("roygbv") << std::endl;
    std::cout << "part1: " << part1("vbgyor") << std::endl;
    std::cout << "part1: " << part1("vvvvvv") << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2("rybryb") << std::endl;
    std::cout << "part2: " << part2("vrvbvg") << std::endl;
    std::cout << "part2: " << part2("groovyyoyo") << std::endl;
    std::cout << "part2: " << part2("roygbvroygbvroygbv") << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}