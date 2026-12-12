#ifndef UPGRADES_H
#define UPGRADES_H

#include <stdbool.h>

#include "weapon.h"

#define MAX_UPGRADE_TRACKS 8
#define UPGRADE_MAX_LEVEL 3

typedef enum UpgradeTrackId {
    UPG_DAMAGE = 0,
    UPG_FIRE_RATE,
    UPG_RELOAD,
    UPG_MAX_HP,
    UPG_ARMOR,
    UPG_SPEED,
    UPG_TRACK_COUNT
} UpgradeTrackId;

typedef struct UpgradeTrackDef {
    UpgradeTrackId id;
    const char *name;
    const char *desc;
    int max_level;
    int cost_per_level[UPGRADE_MAX_LEVEL]; /* cost for level 1..n */
    float value_per_level[UPGRADE_MAX_LEVEL]; /* meaning depends on track */
} UpgradeTrackDef;

typedef struct UpgradeState {
    int levels[8]; /* upgrade tracks */
} UpgradeState;

typedef struct WeaponRuntimeStats {
    float damage;
    float fire_rate;
    float reload_time;
    float spread_min_deg;
    float spread_max_deg;
} WeaponRuntimeStats;

struct Game;

const UpgradeTrackDef *upgrade_get_def(int track_id);
int upgrade_track_count(void);
void upgrades_init(UpgradeState *u);
int upgrade_get_level(const UpgradeState *u, int track_id);
int upgrade_get_cost(const UpgradeState *u, int track_id); /* cost for next level, -1 if max */
bool upgrade_purchase(struct Game *game, int track_id);

void upgrades_apply_player(struct Game *game);
WeaponRuntimeStats upgrades_get_weapon_stats(const struct Game *game, const WeaponDef *base);

#endif /* UPGRADES_H */
