#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <stdbool.h>

#include "raylib.h"

#include "algorithms.h"
#include "graph.h"
#include "map.h"

#define NAV_MAX_NODES 128
#define NAV_MAX_EDGES 512
#define NAV_MAX_PATH 128
#define NAV_LABEL_LEN 24

typedef struct NavNode {
    float x; /* world pixels (tile center) */
    float y;
    int tile_x;
    int tile_y;
    char label[NAV_LABEL_LEN];
} NavNode;

typedef struct NavGraph {
    graph g;
    NavNode nodes[NAV_MAX_NODES];
    int node_count;
    bool loaded;
    char source[64];
} NavGraph;

typedef struct NavPath {
    int nodes[NAV_MAX_PATH];
    int count;
    int src_node;
    int dst_node;
    bool valid;
    double total_cost;
} NavPath;

typedef struct NavState {
    NavGraph campus;
    NavGraph interior;
    NavPath path;
    int last_target_building;
    algo_stats last_stats;
    bool last_stats_valid;
} NavState;

struct Game;

void nav_state_init(NavState *nav);
void nav_state_free(NavState *nav);

/* Loads a nav graph from a text file (NAV1 format). Returns true on success. */
bool nav_load_graph(NavGraph *ng, const char *path);

/* Largest radius (px) of an agent that walks the nav graphs: the elite (15;
 * every other enemy type is 12). Graphs are generated and tested for it. */
#define NAV_AGENT_RADIUS 15.0f

/*
 * Validates nav edges against a map: a circle of NAV_AGENT_RADIUS must fit at
 * every node and sweep every edge without touching a solid tile.
 * Returns number of invalid edges/nodes found (0 = valid). Prints details.
 */
int nav_validate_edges(const NavGraph *ng, const Map *map);

/* True when a circle of `radius` can move in a straight line from a to b
 * without touching a solid tile (same test as movement: map_is_solid_circle). */
bool nav_segment_clear(const Map *map, Vector2 a, Vector2 b, float radius);

/* Nearest loaded graph node to a world position. Returns -1 if none. */
int nav_find_nearest_node(const NavGraph *ng, Vector2 world_pos);

/* Nearest node that can be reached from world_pos in a straight line by a
 * circle of `radius` (checks the closest few nodes). Falls back to the plain
 * nearest node when none of them is in clear line. Returns -1 if none. */
int nav_find_nearest_clear_node(const NavGraph *ng, const Map *map, Vector2 world_pos, float radius);

/* Node nearest to a campus building door (by outside/approach node label or position). */
int nav_find_building_door_node(const NavGraph *ng, char building_id, const Map *map);

/* Computes shortest path from src node to dst node. Returns true if reachable. */
bool nav_compute_path(const NavGraph *ng, int src, int dst, NavPath *out_path, algo_stats *out_stats);

/* Per-frame update: picks target and computes path when on campus/interior. */
void navigation_update(struct Game *game);

/* Debug draw (F3): graph nodes/edges and current path. Call inside BeginMode2D. */
void navigation_draw_debug(const struct Game *game);

/* HUD guide arrow toward next path waypoint/target. Call in screen space. */
void navigation_draw_hud_arrow(const struct Game *game);

#endif /* NAVIGATION_H */
