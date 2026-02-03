#include "mod_scanner.h"
#include <iostream>
#include <algorithm>

void print_mod_info(const payday2::ModInfo &mod) {
    std::cout << std::endl << std::string(60, '=') << std::endl;
    std::cout << "Mod: " << mod.name << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    if (!mod.version.empty())
        std::cout << "  Version:     " << mod.version << std::endl;
    if (!mod.author.empty())
        std::cout << "  Author:      " << mod.author << std::endl;
    if (!mod.description.empty())
        std::cout << "  Description: " << mod.description << std::endl;
    if (!mod.contact.empty())
        std::cout << "  Contact:     " << mod.contact << std::endl;

    std::cout << "  Path:        " << mod.mod_path << std::endl;

    if (mod.updates_url) {
        std::cout << "  Updates:     " << *mod.updates_url << std::endl;
    }

    if (!mod.hooks.empty()) {
        std::cout << "  Hooks:       ";
        for (size_t i = 0; i < mod.hooks.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << mod.hooks[i];
        }
        std::cout << std::endl;
    }
}

void print_usage(const char *program_name) {
    std::cout << "Payday 2 Mod Health Checker\n";
    std::cout << "Usage: " << program_name << " [options] <mods_directory>\n\n";
    std::cout << "Options:\n";
    std::cout << "  --list-mods        List all discovered mods\n";
    std::cout << "  --help             Show this help message\n";
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    bool list_mods = false;
    std::string mods_dir;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help") {
            print_usage(argv[0]);
            return 0;
        }

        if (arg == "--list-mods") {
            list_mods = true;
        } else {
            mods_dir = arg;
        }
    }

    if (mods_dir.empty()) {
        std::cerr << "Error: Mods directory not specified\n";
        print_usage(argv[0]);
        return 1;
    }

    try {
        payday2::ModScanner scanner(mods_dir);
        auto mods = scanner.scan_mods();

        if (mods.empty()) {
            std::cout << "No mods found in directory: " << mods_dir << std::endl;
            return 0;
        }

        if (list_mods) {
            std::cout << "\n=== Discovered Mods ===\n";
            for (const auto &mod: mods) {
                print_mod_info(mod);
            }
        }

        std::cout << "\n=== Summary ===\n";
        std::cout << "Total mods found: " << mods.size() << std::endl;

        size_t with_updates_url = std::ranges::count_if(mods,
                                                        [](const auto &mod) { return mod.updates_url.has_value(); });
        std::cout << "Mods with update URL: " << with_updates_url << std::endl;

    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
