#include "mod_info.h"

#include <iostream>

#include "utils/string.h"

namespace payday2 {
    std::optional<ModInfo> ModInfo::from_json(const nlohmann::json &j, const std::string &mod_path, const std::string &name_fallback) {
        try {
            ModInfo info;
            info.mod_path = mod_path;

            info.name = trim(j.value("name", name_fallback));
            info.description = trim(j.value("description", ""));
            info.author = trim(j.value("author", ""));
            info.version = trim(j.value("version", ""));
            info.contact = trim(j.value("contact", ""));

            if (j.contains("updates")) {
                const auto& updates = j["updates"];
                if (updates.is_array() && !updates.empty()) {
                    auto first_update = updates[0];
                    if (first_update.contains("identifier")) {
                        info.updates_url = first_update["identifier"].get<std::string>();
                    }
                }
            }

            if (j.contains("hooks")) {
                auto hooks = j["hooks"];
                if (hooks.is_array()) {
                    for (const auto &hook: hooks) {
                        if (hook.contains("hook_id")) {
                            info.hooks.emplace_back(hook["hook_id"].get<std::string>());
                        }
                    }
                }
            }

            return info;
        } catch (const nlohmann::json::exception &e) {
            std::cerr << "JSON parsing error in " << mod_path << ": " << e.what() << std::endl;
            std::cerr << j.dump(2) << "\n\n\n";
            return std::nullopt;
        }
    }
}
