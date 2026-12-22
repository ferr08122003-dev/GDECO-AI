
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

    // Detectar estilos
    if (text.find("futur") != std::string::npos ||
        text.find("cyber") != std::string::npos) {
        plan.style = "Futuristic";
    }
    else if (text.find("naturaleza") != std::string::npos ||
             text.find("bosque") != std::string::npos ||
             text.find("nature") != std::string::npos ||
             text.find("forest") != std::string::npos) {
        plan.style = "Nature";
    }
    else if (text.find("espacio") != std::string::npos ||
             text.find("galaxia") != std::string::npos ||
             text.find("space") != std::string::npos ||
             text.find("galaxy") != std::string::npos) {
        plan.style = "Space";
    }
    else if (text.find("fuego") != std::string::npos ||
             text.find("lava") != std::string::npos ||
             text.find("fire") != std::string::npos) {
        plan.style = "Fire";
    }
    else if (text.find("submarino") != std::string::npos ||
             text.find("oceano") != std::string::npos ||
             text.find("underwater") != std::string::npos ||
             text.find("ocean") != std::string::npos) {
        plan.style = "Underwater";
    }

    plan.suggestions.push_back(
        "Create structures matching the " + plan.style + " style"
    );

    // Detectar colores en español
    if (text.find("azul") != std::string::npos)
        plan.suggestions.push_back("Color detectado: AZUL");

    if (text.find("rojo") != std::string::npos)
        plan.suggestions.push_back("Color detectado: ROJO");

    if (text.find("verde") != std::string::npos)
        plan.suggestions.push_back("Color detectado: VERDE");

    if (text.find("morado") != std::string::npos ||
        text.find("purpura") != std::string::npos ||
        text.find("púrpura") != std::string::npos)
        plan.suggestions.push_back("Color detectado: MORADO");

    if (text.find("amarillo") != std::string::npos)
        plan.suggestions.push_back("Color detectado: AMARILLO");

    if (text.find("naranja") != std::string::npos)
        plan.suggestions.push_back("Color detectado: NARANJA");

    if (text.find("rosa") != std::string::npos)
        plan.suggestions.push_back("Color detectado: ROSA");

    if (text.find("blanco") != std::string::npos)
        plan.suggestions.push_back("Color detectado: BLANCO");

    if (text.find("negro") != std::string::npos)
        plan.suggestions.push_back("Color detectado: NEGRO");

    // Efectos
    if (text.find("brillo") != std::string::npos ||
        text.find("neon") != std::string::npos ||
        text.find("glow") != std::string::npos)
        plan.suggestions.push_back("Add glow and neon effects");

    if (text.find("oscuro") != std::string::npos ||
        text.find("dark") != std::string::npos)
        plan.suggestions.push_back("Use dark backgrounds and contrast");

    if (text.find("detalle") != std::string::npos ||
        text.find("detail") != std::string::npos)
        plan.suggestions.push_back("Add extra decorative details");

    plan.suggestions.push_back("Improve visual composition");
    plan.suggestions.push_back("Keep decoration consistent throughout the level");

    return plan;
}

}
