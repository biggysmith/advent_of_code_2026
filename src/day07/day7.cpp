#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <matrix.hpp>

struct pos_t { int x, y; };

struct instruction_t{
    enum { at_op=0, from_op, between_op } op;
    pos_t at_pos;
    pos_t from_pos;
    std::string at_label;
    std::string from_label;
    std::string between_a_label;
    std::string between_b_label;
};

using instructions_t = std::multimap<std::string, instruction_t>;

instructions_t load_input(const std::string& file) {
    instructions_t ret;
    std::ifstream fs(file);
    std::string line;
    while (std::getline(fs, line)) {
        instruction_t in;
        char a[256], b[256], c[256];
        if(sscanf_s(line.c_str(), "%255s is at %d,%d", a, (unsigned)sizeof(a), &in.at_pos.x, &in.at_pos.y) == 3){
            in.op = instruction_t::at_op;
        }else if(sscanf_s(line.c_str(), "%255s is %d,%d from %255s", a, (unsigned)sizeof(a), &in.from_pos.x, &in.from_pos.y, b, (unsigned)sizeof(b)) == 4){
            in.op = instruction_t::from_op;
            in.from_label = b;
        }else if (sscanf_s(line.c_str(), "%255s is between %255s and %255s", a, (unsigned)sizeof(a), b, (unsigned)sizeof(b), c, (unsigned)sizeof(c)) == 3) {
            in.op = instruction_t::between_op;
            in.between_a_label = b;
            in.between_b_label = c;
        }
        ret.emplace(a, in);
    }
    return ret;
}

void process(const instructions_t& instructions, const std::string& part)
{
    std::map<std::string, int> label_index_map;

    for(auto& [label, ins] : instructions) {
        label_index_map.try_emplace(label, (int)label_index_map.size());

        switch (ins.op) {
            case instruction_t::at_op:
                break;

            case instruction_t::from_op:
                label_index_map.try_emplace(ins.from_label, (int)label_index_map.size());
                break;

            case instruction_t::between_op:
                label_index_map.try_emplace(ins.between_a_label, (int)label_index_map.size());
                label_index_map.try_emplace(ins.between_b_label, (int)label_index_map.size());
                break;
        }
    }

    using R = rational<long long>;

    int rows = (int)instructions.size();
    int cols = (int)label_index_map.size();

    matrix<R> A(rows, cols);

    std::vector<R> bx(rows);
    std::vector<R> by(rows);

    int r = 0;

    for(const auto& [label, ins] : instructions) {
        int i = label_index_map.at(label);

        switch (ins.op) {
            case instruction_t::at_op:
                // p = (x, y)
                A(r, i) = 1;
                bx[r] = ins.at_pos.x;
                by[r] = ins.at_pos.y;
                break;

            case instruction_t::from_op:
                // p = q + (dx, dy)
                // p - q = (dx, dy)
                A(r, i) += 1;
                A(r, label_index_map.at(ins.from_label)) -= 1;
                bx[r] = ins.from_pos.x;
                by[r] = ins.from_pos.y;
                break;

            case instruction_t::between_op:
                // p = (q + r) / 2
                // 2p - q - r = 0
                A(r, i) += 2;
                A(r, label_index_map.at(ins.between_a_label)) -= 1;
                A(r, label_index_map.at(ins.between_b_label)) -= 1;
                break;
        }

        r++;
    }

    auto Ax = augment(A, bx);
    auto Ay = augment(A, by);

    rref(Ax);
    rref(Ay);

    auto sx = extract_solution(Ax);
    auto sy = extract_solution(Ay);

    auto print_pos = [&](const std::string& label) {
        auto it = label_index_map.find(label);
        if(it == label_index_map.end()){
            return;
        }
        std::cout << part << ": " << (sx.particular[it->second].num/sx.particular[it->second].den) << "," << (sy.particular[it->second].num/sy.particular[it->second].den) << std::endl;
    };

    print_pos("SHOVEL");
    print_pos("X");
}

void main()
{
    auto test_values = load_input("../src/day07/test_input.txt");
    auto actual_values = load_input("../src/day07/input.txt");

    process(test_values, "part1");
    process(actual_values, "part2");
}