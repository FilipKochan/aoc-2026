#include <iostream>
#include <print>
#include <string>
#include <vector>
#include <functional>
#include <set>
#include <ranges>
#include <algorithm>
#include <queue>

enum OperationType {
    APPEND,
    MULT,
    DIV,
    OCT,
    BKSP,
    REPLACE,
};

class Operation {
private:
    OperationType op_type;
    int opA{};
    int opB{};

public:
    Operation(std::string_view button) {
        if (button[0] != '[' || button[std::ssize(button) - 1] != ']') {
            throw std::invalid_argument{"invalid button input"};
        }
        auto body = button.substr(1, std::ssize(button) - 2);
        if (body[0] == '*') {
            std::string num{body.substr(1)};
            op_type = OperationType::MULT;
            opA = std::stoi(num);
        } else if (body[0] == '/') {
            std::string num{body.substr(1)};
            op_type = OperationType::DIV;
            opA = std::stoi(num);
        } else if (body == "oct") {
            op_type = OperationType::OCT;
        } else if (body == "bksp") {
            op_type = OperationType::BKSP;
        } else if (auto pos = body.find("->"); pos != body.npos){
            op_type = OperationType::REPLACE;
            std::string opAtmp{body.substr(0, 1)};
            opA = std::stoi(opAtmp);
            std::string opBtmp{body.substr(3, 1)};
            opB = std::stoi(opBtmp);
        } else {
            op_type = OperationType::APPEND;
            std::string num{body}; 
            opA = std::stoi(num);
        }
    }

    int eval(int input) const {
        switch (op_type) {
            case OperationType::APPEND: {
                return input * 10 + opA;
            }
            case OperationType::MULT: {
                return input * opA;
            }
            case OperationType::DIV: {
                return input / opA;
            }
            case OperationType::BKSP: {
                return input / 10;
            }
            case OperationType::OCT: {
                int val_in_oct = 0;
                int order = 1;

                while (input) {
                    int rem = input % 8;
                    input /= 8;                    
                    val_in_oct += rem * order;
                    order *= 10;
                }

                return val_in_oct;
            }
            case OperationType::REPLACE: {
                if (input == 0) {
                    return 0 == opA ? opB : 0;
                }
                int result = 0;
                int offset = 1;
                while (input) {
                    int next_char = input % 10;
                    result += (next_char == opA ? opB : next_char) * offset;
                    input /= 10;
                    offset *= 10;
                }
                return result;
            }
            default: {
                std::unreachable();
            }
        }
    }

    std::string display() const {
               switch (op_type) {
            case OperationType::APPEND: {
                return std::format("[{}]", opA);
            }
            case OperationType::MULT: {
                return std::format("[*{}]", opA);
            }
            case OperationType::DIV: {
                return std::format("[/{}]", opA);
            }
            case OperationType::BKSP: {
                return std::format("[bksp]");
            }
            case OperationType::OCT: {
                return std::format("[oct]", opA);
            }
            case OperationType::REPLACE: {
                return std::format("[{}->{}]", opA, opB);
            }
            default: {
                std::unreachable();
            }
        }
        
    }
};

int main() {
    std::string button;
    std::vector<Operation> operations;
    while(std::cin >> button) {
        operations.emplace_back(button);
    }

    std::set<int> outputs;
    outputs.insert(0);
    std::set<int> next_layer;

    for (int i = 0; i < 3; ++i) {        
        for (int reachable: outputs) {
            for (const auto &op: operations) {
                next_layer.insert(op.eval(reachable));
            }
        }
        outputs.merge(next_layer);
        next_layer.clear();
    }

    auto sum_set = [](const auto& set){return std::ranges::fold_left(set, 0, std::plus{});};

    std::println("answer 1: {}", sum_set(outputs));
    
    std::queue<int> q{};
    std::set<int> done;

    q.push(0);

    while (!q.empty()) {
        int current = q.front(); q.pop();

        auto [_, inserted] = done.emplace(current);
        if (!inserted) {
            // we already processed this result
            continue;
        }

        for (const auto& op: operations) {
            // results can only have 4 digits at max
            if (int val = op.eval(current); val < 10000) {
                q.push(val);
            }
        }
    }


    std::println("answer 2: {}", sum_set(done));

    return 0;
}