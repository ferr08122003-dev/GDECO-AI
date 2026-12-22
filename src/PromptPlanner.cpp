
#include "PromptPlanner.hpp"

#include <algorithm>
#include <cctype>

namespace decoai {

DecorationPlan makePlan(const std::string& prompt) {

    DecorationPlan plan;
    plan.style = "Custom";

    std::string text = prompt;

    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    if (text.find("cyberpunk") != std::string::npos) {

        plan.suggestions.push_back({
            "Colors",
            "Neon cyan, purple and dark blue."
        });

        plan.suggestions.push_back({
            "Lighting",
            "Futuristic glow lighting."
        });

        plan.suggestions.push_back({
            "Background",
            "Cyberpunk futuristic environment."
        });

    } else {

        plan.suggestions.push_back({
            "Colors",
            "Generate a custom color palette."
        });

        plan.suggestions.push_back({
            "Decoration",
            "Create a consistent visual theme."
        });

        plan.suggestions.push_back({
            "Details",
            "Add decorative details to important areas."
        });
    }

    plan.suggestions.push_back({
        "Quality",
        "All quality configuration selected."
    });

    return plan;
}

}
