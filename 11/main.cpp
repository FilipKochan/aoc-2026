#include <print>
#include <string>
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <exception>
#include <set>
#include <ranges>

enum ParsingState
{
    LEFT_SIDE_ACC,
    EQUALS,
    ACC_OR_NUM_LEFT,
    PLUS,
    MINUS,
    ACC_RIGHT,
    NUM_RIGHT,
    IF_OR_NEXT_INSTRUCTION,
    ACC_IF,
    GT_LT,
    IF_NUM
};

enum Operations
{
    PLUS_OP,
    MINUS_OP,
    NONE_OP
};

enum Comparisons
{
    LT_CMP,
    GT_CMP,
    NONE_CMP
};

struct Instruction
{
    Operations operation;
    Comparisons comparison;
    int64_t operand;
    int64_t compare_to;

    int64_t comparison_holds_against(int64_t acc) const
    {
        switch (comparison)
        {
        case LT_CMP:
            return acc < compare_to;
        case GT_CMP:
            return acc > compare_to;
        default:
            return true;
        }
    }
    int64_t evaluate(int64_t acc) const
    {
        bool condition_met = comparison_holds_against(acc);
 
        switch (operation)
        {
        case PLUS_OP:
        {
            if (condition_met)
                return acc == INT64_MAX ? INT64_MAX : acc == INT64_MIN ? INT64_MIN : acc + operand;
            break;
        }
        case MINUS_OP:
        {
            if (condition_met)
                return acc == INT64_MAX ? INT64_MIN : acc == INT64_MIN ? INT64_MAX : operand - acc;
            break;
        }
        default:
            std::unreachable();
        }
        return acc;
    }
    int64_t undo_operation(int64_t acc) const 
    {
        switch (operation)
        {
        case PLUS_OP:
        {
            return acc - operand;
        }
        case MINUS_OP:
        {
            return operand - acc;
        }
        default:
            std::unreachable();
        }   
    }
};


using XY = std::pair<int64_t, int64_t>;

struct Interval {
    Interval(int64_t from, int64_t to, int64_t slope, int64_t offset): from{from}, to{to}, slope{slope}, offset{offset} {}

    bool contains_y(int64_t y) const {
        int64_t start_y = f(from);
        int64_t end_y = f(to);
        // std::println("{} - {} - {}", start_y, y, end_y);

        return (start_y < end_y) ? (start_y <= y && y < end_y) : (start_y >= y && y > end_y);
    }

    bool has_domain(int64_t x) const {
        return from <= x && x < to;
    }
    
    void add(int64_t value) {
        offset += value;
    }

    void substract(int64_t value) {
        slope *= -1;
        offset = value - offset;
    }

    int64_t find_x(int64_t y2) {
        // random point on the line
        int64_t x1 = 0;
        int64_t y1 = f(x1);
        // slope is always +-1, so /slope = *slope
        return (y1 + y2 - 2 * offset) * slope - x1;
    }

    int64_t f(int64_t x) const {
        if (x == INT64_MAX) {
            return slope == 1 ? INT64_MAX : INT64_MIN;
        }
        if (x == INT64_MIN) {
            return slope == 1 ? INT64_MIN : INT64_MAX;
        }

        return x * slope + offset;
    }

    void show() const {
        // std::println("from {} to {} offset {} slope {}", from, to, offset, slope);
    }

    int64_t from;
    int64_t to;
    int64_t slope;
    int64_t offset;
};


void sanity_check(const auto& program, int64_t how_many_instructions, const auto &intervals) {
    int64_t range = 500;
    for (int64_t i = -range; i < range; ++i) {
        // validate that intervals hold up to N instructions

        int64_t expected = std::ranges::fold_left(program | std::views::take(how_many_instructions), i, [](auto cur, const auto &inst)
                                                        { return inst.evaluate(cur); });

        
        int64_t in_how_many_intervals_found = 0;
        for (const auto& interval: intervals) {
            if (interval.has_domain(i)) {
                int64_t y = interval.f(i);
                if (y != expected) {
                    interval.show();
                    // std::println("for x = {} expected {}, got {} at {} instructions", i, expected, y, how_many_instructions);
                    throw std::logic_error("unexpected interval value");
                }
                in_how_many_intervals_found++;
            }
        }
        if (in_how_many_intervals_found != 1) {
            // std::println("found one value in domain of {} intervals at {} instructions", in_how_many_intervals_found, how_many_instructions);
            throw std::logic_error("found in unexpected numbers of intervals");
        }
    }
}

int main()
{
    std::string tok;

    int64_t operand = 0;
    int64_t compare_to = 0;

    Comparisons current_cmp = NONE_CMP;
    Operations current_op = NONE_OP;
    ParsingState state = LEFT_SIDE_ACC;

    std::vector<Instruction> program;

    while (std::cin >> tok)
    {
        switch (state)
        {
        case LEFT_SIDE_ACC:
        {
            if (tok != "acc")
                throw std::format_error("expected acc");
            state = EQUALS;
            break;
        }
        case EQUALS:
        {
            if (tok != "=")
                throw std::format_error("expected =");
            state = ACC_OR_NUM_LEFT;

            if (current_op != NONE_OP)
            {
                Instruction i;
                i.compare_to = compare_to;
                i.operand = operand;
                i.comparison = current_cmp;
                i.operation = current_op;
                program.push_back(std::move(i));
            }

            current_op = NONE_OP;
            current_cmp = NONE_CMP;
            break;
        }
        case ACC_OR_NUM_LEFT:
        {
            if (tok == "acc")
            {
                state = PLUS;
            }
            else
            {
                operand = std::stoll(tok);
                state = MINUS;
            }
            break;
        }
        case PLUS:
        {
            if (tok != "+")
                throw std::format_error("expected +");
            current_op = PLUS_OP;
            state = NUM_RIGHT;
            break;
        }
        case MINUS:
        {
            if (tok != "-")
                throw std::format_error("expected -");
            current_op = MINUS_OP;
            state = ACC_RIGHT;
            break;
        }
        case ACC_RIGHT:
        {
            if (tok != "acc")
                throw std::format_error("expected acc as an operand");
            state = IF_OR_NEXT_INSTRUCTION;
            break;
        }
        case NUM_RIGHT:
        {
            operand = std::stoll(tok);
            state = IF_OR_NEXT_INSTRUCTION;
            break;
        }
        case IF_OR_NEXT_INSTRUCTION:
        {
            if (tok == "if")
            {
                state = ACC_IF;
                break;
            }
            if (tok == "acc")
            {
                // new instruction
                state = EQUALS;
                break;
            }
            throw std::format_error("expected if or new instruction");
        }
        case ACC_IF:
        {
            if (tok != "acc")
                throw std::format_error("expected acc after if");
            state = GT_LT;
            break;
        }
        case GT_LT:
        {
            if (tok != "<" && tok != ">")
                throw std::format_error("expected < or >");
            current_cmp = tok == ">" ? GT_CMP : LT_CMP;
            state = IF_NUM;
            break;
        }
        case IF_NUM:
        {
            compare_to = std::stoll(tok);
            state = LEFT_SIDE_ACC;
            break;
        }
        default:
        {
            throw std::runtime_error("unknown state");
        }
        }
    }

    {
        // record also the last instruction
        Instruction i;
        i.compare_to = compare_to;
        i.operand = operand;
        i.comparison = current_cmp;
        i.operation = current_op;
        program.push_back(std::move(i));
    }

    std::println("answer 1: {}", std::ranges::fold_left(program, 2026ll, [](auto cur, const auto &inst)
                                                        { return inst.evaluate(cur); }));


    // std::queue<std::pair<int64_t, int64_t>> states;

    // states.push({2026ll, std::ssize(program) - 1});

    // std::set<int64_t> init_values;

    // int64_t iterations = 0;
    // while (!states.empty()) {
    //     auto [wanted_acc, instruction_index] = states.front();
    //     states.pop();

    //     if (instruction_index < 0) {
    //         init_values.insert(wanted_acc);
    //         continue;
    //     }
        
    //     const auto & instruction = program.at(instruction_index);

    //     auto prev_acc = instruction.undo_operation(wanted_acc);

    //     if (instruction.comparison == NONE_CMP) {
    //         states.push({prev_acc, instruction_index - 1});
    //         continue;
    //     }
        
    //     if (instruction.comparison_holds_against(prev_acc)) {
    //         // this is a valid operation, can undo
    //         states.push({prev_acc, instruction_index - 1});
    //     } 

    //     if (!instruction.comparison_holds_against(wanted_acc)) {
    //         // acc could have already been wanted, provided the instruction didn't run
    //         states.push({wanted_acc, instruction_index - 1});
    //     }
    //     ++iterations;

    //     if (iterations % 100000 == 0) {
    //         // std::println("iteration {}, queue size: {}, level: {}", iterations, states.size(), instruction_index);
    //     }
    // }

    // // std::println("answer 2: {}", init_values.size());


    std::vector<Interval> intervals;
    // starting with one interval from -inf to inf
    intervals.push_back({INT64_MIN, INT64_MAX, 1, 0});

    
    for (int64_t pc = 0; pc < std::ssize(program); ++pc) {
        std::println("{} intervals at pc = {}", intervals.size(), pc);
        const auto& instruction = program.at(pc);
        std::vector<Interval> new_intervals;


        // std::println("******************");
        for (auto interval: intervals) {
            // std::println("examining interval: ");
            interval.show();
            if (instruction.comparison == Comparisons::NONE_CMP) {
                // just offset the interval
                instruction.operation == Operations::PLUS_OP ? interval.add(instruction.operand) : interval.substract(instruction.operand);
                // std::println("appended from none comparison:");
                interval.show();
                new_intervals.push_back(std::move(interval));
                continue;
            }

            int64_t end_y;
            if (interval.slope > 0) {
            if (instruction.comparison == Comparisons::LT_CMP) {
                end_y = instruction.compare_to;
            } else {
                end_y = instruction.compare_to + 1;
            }
            } else {
             if (instruction.comparison == Comparisons::LT_CMP) {
                end_y = instruction.compare_to - 1;
            } else {
                end_y = instruction.compare_to;
            }   
            } 

            // std::println("targeting y value {}", end_y);
             if (interval.contains_y(end_y)) {
                Interval new_left{interval};
                Interval new_right{interval};
                // std::println("contains {}", end_y);
                int64_t border_x = interval.find_x(end_y);
                if (!interval.has_domain(border_x)) {
                    // std::println("splitting interval:");
                    interval.show();
                    throw std::logic_error("new border not in the middle of interval");
                }

                new_left.to = border_x;
                new_right.from = border_x;

                if (instruction.comparison == LT_CMP) {
                if (interval.slope > 0) {
                    // new left will be affected by the change
                    instruction.operation == Operations::PLUS_OP ? new_left.add(instruction.operand) : new_left.substract(instruction.operand);
                } else {
                    // else, the right is affected
                    instruction.operation == Operations::PLUS_OP ? new_right.add(instruction.operand) : new_right.substract(instruction.operand); 
                }
                } else {
                if (interval.slope < 0) {
                    // new left will be affected by the change
                    instruction.operation == Operations::PLUS_OP ? new_left.add(instruction.operand) : new_left.substract(instruction.operand);
                } else {
                    // else, the right is affected
                    instruction.operation == Operations::PLUS_OP ? new_right.add(instruction.operand) : new_right.substract(instruction.operand); 
                }
                }
                

                // std::println("appended two:");
                new_left.show();
                new_right.show();
                new_intervals.push_back(new_left);
                new_intervals.push_back(new_right);
                continue;
            } 

            // std::println("did not contain {}", end_y);

            // either all interval will transform or not
            if (instruction.comparison_holds_against(interval.f(interval.from))) {
                instruction.operation == Operations::PLUS_OP ? interval.add(instruction.operand) : interval.substract(instruction.operand);
                // std::println("appended unsplit interval:");
                interval.show();
                new_intervals.push_back(std::move(interval));                
                continue; 
            }

            // the interval is not affected at all
            // std::println("appended unaffected interval:");
            interval.show();
            new_intervals.push_back(std::move(interval));
        }
        
        intervals.clear();
        intervals = new_intervals;
  
        // sanity_check(program, pc + 1, intervals);
    }

    int which_has_2026 = 0;
    for (const auto &itvl: intervals) {
        itvl.show();
        if (itvl.contains_y(2026ll)) {
            which_has_2026++;
        }
    }

    std::println("answer 2: {}", which_has_2026);
    return 0;
}