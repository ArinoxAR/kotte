#include "kotte/ldtk_loader.hpp"
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "../../vendor/nlohmann/json.hpp"

namespace kotte
{
    using json = nlohmann::json;

    LdtkLoader::LdtkLoader(const std::filesystem::path& path)
    {
        std::ifstream file{ path };

        if (!file.is_open())
        {
            throw std::runtime_error{
                "Could not open LDtk file: " + path.string()
            };
        }

        json document;
        file >> document;

        const auto& level_data = document.at("levels");

        for (const auto& source_level : level_data)
        {
            LdtkLevel level;

            level.identifier = source_level.at("identifier").get<std::string>();

            const auto& layer_instances =
                source_level.at("layerInstances");

            for (const auto& layer : layer_instances)
            {
                const std::string layer_name =
                    layer.at("__identifier").get<std::string>();

                const int width =
                    layer.at("__cWid").get<int>();

                const int height =
                    layer.at("__cHei").get<int>();

                const int grid_size =
                    layer.at("__gridSize").get<int>();

                if (layer_name == "walls" || layer_name == "crates")
                {
                    level.width = width;
                    level.height = height;
                    level.grid_size = grid_size;

                    const auto& csv = layer.at("intGridCsv");

                    std::vector<std::uint8_t> cells;
                    cells.reserve(csv.size());

                    for (const auto& value : csv)
                    {
                        cells.push_back(
                            value.get<std::uint8_t>()
                        );
                    }

                    if (layer_name == "walls")
                    {
                        level.walls = std::move(cells);
                    }
                    else
                    {
                        level.crates = std::move(cells);
                    }
                }

                if (layer_name == "entities")
                {
                    const auto& instances =
                        layer.at("entityInstances");

                    for (const auto& instance : instances)
                    {
                        LdtkEntity entity;

                        entity.identifier =
                            instance.at("__identifier").get<std::string>();

                        const auto& position = instance.at("px");

                        const float x = position.at(0).get<float>();
                        const float y = position.at(1).get<float>();

                        const float entity_width =
                            instance.at("width").get<float>();

                        const float entity_height =
                            instance.at("height").get<float>();

                        entity.world_position = {
                            x + entity_width / 2.0f,
                            y + entity_height / 2.0f
                        };

                        level.entities.push_back(std::move(entity));
                    }
                }
            }

            const std::size_t expected_cells =
                static_cast<std::size_t>(level.width) *
                static_cast<std::size_t>(level.height);

            if (level.width <= 0 ||
                level.height <= 0 ||
                level.grid_size <= 0 ||
                level.walls.size() != expected_cells ||
                level.crates.size() != expected_cells)
            {
                throw std::runtime_error{
                    "Invalid or incomplete LDtk level: " +
                    level.identifier
                };
            }

            levels_.push_back(std::move(level));
        }

        if (levels_.empty())
        {
            throw std::runtime_error{
                "The LDtk project contains no levels."
            };
        }
    }

    const LdtkLevel& LdtkLoader::get_level(
        const std::string& identifier) const
    {
        for (const LdtkLevel& level : levels_)
        {
            if (level.identifier == identifier)
            {
                return level;
            }
        }

        throw std::runtime_error{
            "Could not find LDtk level: " + identifier
        };
    }

    TileMap LdtkLoader::create_tile_map(
        const std::string& identifier) const
    {
        const LdtkLevel& level = get_level(identifier);

        TileMap map{ level.width, level.height };

        for (int y = 0; y < level.height; ++y)
        {
            for (int x = 0; x < level.width; ++x)
            {
                const std::size_t index =
                    static_cast<std::size_t>(y) *
                    static_cast<std::size_t>(level.width) +
                    static_cast<std::size_t>(x);

                map.at(x, y).type =
                    level.walls[index] == 1
                    ? TileType::wall
                    : TileType::floor;
            }
        }

        return map;
    }
}
