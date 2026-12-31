#pragma once
#include <unordered_map>
#include <raylib.h>

#include "kotte/asset_registry.hpp"

namespace kotte
{
    class AssetManager final
    {
    public:
        explicit AssetManager(AssetRegistry registry);

        ~AssetManager();

        AssetManager(const AssetManager&) = delete;
        AssetManager& operator=(const AssetManager&) = delete;

        [[nodiscard]] const Texture2D& texture(AssetId id);
        [[nodiscard]] bool reload(AssetId id);

    private:
        AssetRegistry registry_;

        std::unordered_map<AssetId, Texture2D> textures_;
    };
}

