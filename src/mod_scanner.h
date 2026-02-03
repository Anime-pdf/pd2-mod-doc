#pragma once

#include <filesystem>

#include "mod_info.h"

namespace payday2 {
    class ModScanner {
    public:
        explicit ModScanner(const std::filesystem::path &mods_directory);

        std::vector<ModInfo> scan_mods() const;

        const std::filesystem::path &get_mods_directory() const { return mods_dir_; }

    private:
        std::filesystem::path mods_dir_;

        std::vector<std::filesystem::path> find_mod_files() const;

        static std::optional<ModInfo> parse_mod_file(const std::filesystem::path &mod_txt_path);
    };
}
