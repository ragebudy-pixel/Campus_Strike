#include "campus_layout.h"

/*
 * Single source of truth for the GUB campus map (A2).
 * Coordinates are tile-space, inclusive rectangles unless noted.
 * Paint order is the array order: later zones override earlier ones.
 */

const ZoneDef CAMPUS_ZONES[] = {
    /* Base grass / margins */
    {"campus_grass_margin_left",  {5,   6,   6, 65}, TILE_GRASS,    1.0f, false},
    {"campus_grass_margin_right", {113, 6, 114, 65}, TILE_GRASS,    1.0f, false},
    {"front_lawn",                {5,   6, 114, 15}, TILE_GRASS,    1.0f, false},
    {"front_apron",               {5,  62, 114, 65}, TILE_GRASS,    1.0f, false},

    /* Roads */
    {"top_road",                  {0,   0, 119,  5}, TILE_ROAD,     1.0f, false},
    {"left_road",                 {0,   0,   4, 71}, TILE_ROAD,     1.0f, false},
    {"right_road",                {115, 0, 119, 71}, TILE_ROAD,     1.0f, false},
    {"bottom_road",               {0,  66, 119, 71}, TILE_ROAD,     1.0f, false},

    /* Paths / corridors */
    {"service_path",              {5,  16, 114, 17}, TILE_CONCRETE, 1.0f, false},
    {"covered_cross_corridor",    {5,  38, 114, 41}, TILE_CONCRETE, 1.0f, false},
    {"hub_gap_west",              {48, 18,  49, 33}, TILE_CONCRETE, 1.0f, false},
    {"hub_gap_east",              {70, 18,  71, 33}, TILE_CONCRETE, 1.0f, false},

    /* Walkways (sand base; hedges are props) */
    {"walkway_west",              {26, 18,  29, 61}, TILE_SAND,     1.1f, false},
    {"walkway_east",              {90, 18,  93, 61}, TILE_SAND,     1.1f, false},

    /* Plaza */
    {"central_plaza",             {48, 34,  71, 65}, TILE_PLAZA,    1.0f, false},
    {"plaza_step_band_north",     {48, 44,  71, 47}, TILE_PLAZA_STEP, 0.85f, true},
    {"plaza_step_band_south",     {48, 54,  71, 57}, TILE_PLAZA_STEP, 0.85f, true},
};
const int CAMPUS_ZONE_COUNT = (int)(sizeof(CAMPUS_ZONES) / sizeof(CAMPUS_ZONES[0]));

const BuildingDef CAMPUS_BUILDINGS[] = {
    {'F', "Faculty Offices",              {7,  18, 25, 37}, true,  2, 0, 0, 0},
    {'E', "EEE Labs",                     {30, 20, 47, 37}, true,  0, 0, 0, 3},
    {'C', "Cafeteria (Hub)",              {50, 18, 69, 33}, true,  2, 2, 2, 2},
    {'H', "Textile & Chemistry Labs",     {72, 20, 89, 37}, true,  0, 0, 3, 0},
    {'K', "Administration (Designed)",    {94, 18, 112, 37}, true, 0, 2, 0, 0},
    {'L', "Law, Media & Software Labs",   {7,  42, 25, 61}, true,  0, 0, 0, 2},
    {'G', "Computer & Electronics Labs",  {30, 42, 47, 59}, true,  0, 3, 0, 0},
    {'J', "Seminar & Exam Block (Designed)", {72, 42, 89, 59}, true, 3, 0, 0, 0},
    {'M', "Maintenance Block",            {94, 42, 112, 61}, false, 0, 0, 0, 0},
};
const int CAMPUS_BUILDING_COUNT = (int)(sizeof(CAMPUS_BUILDINGS) / sizeof(CAMPUS_BUILDINGS[0]));

const DoorDef CAMPUS_DOORS[] = {
    {'F', {15, 37, 16, 37}, 2},
    {'F', {25, 27, 25, 28}, 1},
    {'E', {38, 37, 39, 37}, 2},
    {'E', {47, 28, 47, 29}, 1},
    {'C', {58, 33, 61, 33}, 2},
    {'C', {50, 24, 50, 25}, 3},
    {'C', {69, 24, 69, 25}, 1},
    {'H', {80, 37, 81, 37}, 2},
    {'H', {72, 28, 72, 29}, 3},
    {'K', {103, 37, 104, 37}, 2},
    {'K', {94, 27, 94, 28}, 3},
    {'L', {15, 42, 16, 42}, 0},
    {'L', {25, 52, 25, 53}, 1},
    {'G', {38, 42, 39, 42}, 0},
    {'G', {47, 50, 47, 51}, 1},
    {'J', {80, 42, 81, 42}, 0},
    {'J', {72, 50, 72, 51}, 3},
};
const int CAMPUS_DOOR_COUNT = (int)(sizeof(CAMPUS_DOORS) / sizeof(CAMPUS_DOORS[0]));

/* Props: hedges, buses, cars, benches, tree trunks. */
const PropDef CAMPUS_PROPS[] = {
    /* Walkway hedges (block movement, do not block bullets, 30% absorb) */
    /* Gaps at (26,27-28), (26,52-53) and (93,27-28) face the F-east, L-east and
     * K-west doors, so those doors can be reached from the walkways. */
    {"hedge_walkway_west_n", {26, 18, 26, 26}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_west_n_b",{26, 29, 26, 37}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_west_s", {26, 42, 26, 51}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_west_s_b",{26, 54, 26, 61}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_west_n2",{29, 18, 29, 37}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_west_s2",{29, 42, 29, 61}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_east_n", {90, 18, 90, 37}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_east_s", {90, 42, 90, 61}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_east_n2",{93, 18, 93, 26}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_east_n2b",{93, 29, 93, 37}, TILE_HEDGE, true, false, 30, false},
    {"hedge_walkway_east_s2",{93, 42, 93, 61}, TILE_HEDGE, true, false, 30, false},

    /* Plaza hedge planters (gaps at y 49-51) */
    {"plaza_hedge_w_n", {48, 42, 49, 48}, TILE_HEDGE, true, false, 30, false},
    {"plaza_hedge_w_s", {48, 52, 49, 60}, TILE_HEDGE, true, false, 30, false},
    {"plaza_hedge_e_n", {70, 42, 71, 48}, TILE_HEDGE, true, false, 30, false},
    {"plaza_hedge_e_s", {70, 52, 71, 60}, TILE_HEDGE, true, false, 30, false},

    /* Front apron hedge line on y=64 with gates at 16-17, 58-61, 102-103 */
    {"front_hedge_a", {5, 64, 15, 64}, TILE_HEDGE, true, false, 30, false},
    {"front_hedge_b", {18, 64, 57, 64}, TILE_HEDGE, true, false, 30, false},
    {"front_hedge_c", {62, 64, 101, 64}, TILE_HEDGE, true, false, 30, false},
    {"front_hedge_d", {104, 64, 114, 64}, TILE_HEDGE, true, false, 30, false},

    /* Buses (solid, block bullets) */
    {"bus_top_1",    {10, 2, 15, 3}, TILE_BUS, true, true, 0, true},
    {"bus_top_2",    {34, 2, 39, 3}, TILE_BUS, true, true, 0, true},
    {"bus_top_3",    {70, 2, 75, 3}, TILE_BUS, true, true, 0, true},
    {"bus_top_4",    {96, 2, 101, 3}, TILE_BUS, true, true, 0, true},
    {"bus_bottom_1", {40, 68, 45, 69}, TILE_BUS, true, true, 0, true},
    {"bus_bottom_2", {84, 68, 89, 69}, TILE_BUS, true, true, 0, true},

    /* Cars (2x1), solid, block bullets */
    {"car_1",  {20, 4, 21, 4}, TILE_CAR, true, true, 0, true},
    {"car_2",  {52, 1, 53, 1}, TILE_CAR, true, true, 0, true},
    {"car_3",  {84, 4, 85, 4}, TILE_CAR, true, true, 0, true},
    {"car_4",  {108, 2, 109, 2}, TILE_CAR, true, true, 0, true},
    {"car_5",  {2, 20, 2, 21}, TILE_CAR, true, true, 0, true},
    {"car_6",  {117, 30, 117, 31}, TILE_CAR, true, true, 0, true},
    {"car_7",  {2, 56, 2, 57}, TILE_CAR, true, true, 0, true},
    {"car_8",  {117, 55, 117, 56}, TILE_CAR, true, true, 0, true},
    {"car_9",  {24, 68, 25, 68}, TILE_CAR, true, true, 0, true},
    {"car_10", {100, 69, 101, 69}, TILE_CAR, true, true, 0, true},

    /* Benches on plaza at step bands (solid, low cover) */
    {"bench_1", {52, 45, 52, 45}, TILE_BENCH, true, false, 30, true},
    {"bench_2", {60, 45, 60, 45}, TILE_BENCH, true, false, 30, true},
    {"bench_3", {67, 45, 67, 45}, TILE_BENCH, true, false, 30, true},
    {"bench_4", {52, 56, 52, 56}, TILE_BENCH, true, false, 30, true},
    {"bench_5", {60, 56, 60, 56}, TILE_BENCH, true, false, 30, true},
    {"bench_6", {67, 56, 67, 56}, TILE_BENCH, true, false, 30, true},
};
const int CAMPUS_PROP_COUNT = (int)(sizeof(CAMPUS_PROPS) / sizeof(CAMPUS_PROPS[0]));

/* Fixed/random player spawn points (A2.5). */
const SpawnPointDef CAMPUS_SPAWN_POINTS[] = {
    {3, 10, "west_north_road"},
    {3, 60, "west_south_road"},
    {116, 10, "east_north_road"},
    {116, 60, "east_south_road"},
    {20, 16, "near_f_service"},
    {100, 16, "near_k_service"},
    {59, 40, "plaza_center"},
    {27, 50, "west_walkway"},
    {92, 50, "east_walkway"},
    {40, 63, "south_apron_west"},
    {80, 63, "south_apron_east"},
    {59, 63, "south_gate"},
};
const int CAMPUS_SPAWN_POINT_COUNT = (int)(sizeof(CAMPUS_SPAWN_POINTS) / sizeof(CAMPUS_SPAWN_POINTS[0]));

/* Trees: front-lawn row + 12 scattered. */
const TreeDef CAMPUS_TREES[] = {
    /* Front lawn row y=7 every 5 tiles x=8,13,...,113 */
    {8,7},{13,7},{18,7},{23,7},{28,7},{33,7},{38,7},{43,7},{48,7},{53,7},{58,7},{63,7},
    {68,7},{73,7},{78,7},{83,7},{88,7},{93,7},{98,7},{103,7},{108,7},{113,7},

    /* 12 scattered at walkway ends and plaza corners */
    {27, 16}, {92, 16}, /* walkway/service ends */
    {27, 62}, {92, 62}, /* walkway/apron ends */
    {46, 34}, {73, 34}, /* plaza top corners */
    {46, 61}, {73, 61}, /* plaza bottom corners */
    {10, 63}, {110, 63}, /* apron corners */
    {59, 12}, {59, 68}, /* central accents */
};
const int CAMPUS_TREE_COUNT = (int)(sizeof(CAMPUS_TREES) / sizeof(CAMPUS_TREES[0]));
