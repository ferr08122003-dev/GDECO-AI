
#pragma once

#include <string>
#include <vector>

namespace decoai {

struct DecorationSuggestion {
    std::string category;
    std::string description;
};

struct DecorationPlan {
    std::string style;
    std::vector<DecorationSuggestion> suggestions;
};

// Genera propuestas de decoración a partir del prompt.
DecorationPlan makePlan(const std::string& prompt);

}
