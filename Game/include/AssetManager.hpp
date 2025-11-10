#pragma once

#include "Logger.hpp"

#include <string>
#include <unordered_map>
#include <SFML/Graphics.hpp>
#include <filesystem>

class AssetManager {
public:
    static AssetManager& get(){
        static AssetManager instance;
        return instance;
    }

    template<typename T>
    std::shared_ptr<T> loadAsset(const std::string& assetName) {
        if (m_assets.contains(assetName)) {
            return std::static_pointer_cast<T>(m_assets[assetName]);
        }

        // Recursive lookup
        std::filesystem::path fullPath = findFile(assetName);
        if (fullPath.empty()) {
            Logger::get().critical("Asset not found anywhere under: " + m_assetRoot.string() + " (searched for: " + assetName + ")");
        }

        // Load based on type
        auto asset = std::make_shared<T>();
        if constexpr (std::is_same_v<T, sf::Texture> || std::is_same_v<T, sf::Font>) {
            if (!asset->loadFromFile(fullPath.string()))
                Logger::get().critical("Failed to load asset: " + fullPath.string());
        }

        // Cache and return handle
        m_assets[assetName] = asset;
        return asset;
    }

private:
    std::filesystem::path m_assetRoot;
    std::unordered_map<std::string, std::shared_ptr<void>> m_assets;

private:
    void initialize(const std::string& assetFolder = "assets") {
        namespace fs = std::filesystem;
        
        fs::path exePath = fs::current_path();
        bool found = false;

        for (size_t depth = 0; depth < 10 && !exePath.empty(); ++depth) {
            fs::path candidate = exePath / assetFolder;
            if (fs::exists(candidate) && fs::is_directory(candidate)) {
                m_assetRoot = candidate;
                found = true;
                break;
            }
            exePath = exePath.parent_path();
        }

        if (!found) {
            Logger::get().critical("Could not locate '" + assetFolder + "' folder after searching up 10 directories from: " + fs::current_path().string());
        }
    }

    std::filesystem::path findFile(const std::string& filename) const {
        namespace fs = std::filesystem;
        const fs::path target = m_assetRoot / filename;
        if (fs::exists(target))
            return target; // Direct match

        for (auto& p : fs::recursive_directory_iterator(m_assetRoot)) {
            if (p.is_regular_file()) {
                // Compare relative paths from root
                if (fs::relative(p.path(), m_assetRoot) == filename)
                    return p.path();
            }
        }
        return {};
    }


    AssetManager(){initialize();};
    ~AssetManager() = default;
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
};
