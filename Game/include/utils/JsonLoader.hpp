#pragma once

#include "Logger.hpp"

#include <nlohmann/json.hpp>
#include <fstream>

class JsonLoader {
private:
    //singleton
    JsonLoader() = default;
    JsonLoader(const JsonLoader&) = delete;
    JsonLoader& operator=(const JsonLoader&) = delete;

public:
    static JsonLoader& get() {
        static JsonLoader instance;
        return instance;
    }

    static nlohmann::json load(const std::string& path) {
        std::ifstream file(path);
        if (!file.is_open())
            Logger::get().critical("Failed to open " + path);

        nlohmann::json data;
        file >> data;
        return data;
    }

    static void save(const std::string& path, const nlohmann::json& data) {
        std::ofstream file(path);
        file << data.dump(4);
    }
};