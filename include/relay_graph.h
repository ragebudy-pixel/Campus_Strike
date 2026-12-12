#ifndef RELAY_GRAPH_H
#define RELAY_GRAPH_H

/*
 * Relay Network graph (STAGE 11 data). Plain C, no raylib, so tests can use it.
 *
 * One relay per campus building plus the Central Plaza, Main Gate and the
 * South-West Lawn. Edges are the cable runs that can be laid; the weight is
 * the straight-line distance between relays in tiles, rounded. Many runs have
 * equal length, so Prim and Kruskal may pick different trees - but the total
 * weight of every minimum spanning tree is the same (231).
 */

#include "algo/kruskal.h" /* edge */

typedef struct RelayNode {
    char id;          /* building letter, or P/X/W for plaza/gate/lawn */
    const char *name;
    int tx;           /* campus tile coordinates (draw position) */
    int ty;
} RelayNode;

#define RELAY_ROOT 0                 /* Prim grows the tree from the Central Plaza */
#define RELAY_EXPECTED_MST_TOTAL 231 /* checked independently (O(V^2) Prim) */

extern const RelayNode RELAY_NODES[];
extern const int RELAY_NODE_COUNT;
extern const edge RELAY_EDGES[];
extern const int RELAY_EDGE_COUNT;

#endif /* RELAY_GRAPH_H */
