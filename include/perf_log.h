#ifndef PERF_LOG_H
#define PERF_LOG_H

/*
 * In-game performance log (STAGE 13). Toggle with F10 (any screen).
 *
 * While on, two CSV files are written under results/ (created if missing):
 *
 *   results/perf_<YYYYmmdd_HHMMSS>.csv              one row per second
 *     time_s,scene,fps,frame_ms,active_enemies,bullets,mem_mb
 *       time_s          seconds since logging started
 *       fps, frame_ms   measured over that second with now_ms() (real frames,
 *                       not the fixed simulation step)
 *       active_enemies  alive enemies in the current scene
 *       bullets         live projectiles
 *       mem_mb          process memory: Windows GetProcessMemoryInfo
 *                       (working set), Linux /proc/self/status VmRSS; -1 if n/a
 *
 *   results/perf_<YYYYmmdd_HHMMSS>_transitions.csv  one row per map change
 *     time_s,from,to,building,transition_ms
 *       transition_ms   from the door key press (E) to the first frame drawn
 *                       in the new scene (includes the 0.25 s fade + loading)
 *
 * Files are flushed every row, so a crash still leaves usable data.
 */

#include <stdbool.h>
#include <stdio.h>

typedef struct PerfLog {
    bool enabled;
    FILE *samples;
    FILE *transitions;
    char path[160];
    double start_ms;
    double window_start_ms;
    double last_frame_ms;
    int frames;
    int rows;
    /* pending map transition */
    bool pending;
    double pending_start_ms;
    int pending_from;
    int pending_to;
    char pending_building;
} PerfLog;

struct Game;

void perf_log_toggle(struct Game *game);
/* Call once per rendered frame, after drawing. */
void perf_log_frame(struct Game *game);
/* Door pressed: a change to scene `to_scene` is starting. */
void perf_log_transition_begin(struct Game *game, int to_scene, char building_id);
void perf_log_close(struct Game *game);

#endif /* PERF_LOG_H */
