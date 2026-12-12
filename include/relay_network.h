#ifndef RELAY_NETWORK_H
#define RELAY_NETWORK_H

/*
 * Relay Network (STAGE 11 integration).
 *
 * After the last mission (M8) is complete, Mission Status offers the Relay
 * Network screen. It runs Prim (from the Central Plaza) and Kruskal on the
 * relay graph (src/data/relay_graph.c), draws both trees side by side over
 * the campus map with their total weights, and shows MATCH / MISMATCH.
 * Activating it (only possible on a MATCH) unlocks the Final Challenge
 * (STAGE 12, final_challenge.c); clearing that is the Victory.
 */

#include <stdbool.h>

#include "algorithms.h"
#include "algo/kruskal.h"

#define RELAY_MAX_NODES 16

typedef struct RelayState {
    bool computed;
    int node_count;

    int prim_parent[RELAY_MAX_NODES];
    int prim_edges;
    long prim_total;
    algo_stats prim_stats;

    edge kruskal_tree[RELAY_MAX_NODES];
    int kruskal_edges;
    long kruskal_total;
    algo_stats kruskal_stats;

    bool match;          /* totals equal and both trees span all relays */
    int shared_edges;    /* edges picked by both algorithms */

    bool activated;      /* relays online: unlocks the final challenge (saved) */
    bool hint_shown;     /* "open the Relay Network" notification shown */
    int selected;        /* 0 = Activate / Start Final Challenge, 1 = Back */
} RelayState;

struct Game;

/* Runs Prim + Kruskal on the relay graph and fills rs (deterministic). */
void relay_network_compute(RelayState *rs);

/* True once the final mission (M8) has been completed. */
bool relay_network_available(const struct Game *game);

/* Scene callbacks (registered in scene.c). */
void relay_network_enter(struct Game *game);
void relay_network_update(struct Game *game, float dt);
void relay_network_draw(struct Game *game);

#endif /* RELAY_NETWORK_H */
