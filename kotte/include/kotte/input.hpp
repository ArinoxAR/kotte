#pragma once

#include <array>
#include <filesystem>
#include <vector>

namespace kotte
{
    // These are gameplay actions, not physical keyboard keys.
    enum class GameAction
    {
        move_up,
        move_down,
        move_left,
        move_right,
        place_bomb,
        restart_round,
        quit,
        reload_textures,
        count
    };

    class InputSystem
    {
    public:
        InputSystem();

        // Load key bindings from an external configuration file.
        void load_from_file(const std::filesystem::path& path);

        // Check whether a key assigned to an action is currently held.
        [[nodiscard]] bool is_down(GameAction action) const noexcept;

        // Check whether a key assigned to an action was pressed this frame.
        [[nodiscard]] bool is_pressed(GameAction action) const noexcept;

    private:
        static constexpr std::size_t action_count =
            static_cast<std::size_t>(GameAction::count);

        std::array<std::vector<int>, action_count> bindings_;

        void set_default_bindings();
    };
}
