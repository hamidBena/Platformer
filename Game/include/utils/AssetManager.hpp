#pragma once

#include "Logger.hpp"
#include "UUID.hpp"

#include <string>
#include <unordered_map>
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <memory>
#include <typeindex>

class AssetManager {
public:
    static AssetManager& get(){
        static AssetManager instance;
        return instance;
    }

    template<typename T>
    core::UUID loadAsset(const std::string& assetName) {
        if (m_nameToUUID.contains(assetName)) {
            return m_nameToUUID[assetName];
        }

        std::filesystem::path fullPath = findFile(assetName);
        if (fullPath.empty()) {
            Logger::get().critical("Asset not found: " + assetName);
        }

        auto asset = std::make_shared<T>();
        core::UUID id;

        if constexpr (std::is_same_v<T, sf::Texture> || std::is_same_v<T, sf::Font>){
            if (!asset->loadFromFile(fullPath.string()))
                Logger::get().critical("Failed to load: " + fullPath.string());
        }

        m_assets[id] = { asset, typeid(T) };
        m_nameToUUID[assetName] = id;

        return id;
    }

    template<typename T>
    std::shared_ptr<T> get(core::UUID id) {
        auto it = m_assets.find(id);
        if (it == m_assets.end())
            return nullptr;
        // Type check
        if (it->second.type != typeid(T)) {
            Logger::get().error("Type mismatch for asset UUID!");
            return nullptr;
        }
        return std::static_pointer_cast<T>(it->second.ptr);
    }

private:
    struct AssetEntry {
        std::shared_ptr<void> ptr;
        std::type_index type;
        
        AssetEntry() : ptr(nullptr), type(typeid(void)) {}
        AssetEntry(std::shared_ptr<void> p, const std::type_index& t) : ptr(std::move(p)), type(t) {}
    };

    AssetManager() { initialize(); }
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
    ~AssetManager() = default;

private:
    std::filesystem::path m_assetRoot;

    std::unordered_map<std::string, core::UUID> m_nameToUUID; // "texture.png" → UUID
    std::unordered_map<core::UUID, AssetEntry> m_assets;       // UUID → type-erased asset

    // Locate asset root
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
            Logger::get().critical("Could not locate asset folder!");
        }
    }

    std::filesystem::path findFile(const std::string& filename) const {
        namespace fs = std::filesystem;
        const fs::path target = m_assetRoot / filename;

        if (fs::exists(target))
            return target;

        for (auto& p : fs::recursive_directory_iterator(m_assetRoot)) {
            if (p.is_regular_file()) {
                if (fs::relative(p.path(), m_assetRoot) == filename)
                    return p.path();
            }
        }
        return {};
    }
};
