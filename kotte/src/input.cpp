
#include "kotte/input.hpp"

#include <raylib.h>

#include <utility>
#include <cctype>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

namespace kotte
{
    namespace
    {
        [[nodiscard]] std::string trim(std::string_view value)
        {
            const std::size_t first = value.find_first_not_of(" \t\r\n");

            if (first == std::string_view::npos)
            {
                return {};
            }

            const std::size_t last = value.find_last_not_of(" \t\r\n");

            return std::string{ value.substr(first, last - first + 1) };
        }

        [[nodiscard]] std::string to_upper(std::string value)
        {
            for (char& character : value)
            {
                character = static_cast<char>(
                    std::toupper(static_cast<unsigned char>(character)));
            }

            return value;
        }

        [[nodiscard]] GameAction parse_action(const std::string& name)
        {
            static const std::unordered_map<std::string, GameAction> actions
            {
                { "MOVE_UP", GameAction::move_up },
                { "MOVE_DOWN", GameAction::move_down },
                { "MOVE_LEFT", GameAction::move_left },
                { "MOVE_RIGHT", GameAction::move_right },
                { "PLACE_BOMB", GameAction::place_bomb },
                { "RESTART_ROUND", GameAction::restart_round },
                { "QUIT", GameAction::quit },
                { "RELOAD_TEXTURES", GameAction::reload_textures }
            };

            const auto found = actions.find(to_upper(name));

            if (found == actions.end())
            {
                throw std::runtime_error(
                    "Unknown input action: " + name);
            }

            return found->second;
        }

        [[nodiscard]] int parse_key(const std::string& name)
        {
            static const std::unordered_map<std::string, int> keys
            {
                // Letters
                { "A", KEY_A },{ "B", KEY_B },{ "C", KEY_C },
                { "D", KEY_D },{ "E", KEY_E },{ "F", KEY_F },
                { "G", KEY_G },{ "H", KEY_H },{ "I", KEY_I },
                { "J", KEY_J },{ "K", KEY_K },{ "L", KEY_L },
                { "M", KEY_M },{ "N", KEY_N },{ "O", KEY_O },
                { "P", KEY_P },{ "Q", KEY_Q },{ "R", KEY_R },
                { "S", KEY_S },{ "T", KEY_T },{ "U", KEY_U },
                { "V", KEY_V },{ "W", KEY_W },{ "X", KEY_X },
                { "Y", KEY_Y },{ "Z", KEY_Z },

                // Arrow keys
                { "UP", KEY_UP },
                { "DOWN", KEY_DOWN },
                { "LEFT", KEY_LEFT },
                { "RIGHT", KEY_RIGHT },

                // Special keys
                { "SPACE", KEY_SPACE },
                { "ENTER", KEY_ENTER },
                { "ESCAPE", KEY_ESCAPE },
                { "TAB", KEY_TAB },
                { "BACKSPACE", KEY_BACKSPACE },
                { "DELETE", KEY_DELETE },
                { "INSERT", KEY_INSERT },

                // Modifiers
                { "LEFT_SHIFT", KEY_LEFT_SHIFT },
                { "RIGHT_SHIFT", KEY_RIGHT_SHIFT },
                { "LEFT_CONTROL", KEY_LEFT_CONTROL },
                { "RIGHT_CONTROL", KEY_RIGHT_CONTROL },
                { "LEFT_ALT", KEY_LEFT_ALT },
                { "RIGHT_ALT", KEY_RIGHT_ALT },

                // Function keys
                { "F1", KEY_F1 },{ "F2", KEY_F2 },
                { "F3", KEY_F3 },{ "F4", KEY_F4 },
                { "F5", KEY_F5 },{ "F6", KEY_F6 },
                { "F7", KEY_F7 },{ "F8", KEY_F8 },
                { "F9", KEY_F9 },{ "F10", KEY_F10 },
                { "F11", KEY_F11 },{ "F12", KEY_F12 }
            };

            const auto found = keys.find(to_upper(name));

            if (found == keys.end())
            {
                throw std::runtime_error(
                    "Unknown keyboard key: " + name);
            }

            return found->second;
        }
    }

    InputSystem::InputSystem()
    {
        set_default_bindings();
    }

    void InputSystem::set_default_bindings()
    {
        bindings_[static_cast<std::size_t>(GameAction::move_up)] =
        { KEY_W, KEY_UP };

        bindings_[static_cast<std::size_t>(GameAction::move_down)] =
        { KEY_S, KEY_DOWN };

        bindings_[static_cast<std::size_t>(GameAction::move_left)] =
        { KEY_A, KEY_LEFT };

        bindings_[static_cast<std::size_t>(GameAction::move_right)] =
        { KEY_D, KEY_RIGHT };

        bindings_[static_cast<std::size_t>(GameAction::place_bomb)] =
        { KEY_SPACE };

        bindings_[static_cast<std::size_t>(GameAction::restart_round)] =
        { KEY_R };

        bindings_[static_cast<std::size_t>(GameAction::quit)] =
        { KEY_ESCAPE, KEY_Q };

        bindings_[static_cast<std::size_t>(GameAction::reload_textures)] =
        { KEY_F5 };
    }

    void InputSystem::load_from_file(
        const std::filesystem::path& path)
    {
        std::ifstream file{ path };

        if (!file.is_open())
        {
            throw std::runtime_error(
                "Could not open input configuration: " + path.string());
        }

        // Start with the default bindings.
        // Entries in the configuration file replace individual actions.
        set_default_bindings();

        std::string line;
        std::size_t line_number = 0;

        while (std::getline(file, line))
        {
            ++line_number;

            // Ignore comments.
            const std::size_t comment_position = line.find('#');

            if (comment_position != std::string::npos)
            {
                line.erase(comment_position);
            }

            line = trim(line);

            // Ignore empty lines.
            if (line.empty())
            {
                continue;
            }

            const std::size_t separator = line.find('=');

            if (separator == std::string::npos)
            {
                throw std::runtime_error(
                    "Missing '=' in controls.cfg at line "
                    + std::to_string(line_number));
            }

            const std::string action_name =
                trim(std::string_view{ line }.substr(0, separator));

            const std::string key_list =
                trim(std::string_view{ line }.substr(separator + 1));

            if (action_name.empty() || key_list.empty())
            {
                throw std::runtime_error(
                    "Invalid input binding at line "
                    + std::to_string(line_number));
            }

            try
            {
                const GameAction action = parse_action(action_name);

                std::vector<int> keys;

                std::size_t start = 0;

                while (start <= key_list.size())
                {
                    const std::size_t comma = key_list.find(',', start);

                    const std::size_t length =
                        comma == std::string::npos
                        ? key_list.size() - start
                        : comma - start;

                    const std::string key_name =
                        trim(std::string_view{ key_list }.substr(start, length));

                    if (key_name.empty())
                    {
                        throw std::runtime_error(
                            "Empty key in binding");
                    }

                    keys.push_back(parse_key(key_name));

                    if (comma == std::string::npos)
                    {
                        break;
                    }

                    start = comma + 1;
                }

                bindings_[static_cast<std::size_t>(action)] =
                    std::move(keys);
            }
            catch (const std::runtime_error& error)
            {
                throw std::runtime_error(
                    "Controls configuration line "
                    + std::to_string(line_number)
                    + ": " + error.what());
            }
        }

        if (file.bad())
        {
            throw std::runtime_error(
                "Error reading input configuration: " + path.string());
        }
    }

    bool InputSystem::is_down(GameAction action) const noexcept
    {
        const auto& keys =
            bindings_[static_cast<std::size_t>(action)];

        for (const int key : keys)
        {
            if (IsKeyDown(key))
            {
                return true;
            }
        }

        return false;
    }

    bool InputSystem::is_pressed(GameAction action) const noexcept
    {
        const auto& keys =
            bindings_[static_cast<std::size_t>(action)];

        for (const int key : keys)
        {
            if (IsKeyPressed(key))
            {
                return true;
            }
        }

        return false;
    }
}
