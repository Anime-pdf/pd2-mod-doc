#include <fstream>
#include <iostream>

#include <external/json.hpp>

int main() {
    std::ifstream mod;

    mod.open("mod.txt");
    if (!mod.is_open())
        return 1;

    using namespace nlohmann;

    json json = json::parse(mod);

    std::cout << json.dump(4);
    return 0;
}