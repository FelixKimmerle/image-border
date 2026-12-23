// Build script of image-border (https://github.com/FelixKimmerle/nobcpp):
//
//     c++ -std=c++20 -o nobcpp nobcpp.cpp     once, it rebuilds itself afterwards
//     ./nobcpp release                        build build/release/border
#include "nobcpp.hpp"

int main(int argc, char** argv)
{
    nob::rebuild_self(__FILE__, argc, argv, {"nobcpp.hpp"});

    nob::Build b(argc, argv);
    b.flags.std = 17;
    b.flags.warnings = nob::Warnings::Extra;

    // Reads, draws and writes the images. Built as a static library, SFML doesn't have to be installed.
    auto sfml = b.cmake(b.fetch("SFML", {.git = "https://github.com/SFML/SFML", .ref = "3.1.0"}),
                        {.targets = {"SFML::Graphics"},
                         .options = {"SFML_BUILD_AUDIO=OFF", "SFML_BUILD_NETWORK=OFF", "SFML_USE_SYSTEM_DEPS=OFF"},
                         .components = {"Graphics"},
                         // SFML's CMake package looks for the shared build unless told
                         .probe_variables = {"SFML_STATIC_LIBRARIES=ON"}});

    auto app = b.executable("border", "src");
    app->link(sfml);

    return b.run();
}
