
#pragma once

#include <string>

namespace decoai {

enum class Scope {
    Selection,
    WholeLevel,
    Both
};

enum class Quality {
    All,
    Optimized,
    Extreme
};

struct Config {
    Scope scope = Scope::Both;
    Quality quality = Quality::All;

    std::string style = "custom";
    std::string prompt = "";
};

}
