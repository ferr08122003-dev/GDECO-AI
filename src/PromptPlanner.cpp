
#include "PromptPlanner.hpp"
#include <algorithm>
#include <cctype>

namespace DecoAI {

DecorationPlan PromptPlanner::createPlan(const std::string& prompt) {
    DecorationPlan plan;

    std::string text = prompt;

    std::transform(
        text.begin(),
        text.end(),
        text.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        }
    );

    plan.description = prompt;
    plan.style = "Modern";

    if (text.find("futur") != std::string::npos ||
        text.find("cyber") != std::string::npos) {
        plan.style = "Futuristic";
    }
    else if (text.find("nature") != std::string::npos ||
             text.find("forest") != std::string::npos) {
        plan.style = "Nature";
    }
    else if (text.find("space") != std::string::npos ||
             text.find("galaxy") != std::string::npos) {
        plan.style = "Space";
    }
    else if (text.find("fire") != std::string::npos ||
             text.find("lava") != std::string::npos) {
        plan.style = "Fire";
    }
    else if (text.find("underwater") != std::string::npos ||
             text.find("ocean") != std::string::npos) {
        plan.style = "Underwater";
    }

    plan.suggestions.push_back("Create structures matching the " + plan.style + " style");

    if (text.find("blue") != std::string::npos)
        plan.suggestions.push_back("Use blue color elements");

    if (text.find("purple") != std::string::npos)
        plan.suggestions.push_back("Use purple color elements");

    if (text.find("red") != std::string::npos)
        plan.suggestions.push_back("Use red color elements");

    if (text.find("glow") != std::string::npos ||
        text.find("neon") != std::string::npos)
        plan.suggestions.push_back("Add glow and neon effects");

    if (text.find("dark") != std::string::npos)
        plan.suggestions.push_back("Use dark backgrounds and contrast");

    if (text.find("detail") != std::string::npos)
        plan.suggestions.push_back("Add extra decorative details");

    plan.suggestions.push_back("Improve visual composition");
    plan.suggestions.push_back("Keep decoration consistent throughout the level");

    return plan;
}

}
