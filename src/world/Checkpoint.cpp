#include "world/Checkpoint.h"

#include <filesystem>
#include <fstream>

namespace checkpoint {

int load(const std::string& path) {
    std::ifstream file(path);
    int sector = 0;
    if (!(file >> sector) || sector < 0) {
        return 0;
    }
    return sector;
}

void save(const std::string& path, int sector) {
    std::error_code error;   // wersja bez wyjątków: przy błędzie po prostu nie zapiszemy
    std::filesystem::create_directories(std::filesystem::path(path).parent_path(), error);

    std::ofstream file(path, std::ios::trunc);
    if (file) {
        file << sector << '\n';
    }
}

}  // namespace checkpoint
