#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

#include "raylib.h"

#include "assets.h"
#include "audio.h"
#include "building.h"
#include "config.h"
#include "effects.h"
#include "enemy.h"
#include "final_challenge.h"
#include "leaderboard.h"
#include "map.h"
#include "navigation.h"
#include "perf_log.h"
#include "spawn.h"
#include "projectile.h"
#include "relay_network.h"
#include "scene.h"
#include "weapon.h"

/* -------------------------------------------------------------------------- */
/* RNG (xorshift32) - deterministic per seed                                  */
/* -------------------------------------------------------------------------- */
typedef struct Rng {
    uint32_t state;
} Rng;

void rng_seed(Rng *rng, uint32_t seed);
uint32_t rng_next_u32(Rng *rng);
float rng_float01(Rng *rng);
int rng_range(Rng *rng, int lo, int hi_inclusive);

/* -------------------------------------------------------------------------- */
/* Placeholder gameplay types (expanded in later stages)                      */
/* -------------------------------------------------------------------------- */
typedef struct Player {
    Vector2 pos;
    Vector2 vel;
    float radius;
    float facing;      /* radians, toward mouse */
    float health;
    float max_health;
    float armor;
    float max_armor;
    float speed;
    float speed_mult;
    float stamina;
    float stamina_max;
    bool alive;
    float hit_flash_timer;
    float shake_timer;
    float shake_magnitude;
    /* Stage 13 polish: footsteps */
    float step_timer;
    int step_parity;
} Player;

/* WeaponSystem is defined in weapon.h */

/* Enemy types/struct defined in enemy.h */


/* Bullet is defined in projectile.h */

/* Map is defined in map.h */

typedef enum MissionStatusValue {
    MISSION_LOCKED = 0,
    MISSION_UNLOCKED,
    MISSION_ACTIVE,
    MISSION_COMPLETED
} MissionStatusValue;

/* Stage 9 runtime types. */
#include "mission.h"
#include "upgrades.h"

typedef struct MissionState {
    int active_mission_id; /* -1 when none */
    MissionStatusValue status[16];
    int completed_count;
    /* Stage 9 detailed runtime */
    MissionRuntime runtime[16];
    int kills_this_mission;
    float notify_timer;
    char notify_text[128];
    /* Stage 11: per-mission statistics (saved, version 2) */
    MissionStats stats[16];
} MissionState;

typedef enum SpawnMode {
    SPAWN_FIXED = 0,
    SPAWN_RANDOM
} SpawnMode;

typedef struct Settings {
    float master_volume;
    bool fullscreen;
    SpawnMode spawn_mode;
    int enemy_cap;
} Settings;

/* -------------------------------------------------------------------------- */
/* Game                                                                       */
/* -------------------------------------------------------------------------- */
typedef struct Game {
    /* scene */
    SceneId current_scene;
    SceneId previous_scene;
    SceneId next_scene;
    bool scene_change_requested;

    /* core state */
    bool running;
    bool has_save;
    uint32_t rng_seed;
    Rng rng;
    bool debug_overlay;

    /* owned gameplay state */
    Player player;
    WeaponSystem weapon;
    Enemy enemies[MAX_ENEMIES];
    int active_enemy_count;
    Bullet bullets[MAX_BULLETS];
    int active_bullet_count;
    Effects effects;
    Map campus_map;
    Map *current_map;
    MissionState mission;
    int credits;
    UpgradeState upgrades;
    Settings settings;
    Assets assets;
    AudioSystem audio;

    /* camera */
    Camera2D camera;
    bool show_tile_grid;

    /* buildings / interiors (Stage 6) */
    Map interior_map;
    const InteriorDef *active_interior;
    char active_building_id;
    ReturnDoor return_door;
    BuildingRuntime building_states[MAX_BUILDING_STATES];
    int building_state_count;
    char pending_building_id;
    char campus_prompt[96];
    float campus_prompt_timer;

    /* navigation / Dijkstra (Stage 7) */
    NavState nav;

    /* spawn / AI (Stage 8) */
    SpawnManager spawn;

    /* timing */
    float accumulator;
    float frame_time;

    /* fade transition */
    bool fade_active;
    bool fade_out;
    float fade_alpha;
    float fade_duration;
    float fade_timer;
    bool fade_pending_scene_change;
    SceneId fade_target_scene;

    /* UI selection state */
    int menu_selected;
    int pause_selected;
    int settings_selected;
    int mission_menu_selected;
    int upgrade_menu_selected;
    SceneId settings_return_scene;

    /* Stage 10: menu flow */
    SceneId gameplay_scene;           /* Campus or Interior: where "Resume" goes */
    SceneId overlay_return_scene;     /* where Upgrade/Mission/Weapon screens go back to */
    SceneId leaderboard_return_scene;
    bool resume_gameplay;             /* re-entering gameplay from a menu: keep world state */
    int weapon_menu_selected;
    int end_menu_selected;            /* game over / victory buttons */
    int leaderboard_scroll;
    int upgrade_order[UPG_TRACK_COUNT]; /* list order (Quick Sort hook) */
    int weapon_order[WEAPON_SLOT_COUNT];
    char ui_toast[96];
    float ui_toast_timer;

    /* Stage 10: run stats + leaderboard */
    float run_time;
    int run_kills;
    bool campus_opened;   /* OPEN_CAMPUS_KILLS reached: all buildings + weapons unlocked (saved) */
    float death_timer;
    bool victory_seen;
    bool run_recorded;
    int last_run_score;
    int last_run_rank;                /* 1-based, 0 = not ranked */
    bool last_run_saved;
    Leaderboard leaderboard;

    /* Stage 11: Relay Network finale + mission statistics table */
    RelayState relay;
    int stats_sort_column;            /* MissionStatsColumn */
    bool stats_sort_desc;
    int stats_order[16];              /* mission ids in display order (merge sort) */
    long long stats_sort_comparisons;
    int mission_status_button;        /* bottom row focus: 0 list, 1 stats, 2 relay */

    /* Stage 12: final challenge + run accuracy */
    FinaleState finale;
    int run_shots;                    /* projectiles fired this run */
    int run_hits;                     /* ... that hit an enemy */

    /* Stage 13: F10 performance log (results/perf_*.csv) */
    PerfLog perf;
} Game;

void game_init(Game *game);
void game_shutdown(Game *game);
void game_run_frame(Game *game);

void game_request_scene_change(Game *game, SceneId next_scene);
void game_change_scene_immediate(Game *game, SceneId next_scene);

void game_start_fade_out(Game *game, float duration, SceneId target_scene);
void game_start_fade_in(Game *game, float duration);
bool game_fade_active(const Game *game);

/* Scene helpers used by scene implementations */
void game_begin_new_game(Game *game);
void game_return_to_menu(Game *game);
void game_toggle_debug(Game *game);

/* Stage 10 helpers */
void game_apply_settings(Game *game);          /* volume + fullscreen from game->settings */
void game_open_overlay(Game *game, SceneId overlay); /* from Campus/Interior; world state is kept */
void game_resume_gameplay(Game *game);
void game_show_toast(Game *game, const char *text);
void game_record_run(Game *game, bool victory); /* once per run: writes save/leaderboard.csv */

#endif /* GAME_H */
