
#include "PromptPlanner.hpp"

namespace DecoAI {

DecorationPlan PromptPlanner::createPlan(const std::string& prompt) {
    DecorationPlan plan;

    plan.style = "Modern";
    plan.description = prompt;

    plan.suggestions = {
        "Add detailed structures",
        "Use matching colors",
        "Add glow effects",
        "Improve visual composition"
    };

    return plan;
}

}
