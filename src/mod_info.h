#pragma once

#include <optional>
#include <string>
#include <vector>

#include <external/json.hpp>

namespace payday2 {
    struct ModInfo {
        std::string name;
        std::string description;
        std::string author;
        std::string version;
        std::string contact;
        std::optional<std::string> updates_url;
        std::vector<std::string> hooks;
        std::string mod_path;

        static std::optional<ModInfo> from_json(const nlohmann::json &j, const std::string &mod_path, const std::string &name_fallback);
    };

    struct UpdateInfo {
        std::string current_version;
        std::optional<std::string> latest_version;
        bool update_available{false};
        std::optional<std::string> error_message;
    };
}
