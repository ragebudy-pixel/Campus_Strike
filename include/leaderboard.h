#ifndef LEADERBOARD_H
#define LEADERBOARD_H

/*
 * Leaderboard (STAGE 10, sorting STAGE 11): save/leaderboard.csv
 *
 * File format: one header line, then one run per line, in the order the runs
 * were played (append-only log, oldest first):
 *   score,result,missions,kills,time_s,date
 *   7420,WIN,8,96,1580,2026-12-12 14:05
 *
 * Ranking: rows are loaded in file (= chronological) order and sorted by
 * score, descending, with OUR merge_sort. Merge sort is stable, so runs with
 * equal scores keep their chronological order: ties go to the earlier run.
 * Malformed lines are skipped, so a hand-edited file never crashes the game.
 *
 * No raylib dependency (unit-tested in tests/test_sorting.c).
 */

#include <stdbool.h>

#define LEADERBOARD_DIR  "save"
#define LEADERBOARD_PATH "save/leaderboard.csv"
#define LEADERBOARD_MAX  1000 /* rows kept in memory (oldest first if the file is larger) */
#define LEADERBOARD_DATE_LEN 20

typedef struct LeaderboardEntry {
    int score;
    bool victory;
    int missions;
    int kills;
    int time_s;
    char date[LEADERBOARD_DATE_LEN];
    int seq; /* 0-based line order in the file (chronological) */
} LeaderboardEntry;

typedef struct Leaderboard {
    LeaderboardEntry entries[LEADERBOARD_MAX]; /* rank order after load */
    int count;
    bool file_found;
    long long sort_comparisons; /* merge_sort comparator calls in the last load */
} Leaderboard;

/* Score = missions*1000 + kills*25 (+ victory bonus 5000 + time bonus max(0, 3600 - seconds)). */
int leaderboard_compute_score(bool victory, int missions, int kills, int time_s);

/* Reads path and ranks it (merge sort, score desc, stable).
 * Returns false if the file is missing/unreadable (lb is then empty). */
bool leaderboard_load(Leaderboard *lb, const char *path);

/*
 * Appends entry (date = current local time) to path, creating the file (and
 * its folder) if needed, then reloads/ranks. Returns the entry's 1-based rank,
 * or 0 if the write failed. *out_saved reports the write result (may be NULL).
 * If entry.date is already set (non-empty) it is kept (used by tests).
 */
int leaderboard_record(Leaderboard *lb, const char *path, LeaderboardEntry entry, bool *out_saved);

#endif /* LEADERBOARD_H */
