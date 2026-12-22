
#pragma once

#include <string>
#include <vector>

namespace DecoAI {

struct DecorationPlan {
    std::string style;
    std::string description;
    std::string color;
    std::vector<std::string> suggestions;
};

class PromptPlanner {
public:
    static DecorationPlan createPlan(const std::string& prompt);
};

}
