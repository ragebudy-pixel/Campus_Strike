#ifndef MISSION_H
#define MISSION_H

#include <stdbool.h>
#include "raylib.h"

#define MAX_MISSIONS 8
#define MAX_OBJECTIVES 3
#define MISSION_NAME_LEN 48
#define MISSION_DESC_LEN 96

/* Uses MissionStatusValue from game.h (included before this header in game.h). */

typedef enum ObjectiveType {
    OBJ_CLEAR = 0,
    OBJ_COLLECT,
    OBJ_HOLD,
    OBJ_INTERACT,
    OBJ_TIMED_INTERACT,
    OBJ_ESCORT,
    OBJ_KILL_TARGET
} ObjectiveType;

typedef struct ObjectiveDef {
    ObjectiveType type;
    const char *desc;
    int target_count;      /* kills/items/seconds depending on type */
    float hold_radius;     /* for HOLD/ESCORT */
    Vector2 pos;           /* world/interior-local point for COLLECT/HOLD/INTERACT/TIMED_INTERACT/ESCORT target */
    bool use_interior;     /* if true, pos is in mission building interior */
} ObjectiveDef;

typedef struct MissionDef {
    int id; /* 0-based */
    const char *name;
    const char *description;
    char building_id;      /* target building, '\0' for campus */
    int reward_credits;
    int replay_reward_credits; /* farming rule: reduced reward */
    int unlocks_weapon;    /* WeaponId or -1 */
    ObjectiveDef objectives[MAX_OBJECTIVES];
    int objective_count;
} MissionDef;

typedef struct ObjectiveRuntime {
    int progress;          /* count/seconds accumulated */
    float timer;           /* helper timer */
    float accum;           /* fractional accumulator */
    bool completed;
} ObjectiveRuntime;

typedef struct MissionRuntime {
    int status; /* MissionStatusValue */
    ObjectiveRuntime objectives[MAX_OBJECTIVES];
    int objectives_completed;
    bool reward_claimed;
    int times_completed;
} MissionRuntime;

/* Per-mission statistics (STAGE 11), attributed to the active mission. */
typedef struct MissionStats {
    int kills;
    int shots;   /* projectiles fired (each shotgun pellet counts) */
    int hits;    /* projectiles that hit an enemy */
    float time_s;/* seconds played while this mission was active */
} MissionStats;

struct Game;

/* Stats hooks (no-ops when no mission is active). */
void mission_stats_on_shot(struct Game *game);
void mission_stats_on_hit(struct Game *game);
void mission_stats_on_kill(struct Game *game);
void mission_stats_tick(struct Game *game, float dt);
/* hits/shots in [0,1], or -1 when nothing was fired. */
float mission_stats_accuracy(const MissionStats *s);

const MissionDef *mission_get_def(int mission_id);
int mission_count(void);
const char *mission_status_name(int status);
const char *objective_type_name(ObjectiveType t);

void missions_init(struct Game *game);
void missions_sync_buildings(struct Game *game);

/* Call after each kill: once run_kills reaches OPEN_CAMPUS_KILLS, opens every
 * building door, unlocks every weapon, shows a toast and saves. */
void missions_check_open_campus(struct Game *game);
void missions_update(struct Game *game, float dt);
void mission_notify_enemy_killed(struct Game *game, int enemy_type, bool was_target, char building_id, bool in_interior);
void mission_notify_item_collected(struct Game *game, int item_kind);
bool mission_try_interact(struct Game *game);
bool mission_debug_skip_objective(struct Game *game); /* F9 debug only */
bool mission_is_context_active(const struct Game *game, const MissionDef *md);
int  mission_active_id(const struct Game *game);
bool missions_all_main_completed(const struct Game *game);
bool mission_is_final_unlocked(const struct Game *game);
Vector2 mission_objective_world_pos(const MissionDef *md, int objective_index);

#endif /* MISSION_H */
