#pragma once

#include <cctype>
#include <string>
#include <string_view>

inline std::string ltrim(std::string_view s) {
    s.remove_prefix(std::distance(s.cbegin(), std::ranges::find_if(std::as_const(s),
                                                                   [](int c) { return !std::isspace(c); })));

    return std::string(s);
}

inline std::string rtrim(std::string_view s) {
    s.remove_suffix(std::distance(s.crbegin(), std::ranges::find_if(s.crbegin(), s.crend(),
                                                                    [](int c) { return !std::isspace(c); })));

    return std::string(s);
}

inline std::string trim(std::string_view s) {
    return ltrim(rtrim(s));
}
