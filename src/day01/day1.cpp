#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using ids_t = std::vector<int>;

ids_t load_input(const std::string& file){
    ids_t ret;
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)) {
        ret.push_back(std::stoi(line));
    }
    return ret;
}

int process(const ids_t& ids, bool part1)
{
    std::map<int,int> count_map;
    for(int id : ids){
        count_map[id]++;
    };

    std::vector<std::pair<int,int>> counts;
    for(auto [id, count] : count_map){
        counts.push_back({id, count});
    }

    std::partial_sort(counts.begin(), counts.begin()+3, counts.end(), [=](auto& a, auto& b){
        return part1 ? a.second > b.second : a.second < b.second;
    });

    return counts[0].first * counts[1].first * counts[2].first;
}

void main()
{
    auto test_values = load_input("../src/day01/test_input.txt");
    auto actual_values = load_input("../src/day01/input.txt");

    std::cout << "part1: " << process(test_values, true) << std::endl;
    std::cout << "part1: " << process(actual_values, true) << std::endl;

    std::cout << "part2: " << process(test_values, false) << std::endl;
    std::cout << "part2: " << process(actual_values, false) << std::endl;
}