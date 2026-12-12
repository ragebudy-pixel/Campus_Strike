# OPERATION: CAMPUS STRIKE — Functional Test Plan (Stage 13)

Fill in **Actual** and **Pass** (✔ / ✘) for each row while playing a **Release** build.
Tile coordinates are `(x, y)` in campus tiles (32 px). Press **G** in-game to show the tile grid and **F3** for the debug overlay. Both help to find positions.

**Tester:** ____________ **Date:** ____________ **Build:** Release, commit/zip: ____________ **Machine:** ____________

Before you start, use a fresh profile: delete `save/` (or `savegame.dat`) unless a test asks for an existing save. Settings: Spawn Mode = FIXED, Enemy Cap = 24 unless the row says something else.

---

## 1. Movement

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 1.1 | Start a new game. Hold W, A, S, D (and arrow keys) one at a time. | Player moves up/left/down/right at walk speed (~180 px/s). Arrow keys behave the same as WASD. | | |
| 1.2 | Hold W+D (diagonal). | Diagonal speed is the same as straight speed (normalised, not ~1.41× faster). | | |
| 1.3 | Hold Shift while moving. Watch the stamina bar. | Speed rises to ~270 px/s. Stamina drains (empty after ~3 s). | | |
| 1.4 | Keep holding Shift after stamina reaches 0. | Player drops back to walk speed and cannot sprint until stamina regenerates. | | |
| 1.5 | Release Shift and stand still / walk. | Stamina refills (full after ~4.5 s). | | |
| 1.6 | Walk across plaza step tiles around the central plaza. | Movement is visibly slower on the steps and returns to normal off them. | | |
| 1.7 | Walk and sprint on campus and in an interior. Listen. | Alternating footstep sounds (faster rhythm when sprinting), small dust puffs at the feet. No footsteps when standing still. | | |
| 1.8 | Walk to every campus edge. | Player cannot leave the map. The camera clamps at the edges (no black area). | | |
| 1.9 | Press `+` / `-`. | Camera zooms in / out within limits. | | |

## 2. Aiming and shooting

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 2.1 | Move the mouse in a full circle around the player. | The player sprite rotates to face the cursor at every angle. The crosshair follows the mouse. | | |
| 2.2 | Pistol: click LMB repeatedly. | One shot per click (semi-auto), muzzle flash and smoke, pistol sound, ammo counter drops by 1 (mag 12). | | |
| 2.3 | Hold LMB with the pistol. | Fires only once per press. | | |
| 2.4 | Empty the magazine, then click. | Empty "click" sound, no bullet. | | |
| 2.5 | Press R with a partial magazine. | Reload sound, reload bar on HUD, magazine refilled from reserve after reload time. | | |
| 2.6 | Fire while sprinting vs. standing still at a far wall. | Spread is wider while moving/sprinting (crosshair gap widens), tighter when still. | | |
| 2.7 | Switch weapons with 1–4, mouse wheel, and Q (weapon select). | Only unlocked weapons can be selected. Weapon Select lists unlocked weapons first. The HUD shows the current weapon name, fire mode and ammo. | | |
| 2.8 | Rifle (once unlocked): hold LMB. | Automatic fire (mag 30). | | |
| 2.9 | Shotgun (once unlocked): fire at a wall. | Several pellets per shot in a cone (mag 8). | | |
| 2.10 | Sniper (once unlocked): fire at an enemy. | Single high-damage shot (mag 5), long range. | | |

## 3. Collision

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 3.1 | Walk straight into a building wall. | Player stops at the wall without overlapping or getting stuck. | | |
| 3.2 | Walk diagonally into a wall. | Player slides along the wall. | | |
| 3.3 | Walk into hedges, tree trunks, benches, buses and cars. | All block movement. | | |
| 3.4 | Walk into water. | Water blocks movement. | | |
| 3.5 | Shoot at a building wall. | Bullet stops at the wall (hit spark + `hit_wall` sound). | | |
| 3.6 | Shoot through hedges many times. | Some bullets are absorbed, some pass (absorb chance). | | |
| 3.7 | In an interior, walk into every wall/furniture type. | No passing through walls. No getting stuck in corners. | | |
| 3.8 | Enemies chase the player around obstacles. | Enemies do not walk through walls/obstacles. | | |

## 4. Building entry and exit (8 buildings, 17 doors)

For each door: walk onto the door tile, check the "Press E" prompt, press **E**, then exit through the interior exit and press E again.
**Expected for every row:** fade out, then the interior of the right building loads with the player at its entrance. On exit, the player is back on campus next to **the same door** they entered (not inside a wall).

| # | Building | Door (tile, side) | Steps | Expected | Actual | Pass |
|---|----------|-------------------|-------|----------|--------|------|
| 4.1 | F | (15,37) South | Enter → exit | Interior F. Exit returns to (15,37) side. | | |
| 4.2 | F | (25,27) East | Enter → exit | Interior F. Exit returns to (25,27) side. | | |
| 4.3 | E | (38,37) South | Enter → exit | Interior E. Return to (38,37). | | |
| 4.4 | E | (47,28) East | Enter → exit | Interior E. Return to (47,28). | | |
| 4.5 | C | (58,33) South | Enter → exit | Interior C. Return to (58,33). | | |
| 4.6 | C | (50,24) West | Enter → exit | Interior C. Return to (50,24). | | |
| 4.7 | C | (69,24) East | Enter → exit | Interior C. Return to (69,24). | | |
| 4.8 | H | (80,37) South | Enter → exit | Interior H. Return to (80,37). | | |
| 4.9 | H | (72,28) West | Enter → exit | Interior H. Return to (72,28). | | |
| 4.10 | K | (103,37) South | Enter → exit | Interior K. Return to (103,37). | | |
| 4.11 | K | (94,27) West | Enter → exit | Interior K. Return to (94,27). | | |
| 4.12 | L | (15,42) North | Enter → exit | Interior L. Return to (15,42). | | |
| 4.13 | L | (25,52) East | Enter → exit | Interior L. Return to (25,52). | | |
| 4.14 | G | (38,42) North | Enter → exit | Interior G. Return to (38,42). | | |
| 4.15 | G | (47,50) East | Enter → exit | Interior G. Return to (47,50). | | |
| 4.16 | J | (80,42) North | Enter → exit | Interior J. Return to (80,42). | | |
| 4.17 | J | (72,50) West | Enter → exit | Interior J. Return to (72,50). | | |
| 4.18 | M | Walk all around M | Look for a door | M has no entrance (no prompt anywhere). | | |
| 4.19 | Locked | New game, fewer than 5 kills: try to enter a building whose mission is still locked | Press E at its door | "Locked: complete mission N first" message. No scene change. | | |
| 4.20 | Any | Press E while standing next to (not on) a door | — | Nothing happens. The prompt appears only on the trigger. | | |
| 4.21 | Any | Enter and exit 10 times quickly | — | No crash, no duplicate enemies, no stuck fade. | | |
| 4.22 | F, L, K | Walk down the west walkway (x 27-28) and the east walkway (x 91-92) | Look at doors F-east (25,27), L-east (25,52), K-west (94,27) | There is a 2-tile gap in the hedge in front of each door. You can walk through it and use the door. | | |

## 5. Interior spawns

Enter each building on a fresh mission attempt. Use F3 to see enemy types.

| # | Building | Steps | Expected | Actual | Pass |
|---|----------|-------|----------|--------|------|
| 5.1 | F | Enter F | Guard + grunts spawn on valid floor tiles (not in walls). | | |
| 5.2 | E | Enter E | Guard + grunts. | | |
| 5.3 | C | Enter C | Guard + grunts + shotgunner. | | |
| 5.4 | G | Enter G | Guard + grunts. | | |
| 5.5 | H | Enter H | Guard + grunts + elite. | | |
| 5.6 | J | Enter J | Guard + riflemen + shotgunner. | | |
| 5.7 | K | Enter K | Guard + riflemen + sniper. | | |
| 5.8 | L | Enter L | Guard + riflemen + elite (target). | | |
| 5.9 | Any | Kill all, exit, re-enter the same building | No crash. Enemies match the mission state (completed missions can be replayed). | | |
| 5.10 | Any | Count enemies vs. Enemy Cap setting (set cap to 3) | Never more active enemies than the cap. | | |

## 6. Enemy AI — FSM transitions

Turn on **F3**: each enemy shows its state label, vision cone and path.

| # | Transition | Steps | Expected | Actual | Pass |
|---|-----------|-------|----------|--------|------|
| 6.1 | (spawn) → Patrol | Enter an interior and stay hidden. | Enemies walk their patrol routes ("PATROL"). | | |
| 6.2 | Patrol → Investigate | Fire a shot out of sight of an enemy. | Enemy switches to "INVESTIGATE" and walks toward the gunshot position. | | |
| 6.3 | Investigate → Patrol | After 6.2, stay hidden and wait. | After the investigate timeout the enemy returns to "PATROL". | | |
| 6.4 | Investigate → Chase | During Investigate, step into the enemy's vision cone. | Switches to "CHASE". | | |
| 6.5 | Patrol → Chase | Walk into a patrolling enemy's vision cone. | Switches to "CHASE" and paths toward the player around walls. | | |
| 6.6 | Chase → Attack | Let the enemy get within its weapon range with line of sight. | Switches to "ATTACK" and fires (muzzle flash + enemy shot sound, quieter when far away). | | |
| 6.7 | Attack → Chase | Break line of sight (step behind a wall) or move out of range. | Back to "CHASE". | | |
| 6.8 | Chase → Investigate | While chased, break line of sight and keep hiding. | Enemy goes to last known position ("INVESTIGATE"). | | |
| 6.9 | Chase → Patrol | Fully escape (lose it for a long time / leave far away). | Enemy gives up and returns to "PATROL". | | |
| 6.10 | Attack/hurt → TakeCover | Shoot an enemy down to low HP. | Switches to "TAKE COVER" and moves behind cover. | | |
| 6.11 | TakeCover → Chase | Wait near the covering enemy. | After the cover timer, it returns to "CHASE". | | |
| 6.12 | any → Dead | Kill an enemy in each state. | Enemy is removed ("DEAD"), death puff, kill counted, loot (ammo/health) may drop and can be picked up. | | |
| 6.13 | Damage feedback | Get shot by each enemy type. | HP/armor drop, red hit tint on the player, damage numbers/flash. | | |
| 6.14 | Player death | Let HP reach 0 in an interior. | Death screen with retry/menu options. Retry works. | | |
| 6.15 | Pathing (F3) | On campus and inside each building, get chased from far away around buildings, hedges and through interior doorways. | Path lines (F3) run only over walkable ground. Enemies follow them without grinding against walls, hedges or door frames. | | |
| 6.16 | Elite through doors | In H or L, let the elite see you, then retreat into another room through a doorway. | The elite follows through the 1-tile doorway (does not get stuck in the frame). | | |

## 7. Spawn modes (fixed / random)

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 7.1 | Settings → Spawn Mode = FIXED. Start a new game twice. | Player and campus enemies spawn at the same positions both times. | | |
| 7.2 | Settings → Spawn Mode = RANDOM. Start a new game three times. | Spawn positions differ between runs and are always on walkable, non-solid tiles from the spawn list (roads, walkways, plaza, apron). | | |
| 7.3 | RANDOM: check the console. | No "[SPAWN] random spawn failed" messages in normal play. | | |
| 7.4 | Set Enemy Cap to 1, 12, 24 (left/right in settings). | Value clamps to 1..24. Active enemy count never exceeds it. | | |
| 7.5 | Change settings, quit, restart. | Spawn mode and cap are remembered (saved). | | |

## 8. Mission chain

Open **Tab** (mission status) before and after each mission.

| # | Mission | Steps | Expected | Actual | Pass |
|---|---------|-------|----------|--------|------|
| 8.1 | M1 — F | Enter F, eliminate 2 hostiles. | Objective 2/2 → mission complete, +100 credits, M2 unlocks. | | |
| 8.2 | M2 — E | Collect component A and B in E. | Both pickups counted → complete, +150 credits, **Rifle unlocked**. | | |
| 8.3 | M3 — G | Stand in the hold zone in G for 10 s. | Timer counts only while inside the radius (pauses/resets when leaving). Complete +175. | | |
| 8.4 | M4 — H | Interact (E) with the console in H. | Complete +200, **Shotgun unlocked**. | | |
| 8.5 | M5 — J | Interact with the terminal within 30 s. | Countdown shown. Succeeds before 0. Fails (can retry) if time runs out. | | |
| 8.6 | M6 — K | Stay near the escort marker for 15 s. | Progress only while within radius. Complete +250, **Sniper unlocked**. | | |
| 8.7 | M7 — L | Eliminate the target hostile in L. | Only the target kill completes it. +300. | | |
| 8.8 | M8 — C | Eliminate 3 hostiles in C. | Complete +500. All 8 missions shown complete. | | |
| 8.9 | Order | Before 5 kills, try to start M3 before M2 is complete. After 5 kills, enter G (M3 building) while M2 is still the current mission. | Before 5 kills: G is locked. After 5 kills: G can be entered and fought in, but M3's objective does not count until M2 is complete. | | |
| 8.10 | Replay | Replay a completed mission. | Completes again, but pays the reduced replay reward (message shows "(replay)"). | | |
| 8.11 | Debug skip | Press F9 during a mission. | Current mission is skipped/completed (debug only). | | |
| 8.12 | Mission Statistics | Tab → T. Sort by each column. | Rows sorted correctly (merge sort), ascending/descending. Equal values keep mission order (stable). | | |
| 8.13 | Relay Network | Tab → R. Play the relay mini-game. | Your network's weight compared with Prim/Kruskal. MATCH when equal. Relay activates after MATCH. | | |
| 8.14 | Open campus (5 kills) | New game. Watch the HUD kill counter ("Kills 0/5"), then kill 5 enemies. | At the 5th kill: message "5 kills: all buildings open, all weapons unlocked!", the counter becomes "Kills 5". Every building except M can be entered. Rifle, Shotgun and Sniper are selectable (1–4 / Q). | | |
| 8.15 | Open campus is saved | After 8.14, quit to the menu (or close the game) and press Continue. | Doors still open and all weapons still unlocked. | | |

## 9. Upgrades

Open with **U**.

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 9.1 | Open the upgrade screen with few credits. | Unaffordable upgrades are greyed out. Buying them is refused. | | |
| 9.2 | Buy Damage+ level 1 (150). | Credits −150. Damage +10% (enemies die in fewer hits). | | |
| 9.3 | Buy Fire Rate+ level 1 (150). | Faster fire rate (+8%). | | |
| 9.4 | Buy Reload+ level 1 (120). | Reload time −10%. | | |
| 9.5 | Buy Max HP+ level 1 (100). | Max HP +20 on the HUD. | | |
| 9.6 | Buy Armor+ level 1 (120). | Max armor +25. | | |
| 9.7 | Buy Speed+ level 1 (100). | Move speed +8%. | | |
| 9.8 | Buy any track to level 3. | Costs follow the table (e.g. Damage 150/250/400). After level 3 the track shows a **Max** badge and cannot be bought. | | |
| 9.9 | Check the list ordering, then buy something and reopen. | Tracks sorted by next-level cost, cheapest first (ties by track order). Maxed tracks at the bottom. Order updates after a purchase (quick sort). | | |
| 9.10 | Save, quit, load. | Upgrade levels and credits are kept. | | |

## 10. Final challenge (finale)

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 10.1 | With fewer than 8 missions done, go to the finale start. | Finale is locked. Message explains the missing conditions. | | |
| 10.2 | All 8 missions done but relay not MATCH/activated. | Still locked. | | |
| 10.3 | All 8 missions done + relay MATCH + activated. | Finale can be started. | | |
| 10.4 | Start the finale. | Arena = plaza + cross-corridor + area around M. No civilians. | | |
| 10.5 | During the fight, stand on any building door and press E. | Prompt "Doors are sealed during the final challenge." No scene change. | | |
| 10.6 | Watch waves. | 10 elites in waves of 3 – 3 – 4, spawning at M and the road gates. Next wave starts only after the previous one. | | |
| 10.7 | Look at the HUD. | Shows "Elites k/10" and it updates on each kill. | | |
| 10.8 | Stand still near an elite. | Grenade telegraph (warning circle) appears before the explosion. Explosion sound + smoke. Damage only inside the radius. | | |
| 10.9 | Elites chase the player around the arena. | Elites path around obstacles (they do not get stuck on walls). | | |
| 10.10 | Pick up the 2 ammo crates + 1 medkit at the supply point. | Ammo/HP restored, pickup sound. Pickups return after 45 s. | | |
| 10.11 | Die during the finale. | Retry restarts the finale from wave 1. Upgrades are kept. | | |
| 10.12 | Kill all 10 elites. | Victory screen with time, kills, accuracy, credits. Victory only after all 10 die. | | |
| 10.13 | After victory, open the Leaderboard. | The run appears with correct values. Ties ordered consistently. | | |

## 11. HUD, menus, save/load

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 11.1 | Navigate all menus with keyboard (W/S/arrows, Enter/Space, Esc) and mouse. | Every item reachable. Esc/Backspace goes back. No overlapping or off-screen text. | | |
| 11.2 | Esc during gameplay. | Pause menu. Game time stops. | | |
| 11.3 | F11. | Toggles fullscreen without breaking the layout. | | |
| 11.4 | Settings: Master Volume. | Changes sound volume. 0 = silent. | | |
| 11.5 | Save, quit to menu, Continue. | Position, missions, credits, unlocks, upgrades and finale state restored. | | |
| 11.6 | Load an old v1 / v2 / v3 save file (if available). | Loads without crash (migrated to v4; the open-campus rule starts again at 0 kills). | | |
| 11.7 | Corrupt the save file (change the first bytes or truncate it) and start the game. | Save is rejected (treated as no save). No crash. | | |
| 11.8 | Leaderboard with several runs. | Sorted by score, ties broken consistently. | | |

## 12. Performance log and benchmarks (Stage 13)

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 12.1 | Press F10 in gameplay. | Toast "Perf log ON". New `results/perf_<timestamp>.csv` created. | | |
| 12.2 | Play 30 s on campus, enter and exit a building, press F10 again. | Toast "Perf log OFF". CSV has ~1 row/s: `time_s,scene,fps,frame_ms,active_enemies,bullets,mem_mb`. | | |
| 12.3 | Open `results/perf_<timestamp>_transitions.csv`. | One row per door press: `time_s,from,to,building,transition_ms` (ms from E press to first new frame). | | |
| 12.4 | Check the fps column on campus with many enemies. | Release build: fps stays near the target (60) on your machine. Note the lowest value. | | |
| 12.5 | Check `mem_mb` over a long session (5+ min). | Memory does not keep growing (no leak). | | |
| 12.6 | Run `cmake --build build --target run_bench` (or `build/bench_algos` from the project root). | Writes `results/sort_bench.csv`, `mst_bench.csv`, `dijkstra_bench.csv`. The first line names CPU, gcc version and `build_type=Release`. All verification checks print OK. | | |
| 12.7 | Run `ctest` in the build folder. | All unit tests pass (test_dijkstra, test_mst, test_sorting, test_nav_graphs). | | |

## 13. Audio and visual polish (Stage 13)

| # | Steps | Expected | Actual | Pass |
|---|-------|----------|--------|------|
| 13.1 | Look at the player and each enemy type. | Sprites are drawn (not circles), rotated to their facing direction. Each type is visually distinct. | | |
| 13.2 | Look at ammo crates and medkits (loot, finale supply). | Drawn with sprites. | | |
| 13.3 | Fire each weapon. | Each has its own sound. Muzzle smoke puff. | | |
| 13.4 | Enemy shots near and far. | Enemy shot sound is louder near and quieter far. Not played when very far. | | |
| 13.5 | Remove `assets/sprites` temporarily and start. | Game still runs with the old placeholder shapes (fallback). | | |

---

**Summary:** Passed ____ / ____ Failed ____ **Notes:**
