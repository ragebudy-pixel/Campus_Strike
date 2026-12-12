#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "game.h"

/* Resets player stats and places the player using the configured spawn mode.
 * Builds the map reachability cache from the chosen spawn tile.
 * Logs the chosen spawn tile to stdout. */
void player_spawn(Game *game);

/* Updates movement, sprint/stamina, facing, collision/slide, and timers. */
void player_update(Game *game, float dt);

/* Draws the player placeholder (dark-green circle with direction notch). */
void player_draw(const Game *game);

#endif /* PLAYER_H */
