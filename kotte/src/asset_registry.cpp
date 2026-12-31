#include "kotte/asset_registry.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace kotte
{
    std::string_view to_string(AssetId id) noexcept
    {
        switch (id)
        {
        case AssetId::floor:
            return "floor";

        case AssetId::wall:
            return "wall";

        case AssetId::crate:
            return "crate";

        case AssetId::player:
            return "player";

        case AssetId::enemy:
            return "enemy";

        case AssetId::pickup:
            return "pickup";

        case AssetId::bomb:
            return "bomb";

        case AssetId::explosion:
            return "explosion";
        }

        return "unknown";
    }

    void AssetRegistry::add(
        AssetId id,
        const std::filesystem::path& path)
    {
        if (path.empty())
        {
            throw std::runtime_error{
                "Cannot register an asset with an empty path."
            };
        }

        paths_.insert_or_assign(id, path);
    }

    const std::filesystem::path& AssetRegistry::path(
        AssetId id) const
    {
        const auto iterator = paths_.find(id);

        if (iterator == paths_.end())
        {
            throw std::runtime_error{
                "Asset not registered: " +
                std::string{ to_string(id) }
            };
        }

        return iterator->second;
    }

    AssetRegistry AssetRegistry::from_ldtk(
        const LdtkLoader& loader)
    {
        AssetRegistry registry;

        // Register the floor background from the first level.
        const LdtkLevel& level =
            loader.get_level("level_01");

        registry.add(
            AssetId::floor,
            level.background_image_path
        );

        // Register textures from LDtk tileset definitions.
        for (const LdtkTileset& tileset : loader.get_tilesets())
        {
            if (tileset.identifier == "wall")
            {
                registry.add(AssetId::wall, tileset.image_path);
            }
            else if (tileset.identifier == "crate")
            {
                registry.add(AssetId::crate, tileset.image_path);
            }
            else if (tileset.identifier == "player")
            {
                registry.add(AssetId::player, tileset.image_path);
            }
            else if (tileset.identifier == "enemy")
            {
                registry.add(AssetId::enemy, tileset.image_path);
            }
            else if (tileset.identifier == "pickup")
            {
                registry.add(AssetId::pickup, tileset.image_path);
            }
            else if (tileset.identifier == "bomb")
            {
                registry.add(AssetId::bomb, tileset.image_path);
            }
            else if (tileset.identifier == "explosion")
            {
                registry.add(AssetId::explosion, tileset.image_path);
            }
        }

        // Verify that all required assets were registered.
        for (const AssetId id : {
            AssetId::floor,
                AssetId::wall,
                AssetId::crate,
                AssetId::player,
                AssetId::enemy,
                AssetId::pickup,
                AssetId::bomb,
                AssetId::explosion
        })
        {
            static_cast<void>(registry.path(id));
        }

        return registry;
    }
}
