import sys

out = sys.argv[1]
games = sys.argv[2:]

game_entries = [f"{game}_game_entry" for game in games]

with open(out, "w") as f:
    game_entries_declarations = "\n".join([f"extern GameEntry {entry};" for entry in game_entries])
    game_entries_with_comma = "\n".join([f"{entry}," for entry in game_entries])
    f.write(f"""#include <menu.hpp>
        extern GameEntry* game_entries_start;
        extern GameEntry* game_entries_end;

        {game_entries_declarations}

        GameEntry game_entries[] = {{
            {game_entries_with_comma}
        }};
        size_t num_game_entries = sizeof(game_entries) / sizeof(*game_entries);

        GameEntry* game_entries_start = game_entries;
        GameEntry* game_entries_end = game_entries_start + num_game_entries;
""")
