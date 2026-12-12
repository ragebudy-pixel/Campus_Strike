#ifndef FINAL_CHALLENGE_H
#define FINAL_CHALLENGE_H

/*
 * STAGE 12 - Final Challenge.
 *
 * Unlock (both must hold):
 *   1. all 8 main missions completed, and
 *   2. the Relay Network is online: Prim and Kruskal MST totals MATCH and the
 *      player activated it (Stage 11).
 * Started from the Relay Network screen ("Start Final Challenge").
 *
 * Arena: central plaza + covered cross-corridor + the area around building M.
 * The player cannot leave it, building doors are sealed, and no other actors
 * are present (campus hostiles and plaza test dummies are removed).
 * 10 elites arrive in waves 3-3-4 from M and the road gates. Elites throw
 * grenades with a ground telegraph (a filling red circle) before they burst.
 * Supply point: 2 ammo crates + 1 medkit, restocked every 45 s.
 * All 10 elites dead -> Victory (run written to the leaderboard).
 * Death -> Game Over offers "Retry Final Challenge": wave 1 again, upgrades kept.
 *
 * Data (arena, spawn points, waves, supply) lives in missions_data.c.
 */

#include <stdbool.h>

#include "raylib.h"

#include "config.h"

#define FINALE_MAX_AREAS 4
#define FINALE_MAX_SPAWNS 8
#define FINALE_MAX_WAVES 4
#define FINALE_MAX_PICKUPS 4
#define FINALE_MAX_GRENADES 8
#define FINALE_FLOW_TILES (CAMPUS_W_TILES * CAMPUS_H_TILES)
#define FINALE_FLOW_UNREACHED 0xFFFFu

typedef struct FinaleArea {
    const char *name;
    int x0, y0, x1, y1; /* tile rect, inclusive */
} FinaleArea;

typedef struct FinaleSpawnPoint {
    const char *name;
    int tx, ty;
} FinaleSpawnPoint;

typedef enum FinalePickupKind {
    FINALE_PICKUP_AMMO = 0,
    FINALE_PICKUP_MEDKIT
} FinalePickupKind;

typedef struct FinalePickupDef {
    FinalePickupKind kind;
    int dx, dy; /* px offset from the supply point centre */
} FinalePickupDef;

typedef struct FinaleDef {
    const char *name;
    const char *description;
    FinaleArea areas[FINALE_MAX_AREAS];
    int area_count;
    FinaleSpawnPoint spawns[FINALE_MAX_SPAWNS];
    int spawn_count;
    int wave_sizes[FINALE_MAX_WAVES];
    int wave_count;
    int start_tx, start_ty;       /* player start (plaza centre) */
    int supply_tx, supply_ty;     /* supply point */
    FinalePickupDef pickups[FINALE_MAX_PICKUPS];
    int pickup_count;
    float supply_interval_s;      /* restock period */
    float medkit_heal;            /* HP restored */
    float ammo_crate_fraction;    /* of reserve_max, every unlocked weapon */
    float first_wave_delay_s;
    float wave_delay_s;           /* pause between waves */
    float spawn_interval_s;       /* between elites inside a wave */
    float min_spawn_dist_px;      /* never spawn on top of the player */
    int reward_credits;
} FinaleDef;

typedef enum FinalePhase {
    FINALE_IDLE = 0,
    FINALE_INTERMISSION,  /* countdown to the next wave */
    FINALE_SPAWNING,      /* elites of the wave are arriving */
    FINALE_FIGHT,         /* all of the wave is in; kill them */
    FINALE_FAILED,        /* player down: waiting for retry */
    FINALE_CLEARED
} FinalePhase;

typedef struct FinalePickup {
    bool active;
    FinalePickupKind kind;
    Vector2 pos;
} FinalePickup;

typedef struct FinaleGrenade {
    bool active;
    Vector2 from;       /* thrower position */
    Vector2 target;     /* landing point (telegraphed) */
    float timer;        /* seconds since thrown */
    float fuse;         /* bursts at timer >= fuse */
    float radius;
    float damage;
    float flash;        /* >0: drawing the burst */
} FinaleGrenade;

typedef struct FinaleState {
    bool active;          /* arena running (also true while FAILED) */
    bool completed;       /* cleared once (saved) */
    bool hint_shown;
    FinalePhase phase;
    int wave;             /* 0-based current wave */
    int wave_spawned;     /* elites spawned in the current wave */
    int spawn_cursor;     /* round-robin over spawn points */
    int kills;            /* elites killed in this attempt */
    int attempts;
    float phase_timer;    /* countdown (intermission) / spawn interval */
    float supply_timer;   /* seconds until restock */
    float elapsed;        /* time in this attempt */
    int start_shots, start_hits, start_kills;
    FinalePickup pickups[FINALE_MAX_PICKUPS];
    FinaleGrenade grenades[FINALE_MAX_GRENADES];
    /* result of the clearing attempt (Victory screen) */
    float clear_time_s;
    int clear_kills, clear_shots, clear_hits;
    int reward_given;

    /* Elite navigation: BFS flow field over the campus tile grid, rooted at
     * the player's tile (rebuilt when the player changes tile). */
    unsigned char walkable[FINALE_FLOW_TILES];  /* an elite's body fits here */
    unsigned short flow[FINALE_FLOW_TILES];     /* BFS steps to the player */
    unsigned short flow_queue[FINALE_FLOW_TILES];
    int flow_origin;                            /* player tile index, -1 = stale */
} FinaleState;

struct Game;

/* Data (missions_data.c). */
const FinaleDef *final_challenge_def(void);
int final_challenge_elite_total(void); /* sum of wave sizes (10) */

/* Unlock: all missions completed AND relay MATCH + activated. */
bool final_challenge_unlocked(struct Game *game);
/* Why it cannot be started right now (NULL if it can). */
const char *final_challenge_lock_reason(struct Game *game);
bool final_challenge_in_progress(const struct Game *game); /* active and not failed */

/* Starts wave 1 (moves the player to the plaza). Returns false if locked. */
bool final_challenge_start(struct Game *game);
/* After death: revive, wave 1 again, upgrades kept. */
void final_challenge_retry(struct Game *game);

/* Campus hooks. */
void final_challenge_update(struct Game *game, float dt);
void final_challenge_constrain_player(struct Game *game, Vector2 prev_pos);
void final_challenge_on_elite_killed(struct Game *game, int enemy_index);
/* Called by the enemy AI for finale elites. Returns true if it moved the elite
 * (no line of fight yet); false lets the normal Attack logic run. */
bool final_challenge_drive_elite(struct Game *game, int enemy_index, bool sees_player, float dt);
void final_challenge_on_player_down(struct Game *game);
bool final_challenge_point_in_arena(Vector2 world_pos);

/* Drawing: world space (inside BeginMode2D, under the actors). */
void final_challenge_draw_world(const struct Game *game);

#endif /* FINAL_CHALLENGE_H */
