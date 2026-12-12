#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>

#include "raylib.h"

#include "config.h"

typedef enum EnemyType {
    ENEMY_TYPE_GRUNT = 0,
    ENEMY_TYPE_RIFLEMAN,
    ENEMY_TYPE_SHOTGUNNER,
    ENEMY_TYPE_SNIPER,
    ENEMY_TYPE_GUARD,
    ENEMY_TYPE_ELITE,
    ENEMY_TYPE_COUNT
} EnemyType;

typedef enum EnemyAiState {
    ENEMY_INACTIVE = 0,
    ENEMY_PATROL,
    ENEMY_INVESTIGATE,
    ENEMY_CHASE,
    ENEMY_ATTACK,
    ENEMY_TAKE_COVER,
    ENEMY_DEAD
} EnemyAiState;

#define ENEMY_PATH_MAX 32
#define ENEMY_LOOT_NONE 0
#define ENEMY_LOOT_AMMO 1
#define ENEMY_LOOT_HEALTH 2

typedef struct EnemyDef {
    EnemyType type;
    const char *name;
    float max_health;
    float speed;
    float damage;
    float fire_rate;      /* shots/sec */
    float view_range;     /* px */
    float view_angle_deg; /* full cone angle */
    float hearing_range;  /* px */
    float preferred_min;  /* px */
    float preferred_max;  /* px */
    float attack_windup;
    float cover_hp_ratio; /* retreat when hp/max <= ratio */
    float radius;
    /* STAGE 12: grenade (0 cooldown = never throws) */
    float grenade_cooldown;  /* s between throws */
    float grenade_fuse;      /* telegraph time before the burst */
    float grenade_radius;    /* px */
    float grenade_damage;    /* at the centre (half at the edge) */
    float grenade_range_min; /* px: throw only in this band */
    float grenade_range_max;
} EnemyDef;

typedef struct Enemy {
    bool active;
    EnemyType type;
    EnemyAiState ai_state;
    Vector2 pos;
    Vector2 vel;
    float radius;
    float facing;
    float health;
    float max_health;

    /* AI runtime */
    float state_timer;
    float attack_cooldown;
    float repath_timer;
    float investigate_timer;
    float alert_timer;
    float los_timer;
    Vector2 last_seen_player;
    Vector2 investigate_pos;
    bool has_investigate_target;
    bool has_last_seen;
    bool sees_player;
    int patrol_target_node;
    Vector2 path_points[ENEMY_PATH_MAX];
    int path_count;
    int path_index;

    /* spawn/ownership */
    int spawn_slot; /* index in spawn plan, -1 if none */
    bool in_interior;
    char building_id; /* 0 for campus */

    /* loot */
    int loot_type;
    bool loot_dropped;

    /* STAGE 12: final challenge elite */
    bool finale;
    float grenade_timer;
} Enemy;

struct Game;

const EnemyDef *enemy_get_def(EnemyType type);
const char *enemy_type_name(EnemyType type);
const char *enemy_state_name(EnemyAiState state);
char enemy_state_letter(EnemyAiState state);

void enemies_init(struct Game *game);
void enemies_update(struct Game *game, float dt);
void enemies_draw(const struct Game *game);
void enemies_debug_draw(const struct Game *game);

void enemy_apply_damage(struct Game *game, int enemy_index, float damage);
void enemy_notify_gunshot(struct Game *game, Vector2 origin, float loudness);

#endif /* ENEMY_H */
