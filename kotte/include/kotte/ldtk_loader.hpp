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
    };

    struct LdtkLevel final
    {
        std::string identifier;

        int width = 0;
        int height = 0;
        int grid_size = 0;

        std::vector<std::uint8_t> walls;
        std::vector<std::uint8_t> crates;

        std::vector<LdtkEntity> entities;
    };

    class LdtkLoader final
    {
    public:
        explicit LdtkLoader(const std::filesystem::path& path);

        [[nodiscard]] const LdtkLevel& get_level(
            const std::string& identifier) const;
        
        [[nodiscard]] TileMap create_tile_map(
            const std::string& identifier) const;

    private:
        std::vector<LdtkLevel> levels_;
    };
}
