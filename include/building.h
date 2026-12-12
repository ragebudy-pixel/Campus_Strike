#ifndef BUILDING_H
#define BUILDING_H

#include <stdbool.h>

#include "raylib.h"

#include "campus_layout.h"
#include "map.h"

#define MAX_BUILDING_STATES 16
#define MAX_ROOM_LABELS 16
#define MAX_ROOM_NAME 48

typedef enum BuildingState {
    BUILDING_LOCKED = 0,
    BUILDING_AVAILABLE,
    BUILDING_ACTIVE,
    BUILDING_COMPLETED
} BuildingState;

typedef struct BuildingRuntime {
    char id;
    BuildingState state;
    int unlock_mission_id; /* mission that must be completed to unlock; -1 = none */
} BuildingRuntime;

typedef struct RoomLabel {
    char name[MAX_ROOM_NAME];
    int tile_x;
    int tile_y;
} RoomLabel;

typedef struct InteriorDef {
    char building_id;
    const char *name;
    const char *map_path; /* assets/maps/interiors/<ID>.txt */
    const RoomLabel *labels;
    int label_count;
} InteriorDef;

typedef struct ReturnDoor {
    bool valid;
    char building_id;
    int door_index;      /* index into CAMPUS_DOORS */
    int campus_tile_x;   /* door trigger tile (campus) */
    int campus_tile_y;
    int face;            /* 0=N,1=E,2=S,3=W */
} ReturnDoor;

struct Game;

/* Building state table */
void buildings_init(BuildingRuntime *states, int max_states, int *out_count);
BuildingRuntime *building_get_runtime(BuildingRuntime *states, int count, char building_id);
const BuildingRuntime *building_get_runtime_const(const BuildingRuntime *states, int count, char building_id);
const char *building_state_name(BuildingState state);
bool building_can_enter(const BuildingRuntime *b, int *out_required_mission);

/* Interior defs / lookup */
const InteriorDef *interior_def_get(char building_id);
const InteriorDef *interior_def_all(int *out_count);

/* Door / transition helpers */
const DoorDef *building_find_campus_door_by_tile(int tile_x, int tile_y, int *out_door_index);
const DoorDef *building_find_campus_door_for_building(char building_id, int preferred_face, int *out_door_index);
void building_try_interact(struct Game *game);
void building_update_return_exit(struct Game *game);

/* Interior map */
bool interior_load_for_building(struct Game *game, char building_id);
void interior_draw_labels(const InteriorDef *def, Camera2D camera);
void interior_draw_minimap(const Map *map, const struct Game *game);

#endif /* BUILDING_H */
