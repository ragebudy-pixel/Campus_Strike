#ifndef MINIMAP_H
#define MINIMAP_H

#include <stdbool.h>
#include "raylib.h"

#include "map.h"

struct Game;

/* Tile -> screen transform of a drawn map: screen = o + tile * scale. */
typedef struct MinimapXform {
    float ox;
    float oy;
    float scale; /* pixels per tile */
} MinimapXform;

/* Draws map's tiles fitted (aspect kept, centred) into area. */
MinimapXform minimap_draw_tiles(const Map *m, Rectangle area, bool interior);

/* HUD minimap: current map, buildings/objectives, enemies, player. */
void minimap_draw(const struct Game *game, Rectangle bounds);

#endif /* MINIMAP_H */
