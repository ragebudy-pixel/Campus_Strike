#include "enemy.h"

static const EnemyDef ENEMY_DEFS[ENEMY_TYPE_COUNT] = {
    [ENEMY_TYPE_GRUNT] = {
        .type = ENEMY_TYPE_GRUNT, .name = "Grunt",
        .max_health = 60.0f, .speed = 120.0f, .damage = 8.0f, .fire_rate = 1.5f,
        .view_range = 320.0f, .view_angle_deg = 90.0f, .hearing_range = 420.0f,
        .preferred_min = 80.0f, .preferred_max = 220.0f, .attack_windup = 0.25f,
        .cover_hp_ratio = 0.25f, .radius = 12.0f
    },
    [ENEMY_TYPE_RIFLEMAN] = {
        .type = ENEMY_TYPE_RIFLEMAN, .name = "Rifleman",
        .max_health = 80.0f, .speed = 125.0f, .damage = 10.0f, .fire_rate = 4.0f,
        .view_range = 420.0f, .view_angle_deg = 80.0f, .hearing_range = 520.0f,
        .preferred_min = 140.0f, .preferred_max = 320.0f, .attack_windup = 0.15f,
        .cover_hp_ratio = 0.30f, .radius = 12.0f
    },
    [ENEMY_TYPE_SHOTGUNNER] = {
        .type = ENEMY_TYPE_SHOTGUNNER, .name = "Shotgunner",
        .max_health = 100.0f, .speed = 135.0f, .damage = 7.0f, .fire_rate = 1.0f,
        .view_range = 260.0f, .view_angle_deg = 100.0f, .hearing_range = 450.0f,
        .preferred_min = 32.0f, .preferred_max = 140.0f, .attack_windup = 0.20f,
        .cover_hp_ratio = 0.20f, .radius = 12.0f
    },
    [ENEMY_TYPE_SNIPER] = {
        .type = ENEMY_TYPE_SNIPER, .name = "Sniper",
        .max_health = 55.0f, .speed = 110.0f, .damage = 28.0f, .fire_rate = 0.7f,
        .view_range = 700.0f, .view_angle_deg = 55.0f, .hearing_range = 380.0f,
        .preferred_min = 260.0f, .preferred_max = 620.0f, .attack_windup = 0.45f,
        .cover_hp_ratio = 0.35f, .radius = 12.0f
    },
    [ENEMY_TYPE_GUARD] = {
        .type = ENEMY_TYPE_GUARD, .name = "Guard",
        .max_health = 90.0f, .speed = 115.0f, .damage = 11.0f, .fire_rate = 2.5f,
        .view_range = 360.0f, .view_angle_deg = 85.0f, .hearing_range = 500.0f,
        .preferred_min = 100.0f, .preferred_max = 260.0f, .attack_windup = 0.18f,
        .cover_hp_ratio = 0.25f, .radius = 12.0f
    },
    [ENEMY_TYPE_ELITE] = {
        .type = ENEMY_TYPE_ELITE, .name = "Elite",
        .max_health = 160.0f, .speed = 140.0f, .damage = 14.0f, .fire_rate = 5.0f,
        .view_range = 460.0f, .view_angle_deg = 95.0f, .hearing_range = 560.0f,
        .preferred_min = 120.0f, .preferred_max = 340.0f, .attack_windup = 0.12f,
        .cover_hp_ratio = 0.20f, .radius = 15.0f, /* < 16: fits through 1-tile (32 px) interior doorways */
        /* STAGE 12: grenade (telegraphed ground circle, then burst) */
        .grenade_cooldown = 7.0f, .grenade_fuse = 1.4f, .grenade_radius = 84.0f,
        .grenade_damage = 38.0f, .grenade_range_min = 140.0f, .grenade_range_max = 430.0f
    },
};

const EnemyDef *enemy_get_def(EnemyType type) {
    if (type < 0 || type >= ENEMY_TYPE_COUNT) return &ENEMY_DEFS[ENEMY_TYPE_GRUNT];
    return &ENEMY_DEFS[type];
}

const char *enemy_type_name(EnemyType type) {
    return enemy_get_def(type)->name;
}

const char *enemy_state_name(EnemyAiState state) {
    switch (state) {
        case ENEMY_INACTIVE: return "Inactive";
        case ENEMY_PATROL: return "Patrol";
        case ENEMY_INVESTIGATE: return "Investigate";
        case ENEMY_CHASE: return "Chase";
        case ENEMY_ATTACK: return "Attack";
        case ENEMY_TAKE_COVER: return "TakeCover";
        case ENEMY_DEAD: return "Dead";
        default: return "Unknown";
    }
}

char enemy_state_letter(EnemyAiState state) {
    switch (state) {
        case ENEMY_PATROL: return 'P';
        case ENEMY_INVESTIGATE: return 'I';
        case ENEMY_CHASE: return 'C';
        case ENEMY_ATTACK: return 'A';
        case ENEMY_TAKE_COVER: return 'T';
        case ENEMY_DEAD: return 'D';
        case ENEMY_INACTIVE: default: return '-';
    }
}
