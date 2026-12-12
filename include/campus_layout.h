#ifndef CAMPUS_LAYOUT_H
#define CAMPUS_LAYOUT_H

#include <stdbool.h>
#include <stdint.h>

#include "map.h"

typedef struct RectI {
    int x0;
    int y0;
    int x1;
    int y1; /* inclusive */
} RectI;

typedef struct ZoneDef {
    const char *name;
    RectI rect;
    TileType fill;
    float speed_factor;
    bool no_spawn;
} ZoneDef;

typedef struct BuildingDef {
    char id;
    const char *name;
    RectI footprint; /* inclusive */
    bool enterable;
    int chamfer_ne;
    int chamfer_nw;
    int chamfer_se;
    int chamfer_sw;
} BuildingDef;

typedef struct DoorDef {
    char building_id;
    RectI rect; /* trigger tiles (inclusive) */
    int face;   /* 0=N,1=E,2=S,3=W */
} DoorDef;

typedef struct PropDef {
    const char *name;
    RectI rect;
    TileType type;
    bool solid;
    bool blocks_bullets;
    uint8_t absorb_chance;
    bool no_spawn;
} PropDef;

typedef struct SpawnPointDef {
    int tx;
    int ty;
    const char *label;
} SpawnPointDef;

typedef struct TreeDef {
    int tx;
    int ty;
} TreeDef;

/* Zone/building/door/prop tables (single source of truth). */
extern const ZoneDef CAMPUS_ZONES[];
extern const int CAMPUS_ZONE_COUNT;

extern const BuildingDef CAMPUS_BUILDINGS[];
extern const int CAMPUS_BUILDING_COUNT;

extern const DoorDef CAMPUS_DOORS[];
extern const int CAMPUS_DOOR_COUNT;

extern const PropDef CAMPUS_PROPS[];
extern const int CAMPUS_PROP_COUNT;

extern const SpawnPointDef CAMPUS_SPAWN_POINTS[];
extern const int CAMPUS_SPAWN_POINT_COUNT;

extern const TreeDef CAMPUS_TREES[];
extern const int CAMPUS_TREE_COUNT;

#endif /* CAMPUS_LAYOUT_H */
