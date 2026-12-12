#ifndef HUD_H
#define HUD_H

/*
 * In-game HUD (STAGE 10). Fixed screen regions so nothing overlaps at
 * 1280x720 or larger (all positions derive from GetScreenWidth/Height):
 *
 *   top-left      player panel (HP / armor / stamina / credits)      10..350 x 10..106
 *   below it      active mission + objectives                         10..450 x 116..<=222
 *   top-centre    notifications (between the left panels and minimap)
 *   top-right     minimap (200x150) + run strip (kills / time)       sw-210..sw-10 x 10..192
 *   bottom-left   weapon panel (name, ammo, reload/swap, slots 1-4)   10..480 x sh-104..sh-10
 *   bottom-centre context prompt (doors, interior exit)               y sh-150..sh-116
 *   bottom-right  key hints                                           y sh-24
 *   cursor        crosshair (gap widens with weapon spread)
 */

struct Game;

void hud_draw_gameplay(struct Game *game);

#endif /* HUD_H */
