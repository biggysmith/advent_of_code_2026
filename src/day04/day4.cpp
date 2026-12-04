#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using barcodes_t = std::vector<std::string>;

barcodes_t load_input(const std::string& file){
    barcodes_t ret;
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)) {
        ret.push_back(line);
    }
    return ret;
}

bool chunks_equal(const std::string& barcode, int chunk_size)
{
    std::string repeat = barcode.substr(0, chunk_size);

    for(int pos=chunk_size; pos<barcode.size(); pos+=chunk_size) 
    {
        std::string chunk = barcode.substr(pos, chunk_size);

        for(int i=0; i<chunk.size(); ++i) 
        {
            if(chunk[i] == '?'){ 
                continue; // matches anything
            }

            if(repeat[i] == '?'){
                repeat[i] = chunk[i]; // fill in wildcard char
            }
            
            else if(repeat[i] != chunk[i]){
                return false; // actual chars must agree
            }
        }
    }

    return true;
}

size_t min_instructions(const std::string& barcode) 
{
    for(int chunk_size=1; chunk_size<barcode.size(); ++chunk_size)
    {
        if(chunks_equal(barcode, chunk_size)){
            return chunk_size; 
        }
    }

    return barcode.size(); // no valid repeats, return whole size
}

size_t part1(const barcodes_t& barcodes)
{
    size_t sum = 0;
    for(auto& barcode : barcodes){
        sum += min_instructions(barcode);
    }
    return sum;
}

size_t part2(const barcodes_t& barcodes)
{
    std::string mega_code;
    for(auto& barcode : barcodes){
        mega_code += barcode;
    }
    return min_instructions(mega_code);
}

void main()
{
    auto test_values = load_input("../src/day04/test_input.txt");
    auto test_values1 = load_input("../src/day04/test_input1.txt");
    auto actual_values = load_input("../src/day04/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2(test_values1) << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}