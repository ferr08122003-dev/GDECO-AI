
#include "PromptPlanner.hpp"

namespace DecoAI {

DecorationPlan makePlan(const std::string& prompt) {
    DecorationPlan plan;

    plan.prompt = prompt;

    return plan;
}

}
