#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include <raylib.h>
#include "kotte/tile_map.hpp"

namespace kotte
{
    struct LdtkEntity final
    {
        std::string identifier;
        Vector2 world_position{};
        int tileset_uid = -1;
        Rectangle source_rectangle{};
        bool has_tile = false;
    };

    struct LdtkTile final
    {
        Vector2 world_position{};
        Rectangle source_rectangle{};
        int tileset_uid = -1;
    };

    struct LdtkTileset final
    {
        int uid = -1;
        std::string identifier;
        std::filesystem::path image_path;
        int tile_grid_size = 0;
    };

    struct LdtkLevel final
    {
        std::string identifier;
        std::filesystem::path background_image_path;

        int width = 0;
        int height = 0;
        int grid_size = 0;

        std::vector<std::uint8_t> walls;
        std::vector<std::uint8_t> crates;

        std::vector<LdtkEntity> entities;
        std::vector<LdtkTile> wall_tiles;
        std::vector<LdtkTile> crate_tiles;
    };

    class LdtkLoader final
    {
    public:
        explicit LdtkLoader(const std::filesystem::path& path);

        [[nodiscard]] const LdtkLevel& get_level(
            const std::string& identifier) const;
        
        [[nodiscard]] TileMap create_tile_map(
            const std::string& identifier) const;

        [[nodiscard]] const std::vector<LdtkTileset>& get_tilesets() const noexcept;

    private:
        std::vector<LdtkLevel> levels_;
        std::vector<LdtkTileset> tilesets_;
    };
}
