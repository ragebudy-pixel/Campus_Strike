#include "building.h"

#include <stdio.h>
#include <string.h>

#include "config.h"
#include "game.h"

static void set_prompt(Game *game, const char *msg) {
    if (!game) return;
    if (!msg) { game->campus_prompt[0] = '\0'; game->campus_prompt_timer = 0.0f; return; }
    snprintf(game->campus_prompt, sizeof(game->campus_prompt), "%s", msg);
    game->campus_prompt_timer = 2.0f;
}

void buildings_init(BuildingRuntime *states, int max_states, int *out_count) {
    if (!states || max_states <= 0) {
        if (out_count) *out_count = 0;
        return;
    }

    int n = 0;
    for (int i = 0; i < CAMPUS_BUILDING_COUNT && n < max_states; i++) {
        states[n].id = CAMPUS_BUILDINGS[i].id;
        states[n].unlock_mission_id = -1;

        /* Stage 6 default policy: all enterable buildings available for exploration/testing.
         * M has no door and is never enterable. Locked example: none by default, but system supports it. */
        if (CAMPUS_BUILDINGS[i].enterable) {
            states[n].state = BUILDING_AVAILABLE;
        } else {
            states[n].state = BUILDING_LOCKED;
            states[n].unlock_mission_id = 0;
        }

        /* Example locked setup (can be driven by mission data later):
         * keep all enterable available now so Stage 6 "enter/leave all 8" is testable. */
        n++;
    }

    if (out_count) *out_count = n;
}

BuildingRuntime *building_get_runtime(BuildingRuntime *states, int count, char building_id) {
    if (!states) return NULL;
    for (int i = 0; i < count; i++) {
        if (states[i].id == building_id) return &states[i];
    }
    return NULL;
}

const BuildingRuntime *building_get_runtime_const(const BuildingRuntime *states, int count, char building_id) {
    if (!states) return NULL;
    for (int i = 0; i < count; i++) {
        if (states[i].id == building_id) return &states[i];
    }
    return NULL;
}

const char *building_state_name(BuildingState state) {
    switch (state) {
        case BUILDING_LOCKED: return "Locked";
        case BUILDING_AVAILABLE: return "Available";
        case BUILDING_ACTIVE: return "Active";
        case BUILDING_COMPLETED: return "Completed";
        default: return "Unknown";
    }
}

bool building_can_enter(const BuildingRuntime *b, int *out_required_mission) {
    if (out_required_mission) *out_required_mission = -1;
    if (!b) return false;
    if (b->state == BUILDING_LOCKED) {
        if (out_required_mission) *out_required_mission = b->unlock_mission_id;
        return false;
    }
    return true;
}

const DoorDef *building_find_campus_door_by_tile(int tile_x, int tile_y, int *out_door_index) {
    for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
        const DoorDef *d = &CAMPUS_DOORS[i];
        if (tile_x >= d->rect.x0 && tile_x <= d->rect.x1 &&
            tile_y >= d->rect.y0 && tile_y <= d->rect.y1) {
            if (out_door_index) *out_door_index = i;
            return d;
        }
    }
    if (out_door_index) *out_door_index = -1;
    return NULL;
}

const DoorDef *building_find_campus_door_for_building(char building_id, int preferred_face, int *out_door_index) {
    int fallback = -1;
    for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
        const DoorDef *d = &CAMPUS_DOORS[i];
        if (d->building_id != building_id) continue;
        if (fallback < 0) fallback = i;
        if (preferred_face >= 0 && d->face == preferred_face) {
            if (out_door_index) *out_door_index = i;
            return d;
        }
    }
    if (out_door_index) *out_door_index = fallback;
    return (fallback >= 0) ? &CAMPUS_DOORS[fallback] : NULL;
}

static Vector2 campus_door_return_pos(const DoorDef *d) {
    /* Place player one tile outside the door, facing away from building. */
    float cx = ((float)(d->rect.x0 + d->rect.x1) * 0.5f + 0.5f) * (float)TILE;
    float cy = ((float)(d->rect.y0 + d->rect.y1) * 0.5f + 0.5f) * (float)TILE;
    Vector2 pos = {cx, cy};
    switch (d->face) {
        case 0: /* north-facing door: exit to north */ pos.y -= (float)TILE; break;
        case 1: /* east */  pos.x += (float)TILE; break;
        case 2: /* south */ pos.y += (float)TILE; break;
        case 3: /* west */  pos.x -= (float)TILE; break;
        default: pos.y += (float)TILE; break;
    }
    return pos;
}

static void begin_enter_building(Game *game, const DoorDef *door, int door_index) {
    if (!game || !door) return;

    BuildingRuntime *br = building_get_runtime(game->building_states, game->building_state_count, door->building_id);
    int req_mission = -1;
    if (!br) {
        set_prompt(game, "Door unavailable.");
        return;
    }
    if (!building_can_enter(br, &req_mission)) {
        char msg[96];
        if (req_mission >= 0) {
            snprintf(msg, sizeof(msg), "Locked: complete mission %d first", req_mission + 1);
        } else {
            snprintf(msg, sizeof(msg), "Locked: complete mission first");
        }
        set_prompt(game, msg);
        printf("[BUILDING] Blocked entry to %c: %s\n", door->building_id, msg);
        return;
    }

    /* Record return door before loading interior. */
    game->return_door.valid = true;
    game->return_door.building_id = door->building_id;
    game->return_door.door_index = door_index;
    game->return_door.campus_tile_x = door->rect.x0;
    game->return_door.campus_tile_y = door->rect.y0;
    game->return_door.face = door->face;

    game->pending_building_id = door->building_id;

    /* Mark active. */
    if (br->state == BUILDING_AVAILABLE) {
        br->state = BUILDING_ACTIVE;
    }

    printf("[BUILDING] Entering building %c via door index %d at tile (%d,%d) face=%d\n",
           door->building_id, door_index, door->rect.x0, door->rect.y0, door->face);

    game_start_fade_out(game, 0.25f, SCENE_INTERIOR);
    perf_log_transition_begin(game, SCENE_INTERIOR, door->building_id); /* Stage 13 */
}

static void begin_exit_building(Game *game) {
    if (!game) return;

    /* Return to campus. */
    game->pending_building_id = '\0';
    printf("[BUILDING] Exiting building %c to campus door index %d\n",
           game->return_door.building_id, game->return_door.door_index);
    game_start_fade_out(game, 0.25f, SCENE_CAMPUS);
    perf_log_transition_begin(game, SCENE_CAMPUS, game->return_door.building_id); /* Stage 13 */
}

void building_try_interact(Game *game) {
    if (!game || !game->current_map) return;
    if (game->fade_active) return;

    if (IsKeyPressed(KEY_E) == false) return;

    int tx = (int)(game->player.pos.x / (float)TILE);
    int ty = (int)(game->player.pos.y / (float)TILE);
    if (tx < 0) tx = 0;
    if (ty < 0) ty = 0;

    if (game->current_scene == SCENE_CAMPUS) {
        int door_index = -1;
        const DoorDef *door = building_find_campus_door_by_tile(tx, ty, &door_index);
        if (!door) {
            /* Also check small neighborhood for convenience. */
            const int nx[4] = {1,-1,0,0};
            const int ny[4] = {0,0,1,-1};
            for (int i = 0; i < 4 && !door; i++) {
                door = building_find_campus_door_by_tile(tx + nx[i], ty + ny[i], &door_index);
            }
        }
        if (door) {
            /* Building M has no door by data; guard anyway. */
            if (door->building_id == 'M') {
                set_prompt(game, "This building has no entrance.");
                return;
            }
            /* Stage 12: doors are sealed while the final challenge runs. */
            if (final_challenge_in_progress(game)) {
                set_prompt(game, "Doors are sealed during the final challenge.");
                return;
            }
            begin_enter_building(game, door, door_index);
        }
        return;
    }

    if (game->current_scene == SCENE_INTERIOR) {
        /* Exit when standing on X. */
        const Tile *t = map_tile_at_grid(game->current_map, tx, ty);
        if (t && t->type == TILE_PLAZA) {
            /* We used TILE_PLAZA for exit tiles in interior loader. */
            begin_exit_building(game);
        } else {
            /* also allow if the char was X; we mapped X->PLAZA. */
        }
        return;
    }
}

void building_update_return_exit(Game *game) {
    if (!game) return;
    if (game->current_scene != SCENE_CAMPUS) return;
    if (!game->return_door.valid) return;

    /* Place player just outside the return door. */
    int idx = game->return_door.door_index;
    if (idx < 0 || idx >= CAMPUS_DOOR_COUNT) {
        /* fallback by tile/building */
        idx = -1;
        for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
            if (CAMPUS_DOORS[i].building_id == game->return_door.building_id &&
                CAMPUS_DOORS[i].rect.x0 == game->return_door.campus_tile_x &&
                CAMPUS_DOORS[i].rect.y0 == game->return_door.campus_tile_y) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0) return;

    const DoorDef *door = &CAMPUS_DOORS[idx];
    Vector2 pos = campus_door_return_pos(door);
    game->player.pos = pos;
    game->player.vel = (Vector2){0.0f, 0.0f};

    /* Make sure spawn is valid on campus; if not, nudge toward map center. */
    if (game->current_map && map_is_solid_circle(game->current_map, game->player.pos, game->player.radius)) {
        /* small nudge */
        game->player.pos.x += (float)TILE;
        if (map_is_solid_circle(game->current_map, game->player.pos, game->player.radius)) {
            game->player.pos.x -= 2.0f * (float)TILE;
        }
    }

    game->camera.target = game->player.pos;
    printf("[BUILDING] Returned to campus at door index %d building %c -> (%.1f,%.1f)\n",
           idx, door->building_id, game->player.pos.x, game->player.pos.y);

    /* Consume return marker so normal campus entry doesn't teleport. */
    game->return_door.valid = false;
}
