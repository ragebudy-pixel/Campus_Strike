#ifndef WEAPON_H
#define WEAPON_H

#include <stdbool.h>

#include "raylib.h"

#include "config.h"

typedef enum WeaponId {
    WEAPON_PISTOL = 0,
    WEAPON_RIFLE = 1,
    WEAPON_SHOTGUN = 2,
    WEAPON_SNIPER = 3,
    WEAPON_COUNT = 4
} WeaponId;

typedef enum FireMode {
    FIRE_MODE_SEMI = 0,
    FIRE_MODE_AUTO = 1
} FireMode;

typedef struct WeaponDef {
    WeaponId id;
    const char *name;
    FireMode fire_mode;
    int pellets;                /* 1 for normal, >1 for shotgun */
    float damage;               /* per pellet/hit */
    float fire_rate;            /* shots per second */
    int mag_size;
    int reserve_max;
    float reload_time;          /* full reload seconds (or per-shell for shotgun) */
    bool reload_per_shell;      /* shotgun-style reload */
    float spread_min_deg;
    float spread_max_deg;
    float spread_per_shot_deg;
    float spread_recovery_deg_per_sec;
    float recoil_deg;           /* camera/aim recoil kick (visual/simple) */
    float projectile_speed;     /* px/sec */
    float range_px;
    float falloff_start_px;
    float falloff_end_px;
    float falloff_min_mult;     /* damage multiplier at/after end */
} WeaponDef;

typedef struct WeaponSlot {
    int ammo_in_mag;
    int reserve;
    bool reloading;
    float reload_timer;         /* counts down */
    float fire_cooldown;        /* counts down */
    float spread_deg;           /* current spread */
    bool unlocked;
} WeaponSlot;

typedef struct WeaponSystem {
    WeaponSlot slots[WEAPON_SLOT_COUNT];
    int current_index;
    int pending_switch_index;   /* -1 if none */
    float switch_timer;         /* counts down during swap */
    bool switch_in_progress;
} WeaponSystem;

struct Game;

void weapon_system_init(WeaponSystem *ws);
void weapon_system_give_starter_loadout(WeaponSystem *ws);
const WeaponDef *weapon_get_def(int weapon_index);
const char *weapon_fire_mode_name(FireMode mode);

/* Input/update. Call from campus scene fixed update. */
void weapon_update(struct Game *game, float dt);

/* Attempts to fire current weapon (respects mode/cooldown/reload/swap). */
bool weapon_try_fire(struct Game *game, bool trigger_pressed, bool trigger_down);

/* Starts reload if allowed. */
void weapon_start_reload(struct Game *game);

/* Immediate switch request (1-4 / wheel). */
void weapon_request_switch(struct Game *game, int new_index);

/* Utility for HUD/debug. */
float weapon_current_spread_deg(const WeaponSystem *ws);
bool weapon_is_reloading(const WeaponSystem *ws);
int weapon_current_mag(const WeaponSystem *ws);
int weapon_current_reserve(const WeaponSystem *ws);

#endif /* WEAPON_H */
