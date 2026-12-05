#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <set>
#include <algorithm>
#include <numeric>
#include <queue>

struct button_t {
    enum { append=0, mul, div, replace, oct, bksp } op;
    int a;
    int b;
};

using buttons_t = std::vector<button_t>;

buttons_t load_input(const std::string& file){
    buttons_t ret;
    std::ifstream fs(file);
    std::string line;
    while(std::getline(fs, line)) {
        std::string token;
        std::stringstream ss(line);
         while(ss >> token){
            if(token[1] == '*'){
                ret.push_back({ button_t::mul, token[2]-'0', 0 });
            }else if(token[1] == '/'){
                ret.push_back({ button_t::div, token[2]-'0', 0 });
            }else if(token[2] == '-'){
                ret.push_back({ button_t::replace, token[1]-'0', token[4]-'0' });
            }else if(token[1] == 'o'){
                ret.push_back({ button_t::oct, 0, 0 });
            }else if(token[1] == 'b'){
                ret.push_back({ button_t::bksp, 0, 0 });
            }else{
                ret.push_back({ button_t::append, token[1]-'0', 0 });
            }
        }
    }
    return ret;
}

int replace_digits(int val, int a, int b){  
    std::string s = std::to_string(val);
    std::replace(s.begin(), s.end(), a+'0', b+'0');
    return std::stoi(s);
}

int octal(int val){  
    int result = 0;
    int place = 1;
    while(val > 0) {
        result += (val % 8) * place;
        val /= 8;
        place *= 10;
    }
    return result;
}

int display_number(const buttons_t& buttons){
    int val = 0;
    for(auto& button : buttons){
        switch(button.op){
            case button_t::append:      val = val * 10 + button.a;                          break;
            case button_t::mul:         val = val * button.a;                               break;
            case button_t::div:         val = val / button.a;                               break;
            case button_t::replace:     val = replace_digits(val, button.a, button.b);      break;
            case button_t::oct:         val = octal(val);                                   break;
            case button_t::bksp:        val = val / 10;                                     break;
        }
    }
    return val;
}

size_t bfs(const buttons_t& buttons, bool part1)
{
    std::set<int> numbers;
    std::queue<buttons_t> q;

    q.push({});

    while(!q.empty())
    {
        buttons_t button_seq = q.front();
        q.pop();

        int num = display_number(button_seq);
        if(!part1 && num >= 10'000){
            continue; // too many digits in part 2
        }

        bool inserted = numbers.insert(num).second;
        if(!part1 && !inserted){
            continue; // avoid duplicate numbers in part 2
        }

        if(part1 && button_seq.size() == 3){
            continue; // stop at 3 button presses in part 1
        }

        for(auto& button : buttons){
            auto next_seq = button_seq;
            next_seq.push_back(button);
            q.push(std::move(next_seq));
        }
    }

    return std::accumulate(numbers.begin(), numbers.end(), 0ull, std::plus<>{});
}

void main()
{
    auto test_values = load_input("../src/day05/test_input.txt");
    auto actual_values = load_input("../src/day05/input.txt");

    std::cout << "part1: " << bfs(test_values, true) << std::endl;
    std::cout << "part1: " << bfs(actual_values, true) << std::endl;

    std::cout << "part2: " << bfs(test_values, false) << std::endl;
    std::cout << "part2: " << bfs(actual_values, false) << std::endl;
}