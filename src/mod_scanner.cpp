#include "mod_scanner.h"

#include <expected>
#include <fstream>
#include <iostream>

#include "utils/json.h"

namespace payday2 {
    ModScanner::ModScanner(const std::filesystem::path &mods_directory)
        : mods_dir_(mods_directory) {
        if (!std::filesystem::exists(mods_dir_)) {
            throw std::runtime_error("Mods directory does not exist: " + mods_dir_.string());
        }

        if (!std::filesystem::is_directory(mods_dir_)) {
            throw std::runtime_error("Path is not directory: " + mods_dir_.string());
        }
    }

    std::vector<std::filesystem::path> ModScanner::find_mod_files() const {
        std::vector<std::filesystem::path> mod_files;

        try {
            for (const auto &entry: std::filesystem::recursive_directory_iterator(
                     mods_dir_,
                     std::filesystem::directory_options::skip_permission_denied)) {
                if (entry.is_regular_file() && entry.path().filename() == "mod.txt") {
                    mod_files.emplace_back(entry.path());
                }
            }
        } catch (const std::filesystem::filesystem_error &e) {
            std::cerr << "Filesystem error while scanning: " << e.what() << std::endl;
        }

        return mod_files;
    }

    std::optional<ModInfo> ModScanner::parse_mod_file(const std::filesystem::path &mod_txt_path) {
        auto Parse = [](const std::string &content) -> std::expected<nlohmann::json, std::string> {
            try {
                return nlohmann::json::parse(content, nullptr, true, true, true);
            } catch (const std::exception &e) {
                return std::unexpected(e.what());
            }
        };

        std::ifstream file(mod_txt_path);
        if (!file.is_open()) {
            std::cerr << "Failed to open: " << mod_txt_path << std::endl;
            return std::nullopt;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string raw_content = buffer.str();

        nlohmann::json j;
        auto parse_raw = Parse(raw_content);
        if (!parse_raw.has_value()) {
            std::cerr << "Error parsing " << mod_txt_path << ": " << parse_raw.error() << std::endl;
            std::cerr << "Trying to sanitize it..." << std::endl;

            json::Parser parser(raw_content);
            auto sanitized_content = json::encode(parser.parse().value_or(json::Value(std::monostate{})));

            parse_raw = Parse(sanitized_content);
            if (!parse_raw.has_value()) {
                std::cerr << "Error sanitizing " << mod_txt_path << std::endl;
                std::cerr << sanitized_content << std::endl;
                return std::nullopt;
            }

            std::cerr << "Success" << std::endl;
            j = *parse_raw;
        } else {
            j = *parse_raw;
        }

        return ModInfo::from_json(j, mod_txt_path.parent_path().string(),
                                  mod_txt_path.parent_path().filename().string());
    }

    std::vector<ModInfo> ModScanner::scan_mods() const {
        std::vector<ModInfo> mods;

        std::cout << "Scanning mods directory: " << mods_dir_ << std::endl;

        auto mod_files = find_mod_files();
        std::cout << "Found " << mod_files.size() << " mod.txt files" << std::endl;

        for (const auto &mod_file: mod_files) {
            if (auto mod_info = parse_mod_file(mod_file)) {
                mods.emplace_back(std::move(*mod_info));
            }
        }

        std::cout << "Successfully parsed " << mods.size() << " mods" << std::endl;

        return mods;
    }
}
