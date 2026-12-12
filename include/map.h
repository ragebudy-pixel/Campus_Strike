#ifndef MAP_H
#define MAP_H

#include <stdbool.h>
#include <stdint.h>

#include "raylib.h"

#include "config.h"

#define MAP_MAX_W 128
#define MAP_MAX_H 96
#define MAP_MAX_TILES (MAP_MAX_W * MAP_MAX_H)

typedef enum TileType {
    TILE_GRASS = 0,
    TILE_ROAD,
    TILE_CONCRETE,
    TILE_PLAZA,
    TILE_PLAZA_STEP,
    TILE_SAND,
    TILE_BUILDING,
    TILE_HEDGE,
    TILE_TREE_TRUNK,
    TILE_BENCH,
    TILE_BUS,
    TILE_CAR,
    TILE_DOOR_TRIGGER,
    TILE_WATER,
    TILE_TYPE_COUNT
} TileType;

typedef struct Tile {
    uint8_t type;          /* TileType */
    bool solid;
    bool blocks_bullets;
    bool no_spawn;
    uint8_t absorb_chance; /* 0-100: chance bullet is absorbed when passing */
    float speed_factor;    /* movement multiplier */
} Tile;

typedef struct Map {
    int width_tiles;
    int height_tiles;
    int width_px;
    int height_px;
    const char *name;
    Tile tiles[MAP_MAX_TILES];
    uint8_t reachable[MAP_MAX_TILES];
    bool reachable_valid;
    int reachable_origin_x;
    int reachable_origin_y;
} Map;

typedef struct MapRayHit {
    bool hit;
    int tile_x;
    int tile_y;
    Vector2 point;
    float distance;
} MapRayHit;

/* Generic map operations */
void map_init(Map *map, int width_tiles, int height_tiles, const char *name);
void map_clear(Map *map, TileType fill_type);

bool map_in_bounds(const Map *map, int tx, int ty);
int map_index(const Map *map, int tx, int ty);

Tile map_tile_at(const Map *map, Vector2 pos);
const Tile *map_tile_at_grid(const Map *map, int tx, int ty);
void map_set_tile(Map *map, int tx, int ty, Tile tile);

bool map_is_solid_tile(const Map *map, int tx, int ty);
bool map_is_solid_circle(const Map *map, Vector2 pos, float radius);
bool map_raycast(const Map *map, Vector2 a, Vector2 b, MapRayHit *out_hit);

Tile map_make_tile(TileType type);

/* Reachability + spawn validation (A6.3) */
void map_build_reachability(Map *map, int origin_tx, int origin_ty);
bool map_is_reachable(const Map *map, int tx, int ty);
bool spawn_validate(const Map *map, Vector2 pos, float radius, Vector2 player_pos,
                    float min_dist_from_player_tiles, bool require_reachability);

/* Drawing */
void map_draw(const Map *map, Camera2D camera, bool show_tile_grid);

/* Campus builder / overlays */
void campus_map_build(Map *map);
void campus_map_draw_overlays(const Map *map, Camera2D camera);
void campus_map_draw_canopies(const Map *map, Camera2D camera);

#endif /* MAP_H */
