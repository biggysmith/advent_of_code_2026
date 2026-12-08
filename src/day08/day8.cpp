#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

struct situation_t{
    std::string seed;
    int start;
    int length;
};

situation_t load_input(const std::string& file) {
    situation_t ret;
    std::ifstream fs(file);
    std::string line;
    std::getline(fs, line);
    ret.seed = line.substr(line.find(":")+2);
    std::getline(fs, line);  
    ret.start = std::stoi(line.substr(line.find(":")+2));
    std::getline(fs, line);  
    ret.length = std::stoi(line.substr(line.find(":")+2));
    return ret;
}

// we add n chars every gen so length(n) is: 1 + 2 + 3 + ... i.e. n(n+1)/2 i.e. triangular numbers
// triangular root of x (inverse triangular number) is n = sqrt(8 * x + 1) - 1) / 2 see: https://en.wikipedia.org/wiki/Triangular_number
// work backwards to figure out which seed char the current char could come from

uint64_t triangular(uint64_t n) {
    return n * (n + 1) / 2;
};

std::string triangular_step_back(const std::string& seed, uint64_t offset, size_t length)
{
    std::string password;

    for(size_t i=0; i<length; ++i) 
    {
       uint64_t pos = offset + i;

        while(pos >= seed.size()) 
        {
            pos -= seed.size();

            uint64_t n = (uint64_t)(std::sqrt(8 * pos + 1) - 1) / 2;

            while(triangular(n) > pos) --n;
            while(pos - triangular(n) > n) ++n;

            pos = 2*n - (pos - triangular(n));
        }

        password += seed[pos];
    }

    return password;
}

std::string process(const situation_t& situation, uint64_t offset)
{
    return triangular_step_back(situation.seed, offset + situation.start - 1, situation.length);
}

void main()
{
    auto test_values = load_input("../src/day08/test_input.txt");
    auto actual_values = load_input("../src/day08/input.txt");

    std::cout << "part1: " << process(test_values, 0ull) << std::endl;
    std::cout << "part1: " << process(actual_values, 0ull) << std::endl;

    std::cout << "part2: " << process(test_values, 100'000'000'000'000ull) << std::endl;
    std::cout << "part2: " << process(actual_values, 100'000'000'000'000ull) << std::endl;
}