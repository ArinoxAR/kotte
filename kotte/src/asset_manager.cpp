
#include "kotte/asset_manager.hpp"

#include <stdexcept>
#include <utility>

namespace kotte
{
    AssetManager::AssetManager(AssetRegistry registry)
        : registry_{ std::move(registry) }
    {}

    AssetManager::~AssetManager()
    {
        for (const auto& [id, texture] : textures_)
        {
            static_cast<void>(id);
            UnloadTexture(texture);
        }
    }

    const Texture2D& AssetManager::texture(AssetId id)
    {
        const auto iterator = textures_.find(id);

        if (iterator != textures_.end())
        {
            return iterator->second;
        }

        const std::string path =
            registry_.path(id).string();

        const Texture2D loaded_texture =
            LoadTexture(path.c_str());

        if (!IsTextureValid(loaded_texture))
        {
            throw std::runtime_error{
                "Failed to load texture: " + path
            };
        }

        const auto [new_iterator, inserted] =
            textures_.emplace(id, loaded_texture);

        static_cast<void>(inserted);

        return new_iterator->second;
    }

    bool AssetManager::reload(AssetId id)
    {
        const std::string path =
            registry_.path(id).string();

        const Texture2D replacement =
            LoadTexture(path.c_str());

        if (!IsTextureValid(replacement))
        {
            return false;
        }

        const auto iterator = textures_.find(id);

        if (iterator != textures_.end())
        {
            UnloadTexture(iterator->second);
            iterator->second = replacement;
        }
        else
        {
            textures_.emplace(id, replacement);
        }

        return true;
    }
}
