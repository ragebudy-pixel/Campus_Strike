#ifndef MENUS_H
#define MENUS_H

#include <stdbool.h>
#include "scene.h"

struct Game;

void menus_main_enter(struct Game *game);
void menus_main_update(struct Game *game, float dt);
void menus_main_draw(struct Game *game);

void menus_pause_enter(struct Game *game);
void menus_pause_update(struct Game *game, float dt);
void menus_pause_draw(struct Game *game);

void menus_settings_enter(struct Game *game);
void menus_settings_update(struct Game *game, float dt);
void menus_settings_draw(struct Game *game);

void menus_upgrade_enter(struct Game *game);
void menus_upgrade_update(struct Game *game, float dt);
void menus_upgrade_draw(struct Game *game);

void menus_mission_status_enter(struct Game *game);
void menus_mission_status_update(struct Game *game, float dt);
void menus_mission_status_draw(struct Game *game);

void menus_weapon_select_enter(struct Game *game);
void menus_weapon_select_update(struct Game *game, float dt);
void menus_weapon_select_draw(struct Game *game);

void menus_leaderboard_enter(struct Game *game);
void menus_leaderboard_update(struct Game *game, float dt);
void menus_leaderboard_draw(struct Game *game);

void menus_game_over_enter(struct Game *game);
void menus_game_over_update(struct Game *game, float dt);
void menus_game_over_draw(struct Game *game);

void menus_victory_enter(struct Game *game);
void menus_victory_update(struct Game *game, float dt);
void menus_victory_draw(struct Game *game);

/* Stage 11: mission statistics table (sortable by any column, merge sort). */
void menus_mission_stats_enter(struct Game *game);
void menus_mission_stats_update(struct Game *game, float dt);
void menus_mission_stats_draw(struct Game *game);

#endif /* MENUS_H */
