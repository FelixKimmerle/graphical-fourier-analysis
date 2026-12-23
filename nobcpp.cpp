// Build script of graphical-fourier-analysis (https://github.com/FelixKimmerle/nobcpp):
//
//     c++ -std=c++20 -o nobcpp nobcpp.cpp     once, it rebuilds itself afterwards
//     ./nobcpp release run                    build and start build/release/GraphicalFourierAnalysis
//     ./nobcpp release run -- "sin(2pi x)"    the function goes after --
#include "nobcpp.hpp"

int main(int argc, char** argv)
{
    nob::rebuild_self(__FILE__, argc, argv, {"nobcpp.hpp"});

    nob::Build b(argc, argv);
    b.flags.std = 17;
    b.flags.warnings = nob::Warnings::Extra;

    // Window and text, built as a static library with SFML's bundled FreeType and HarfBuzz, so their
    // system -dev packages are not needed.
    auto sfml = b.cmake(b.fetch("SFML", {.git = "https://github.com/SFML/SFML", .ref = "3.1.0"}),
                        {.targets = {"SFML::Graphics"},
                         .options = {"SFML_BUILD_AUDIO=OFF", "SFML_BUILD_NETWORK=OFF", "SFML_USE_SYSTEM_DEPS=OFF"},
                         .components = {"Graphics"},
                         // SFML's CMake package looks for the shared build unless told
                         .probe_variables = {"SFML_STATIC_LIBRARIES=ON"}});

    auto app = b.executable("GraphicalFourierAnalysis");
    app->add_source("main.cpp").add_sources("FT").add_sources("Math").add_sources("Plot");
    app->include_dir(".");
    app->link(sfml);

    return b.run();
}
