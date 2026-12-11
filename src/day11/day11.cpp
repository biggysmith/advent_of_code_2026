#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <optional>

struct instruction_t {
    enum { add_op=0, sub_op } op;
    enum { cond_none=0, cond_less, cond_greater } condition;
    std::optional<int64_t> a, b, c;
};

using instructions_t = std::vector<instruction_t>;

instructions_t load_input(const std::string& file) {
    instructions_t ret;
    std::ifstream fs(file);
    std::string line;
    while (std::getline(fs, line)) {
        instruction_t in;
        char op, cond;
        char a[256], b[256], c[256];
        int count = sscanf_s(line.c_str(), "acc = %s %c %s if acc %c %s", a, (unsigned)sizeof(a), &op, 1u, b, (unsigned)sizeof(b), &cond, 1u, c, (unsigned)sizeof(c));
        in.op = op == '+' ? instruction_t::add_op : instruction_t::sub_op;
        in.condition = count==3 ? instruction_t::cond_none : (cond == '<' ? instruction_t::cond_less : instruction_t::cond_greater);
        if(strcmp(a, "acc") != 0) in.a = std::stoll(std::string(a));
        if(strcmp(b, "acc") != 0) in.b = std::stoll(std::string(b));
        if(count==5 && strcmp(c, "acc") != 0) in.c = std::stoll(std::string(c));
        ret.push_back(in);
    }
    return ret;
}

int64_t part1(const instructions_t& instructions)
{
    int64_t acc = 2026;
    for(auto& in : instructions){
        if (in.condition == instruction_t::cond_none || 
          ((in.condition == instruction_t::cond_less) && acc < in.c) || 
          ((in.condition == instruction_t::cond_greater) && acc > in.c))
        {
            int64_t a = in.a.value_or(acc);
            int64_t b = in.b.value_or(acc);
            acc = in.op == instruction_t::add_op ? (a + b) : (a - b);
        }
    }
    return acc;
}

constexpr int64_t range_min = std::numeric_limits<int64_t>::min();
constexpr int64_t range_max = std::numeric_limits<int64_t>::max();

struct interval_t {
    int64_t lo, hi;
    uint64_t count = 1;

    interval_t intersect(int64_t lower, int64_t upper) const { 
        return { std::max(lo, lower), std::min(hi, upper), count }; 
    }

    interval_t operator+(int64_t value) const {
        interval_t clipped = intersect(value < 0 ? range_min - value : range_min, value > 0 ? range_max - value : range_max);
        if(clipped.lo > clipped.hi) return clipped;
        return { clipped.lo + value, clipped.hi + value, count };
    }

    interval_t operator-(int64_t value) const {
        interval_t clipped = intersect(value > 0 ? range_min + value : range_min, value < 0 ? range_max + value : range_max);
        if(clipped.lo > clipped.hi) return clipped;
        return { clipped.lo - value, clipped.hi - value, count };
    }

    friend interval_t operator-(int64_t value, interval_t interval) {
        interval_t clipped = interval.intersect(value >= 0 ? value - range_max : range_min, value < 0 ? value - range_min : range_max);
        if(clipped.lo > clipped.hi) return clipped;
        return { value - clipped.hi, value - clipped.lo, clipped.count };
    }
};

uint64_t part2(const instructions_t& instructions)
{
    std::vector<interval_t> intervals{ { range_min, range_max } };

    for(auto& ins : instructions)
    {
        std::map<int64_t, uint64_t> count_changes;

        auto record_interval = [&](interval_t r) {
            if(r.lo > r.hi) return;
            count_changes[r.lo] += r.count;
            if(r.hi != range_max){
                count_changes[r.hi + 1] -= r.count;
            }
        };

        for(interval_t r : intervals)
        {
            if(ins.condition == instruction_t::cond_less) {
                record_interval(r.intersect(*ins.c, range_max));
                if(*ins.c == range_min) continue;
                r = r.intersect(range_min, *ins.c - 1);
            }
            else if(ins.condition == instruction_t::cond_greater) {
                record_interval(r.intersect(range_min, *ins.c));
                if(*ins.c == range_max) continue;
                r = r.intersect(*ins.c + 1, range_max);
            }

            interval_t new_interval;
            if(ins.op == instruction_t::add_op){
                new_interval = r + (ins.a ? *ins.a : *ins.b);
            }else{
                new_interval = ins.a ? (*ins.a - r) : (r - *ins.b);
            }

            record_interval(new_interval);
        }

        intervals.clear();

        uint64_t count = 0;
        int64_t start = range_min;

        for(auto [pos, delta] : count_changes) {
            if(delta == 0) continue;
            if(count && start < pos){
                intervals.push_back({ start, pos - 1, count });
            }
            count += delta;
            start = pos;
        }

        if(count > 0) {
            intervals.push_back({ start, range_max, count });
        }
    }

    for(auto& interval : intervals) {
        if(interval.lo <= 2026 && 2026 <= interval.hi){
            return interval.count;
        }
    }
    return 0;
}

void main()
{
    auto test_values = load_input("../src/day11/test_input.txt");
    auto actual_values = load_input("../src/day11/input.txt");

    std::cout << "part1: " << part1(test_values) << std::endl;
    std::cout << "part1: " << part1(actual_values) << std::endl;

    std::cout << "part2: " << part2(test_values) << std::endl;
    std::cout << "part2: " << part2(actual_values) << std::endl;
}