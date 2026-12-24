#ifndef CHECK_HPP_
#define CHECK_HPP_

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include "../src/load_img.hpp"

static int failures = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        if (!(cond)) {                                               \
            std::cerr << __FILE__ << ":" << __LINE__                 \
                      << ": check failed: " #cond << std::endl;      \
            failures++;                                              \
        }                                                            \
    } while (0)

// Temporary directory, removed when it goes out of scope
struct TempDir {
    std::filesystem::path path;

    TempDir() {
        std::string tmpl =
            (std::filesystem::temp_directory_path() / "fbtest-XXXXXX").string();
        if (!mkdtemp(&tmpl[0])) {
            std::cerr << "Cannot create temporary directory." << std::endl;
            std::exit(1);
        }
        path = tmpl;
    }

    ~TempDir() { std::filesystem::remove_all(path); }

    std::string file(const std::string& name) const {
        return (path / name).string();
    }
};

inline int report(const char* name) {
    std::cout << name << ": " << (failures ? "FAILED" : "OK") << std::endl;
    return failures ? 1 : 0;
}

#endif
