#pragma once

#include <cstdint>
#include <filesystem>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "kotte/ldtk_loader.hpp"

namespace kotte
{
    enum class AssetId : std::uint8_t
    {
        floor,
        wall,
        crate,
        player,
        enemy,
        pickup,
        bomb,
        explosion
    };

    [[nodiscard]] std::string_view to_string(
        AssetId id) noexcept;

    class AssetRegistry final
    {
    public:

        [[nodiscard]] static AssetRegistry from_ldtk(
            const LdtkLoader& loader);

        void add(
            AssetId id,
            const std::filesystem::path& path);

        [[nodiscard]] const std::filesystem::path& path(
            AssetId id) const;

    private:
        std::unordered_map<
            AssetId,
            std::filesystem::path> paths_;
    };
}
