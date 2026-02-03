/*
 *  C++ port of JSON4Lua 1.0.0
 *
 *  JSON4Lua by Craig Mason-Jones
 */
#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <variant>
#include <expected>
#include <charconv>
#include <format>

namespace json {
    struct Value;
    using Object = std::map<std::string, Value>;
    using Array = std::vector<Value>;

    struct Value {
        std::variant<std::monostate, bool, double, std::string, Array, Object> data;
    };

    enum class Error {
        UnexpectedToken,
        UnterminatedString,
        UnterminatedArray,
        UnterminatedObject,
        InvalidNumber,
        InvalidConstant,
        UnexpectedEndOfInput
    };

    class Parser {
    public:
        explicit Parser(std::string_view input) : source(input) {
        }

        std::expected<Value, Error> parse() {
            skip_whitespace_and_comments();
            if (source.empty()) return std::unexpected(Error::UnexpectedEndOfInput);

            char cur = source[0];
            if (cur == '{') return parse_object();
            if (cur == '[') return parse_array();
            if (cur == '"' || cur == '\'') return parse_string();
            if (std::isdigit(cur) || cur == '-' || cur == '+') return parse_number();

            return parse_constant();
        }

    private:
        std::string_view source;

        void skip_whitespace_and_comments() {
            while (!source.empty()) {
                if (std::isspace(source[0])) {
                    source.remove_prefix(1);
                    continue;
                }
                if (source.starts_with("//")) {
                    if (auto pos = source.find('\n'); pos != std::string_view::npos)
                        source.remove_prefix(pos + 1);
                    else
                        source = {};
                    continue;
                }
                if (source.starts_with("/*")) {
                    if (auto pos = source.find("*/"); pos != std::string_view::npos)
                        source.remove_prefix(pos + 2);
                    else
                        source = {};
                    continue;
                }
                break;
            }
        }

        std::expected<Value, Error> parse_string() {
            char quote = source[0];
            source.remove_prefix(1);
            std::string result;

            while (!source.empty() && source[0] != quote) {
                result += source[0];
                source.remove_prefix(1);
            }

            if (source.empty()) return std::unexpected(Error::UnterminatedString);
            source.remove_prefix(1);
            return Value{std::move(result)};
        }

        std::expected<Value, Error> parse_number() {
            double val;
            auto [ptr, ec] = std::from_chars(source.data(), source.data() + source.size(), val);
            if (ec != std::errc{}) return std::unexpected(Error::InvalidNumber);

            source.remove_prefix(ptr - source.data());
            return Value{val};
        }

        std::expected<Value, Error> parse_array() {
            source.remove_prefix(1);
            Array arr;

            while (true) {
                skip_whitespace_and_comments();
                if (source.empty()) return std::unexpected(Error::UnterminatedArray);
                if (source[0] == ']') {
                    source.remove_prefix(1);
                    return Value{std::move(arr)};
                }

                auto item = parse();
                if (!item) return item;
                arr.push_back(std::move(*item));

                skip_whitespace_and_comments();
                if (!source.empty() && source[0] == ',') {
                    source.remove_prefix(1);
                }
            }
        }

        std::expected<Value, Error> parse_object() {
            source.remove_prefix(1);
            Object obj;

            while (true) {
                skip_whitespace_and_comments();
                if (source.empty()) return std::unexpected(Error::UnterminatedObject);
                if (source[0] == '}') {
                    source.remove_prefix(1);
                    return Value{std::move(obj)};
                }

                auto key_res = parse_string();
                if (!key_res) return std::unexpected(Error::UnexpectedToken);
                auto key = std::get<std::string>(key_res->data);

                skip_whitespace_and_comments();
                if (source.empty() || source[0] != ':') return std::unexpected(Error::UnexpectedToken);
                source.remove_prefix(1);

                auto val_res = parse();
                if (!val_res) return val_res;
                obj[std::move(key)] = std::move(*val_res);

                skip_whitespace_and_comments();
                if (!source.empty() && source[0] == ',') {
                    source.remove_prefix(1);
                }
            }
        }

        std::expected<Value, Error> parse_constant() {
            if (source.starts_with("true")) {
                source.remove_prefix(4);
                return Value{true};
            }
            if (source.starts_with("false")) {
                source.remove_prefix(5);
                return Value{false};
            }
            if (source.starts_with("null")) {
                source.remove_prefix(4);
                return Value{std::monostate{}};
            }
            return std::unexpected(Error::InvalidConstant);
        }
    };

    inline std::string encode(const Value &v) {
        return std::visit([](auto &&arg) -> std::string {
            using T = std::decay_t<decltype(arg)>;
            if constexpr (std::is_same_v<T, std::monostate>) return "null";
            else if constexpr (std::is_same_v<T, bool>) return arg ? "true" : "false";
            else if constexpr (std::is_same_v<T, double>) return std::to_string(arg);
            else if constexpr (std::is_same_v<T, std::string>) return std::format("\"{}\"", arg);
            else if constexpr (std::is_same_v<T, Array>) {
                std::string s = "[";
                for (size_t i = 0; i < arg.size(); ++i) {
                    s += encode(arg[i]) + (i == arg.size() - 1 ? "" : ",");
                }
                return s + "]";
            } else if constexpr (std::is_same_v<T, Object>) {
                std::string s = "{";
                for (auto it = arg.begin(); it != arg.end(); ++it) {
                    s += std::format("\"{}\":{}", it->first, encode(it->second));
                    if (std::next(it) != arg.end()) s += ",";
                }
                return s + "}";
            }
            return "";
        }, v.data);
    }
} // namespace json
