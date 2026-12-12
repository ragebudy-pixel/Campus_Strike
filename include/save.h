#ifndef SAVE_H
#define SAVE_H

#include <stdbool.h>

struct Game;

#define SAVE_FILE_PATH "savegame.dat"
#define SAVE_FILE_MAGIC "OCS1"
#define SAVE_FILE_VERSION 4 /* v2: + mission stats, relay state. v3: + final challenge. v4: + open campus flag. v1-v3 still load. */

bool save_game(const struct Game *game, const char *path);
bool load_game(struct Game *game, const char *path);
bool save_exists(const char *path);

#endif /* SAVE_H */
