#include "map.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "campus_layout.h"

static bool building_tile_is_chamfered(const BuildingDef *b, int tx, int ty) {
    int dx = tx - b->footprint.x0;
    int dy = ty - b->footprint.y0;
    int w = b->footprint.x1 - b->footprint.x0;
    int h = b->footprint.y1 - b->footprint.y0;

    if (b->chamfer_nw > 0 && (dx + dy) < b->chamfer_nw) return true;
    if (b->chamfer_ne > 0 && ((w - dx) + dy) < b->chamfer_ne) return true;
    if (b->chamfer_sw > 0 && (dx + (h - dy)) < b->chamfer_sw) return true;
    if (b->chamfer_se > 0 && ((w - dx) + (h - dy)) < b->chamfer_se) return true;
    return false;
}

static void paint_rect(Map *map, RectI r, Tile tile) {
    for (int y = r.y0; y <= r.y1; y++) {
        for (int x = r.x0; x <= r.x1; x++) {
            if (map_in_bounds(map, x, y)) {
                map_set_tile(map, x, y, tile);
            }
        }
    }
}

static void paint_zone(Map *map, const ZoneDef *z) {
    Tile t = map_make_tile(z->fill);
    t.speed_factor = z->speed_factor;
    if (z->no_spawn) t.no_spawn = true;
    /* Preserve semantic for step/plaza types */
    if (z->fill == TILE_PLAZA_STEP) {
        t.speed_factor = 0.85f;
        t.no_spawn = true;
    }
    paint_rect(map, z->rect, t);
}

static void paint_building(Map *map, const BuildingDef *b) {
    Tile wall = map_make_tile(TILE_BUILDING);
    wall.no_spawn = true;
    for (int y = b->footprint.y0; y <= b->footprint.y1; y++) {
        for (int x = b->footprint.x0; x <= b->footprint.x1; x++) {
            if (!map_in_bounds(map, x, y)) continue;
            if (building_tile_is_chamfered(b, x, y)) continue;
            map_set_tile(map, x, y, wall);
        }
    }
}

static void apply_doors(Map *map) {
    for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
        const DoorDef *d = &CAMPUS_DOORS[i];
        Tile door = map_make_tile(TILE_DOOR_TRIGGER);
        door.no_spawn = true;
        paint_rect(map, d->rect, door);
    }
}

static void apply_props(Map *map) {
    for (int i = 0; i < CAMPUS_PROP_COUNT; i++) {
        const PropDef *p = &CAMPUS_PROPS[i];
        Tile t = map_make_tile(p->type);
        t.solid = p->solid;
        t.blocks_bullets = p->blocks_bullets;
        t.absorb_chance = p->absorb_chance;
        t.no_spawn = p->no_spawn;
        paint_rect(map, p->rect, t);
    }
}

static void apply_trees(Map *map) {
    for (int i = 0; i < CAMPUS_TREE_COUNT; i++) {
        int x = CAMPUS_TREES[i].tx;
        int y = CAMPUS_TREES[i].ty;
        if (!map_in_bounds(map, x, y)) continue;
        Tile t = map_make_tile(TILE_TREE_TRUNK);
        t.no_spawn = true;
        map_set_tile(map, x, y, t);
    }
}

static void mark_no_spawn_around_buses(Map *map) {
    for (int i = 0; i < CAMPUS_PROP_COUNT; i++) {
        const PropDef *p = &CAMPUS_PROPS[i];
        if (p->type != TILE_BUS) continue;
        for (int y = p->rect.y0 - 3; y <= p->rect.y1 + 3; y++) {
            for (int x = p->rect.x0 - 3; x <= p->rect.x1 + 3; x++) {
                if (!map_in_bounds(map, x, y)) continue;
                Tile *t = &map->tiles[map_index(map, x, y)];
                /* only mark road/grass/concrete tiles as no-spawn; don't alter buildings */
                if (t->type == TILE_ROAD || t->type == TILE_GRASS || t->type == TILE_CONCRETE || t->type == TILE_SAND) {
                    t->no_spawn = true;
                }
            }
        }
    }
}

static void mark_door_no_spawn(Map *map) {
    for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
        const DoorDef *d = &CAMPUS_DOORS[i];
        for (int y = d->rect.y0; y <= d->rect.y1; y++) {
            for (int x = d->rect.x0; x <= d->rect.x1; x++) {
                if (!map_in_bounds(map, x, y)) continue;
                map->tiles[map_index(map, x, y)].no_spawn = true;
            }
        }
    }
}

static void export_ascii(const Map *map) {
    /* Optional ASCII export for debugging/report reference. */
    FILE *f = fopen("assets/maps/campus/campus.txt", "w");
    if (!f) return;

    for (int y = 0; y < map->height_tiles; y++) {
        for (int x = 0; x < map->width_tiles; x++) {
            const Tile *t = map_tile_at_grid(map, x, y);
            char c = '?';
            switch ((TileType)t->type) {
                case TILE_GRASS: c = '.'; break;
                case TILE_ROAD: c = 'R'; break;
                case TILE_CONCRETE: c = ','; break;
                case TILE_PLAZA: c = 'P'; break;
                case TILE_PLAZA_STEP: c = 's'; break;
                case TILE_SAND: c = ':'; break;
                case TILE_BUILDING: c = '#'; break;
                case TILE_HEDGE: c = 'H'; break;
                case TILE_TREE_TRUNK: c = 'T'; break;
                case TILE_BENCH: c = 'b'; break;
                case TILE_BUS: c = 'B'; break;
                case TILE_CAR: c = 'C'; break;
                case TILE_DOOR_TRIGGER: c = 'D'; break;
                case TILE_WATER: c = '~'; break;
                default: c = '?'; break;
            }
            fputc(c, f);
        }
        fputc('\n', f);
    }
    fclose(f);
}

void campus_map_build(Map *map) {
    if (!map) return;

    map_init(map, CAMPUS_W_TILES, CAMPUS_H_TILES, "Campus");

    /* 1) grass base already done by map_clear */
    /* 2) roads/paths/corridor/plaza zones in data order */
    for (int i = 0; i < CAMPUS_ZONE_COUNT; i++) {
        paint_zone(map, &CAMPUS_ZONES[i]);
    }

    /* 3) buildings (with chamfers) */
    for (int i = 0; i < CAMPUS_BUILDING_COUNT; i++) {
        paint_building(map, &CAMPUS_BUILDINGS[i]);
    }

    /* 4) hedges/props */
    apply_props(map);

    /* 5) tree trunks as solid tiles */
    apply_trees(map);

    /* 6) doors cut into buildings */
    apply_doors(map);

    /* No-spawn rules */
    mark_no_spawn_around_buses(map);
    mark_door_no_spawn(map);

    /* Optional debug export (ignored if path not writable). */
    export_ascii(map);
}

static void draw_building_label_and_fins(const BuildingDef *b) {
    int px = b->footprint.x0 * TILE;
    int py = b->footprint.y0 * TILE;
    int pw = (b->footprint.x1 - b->footprint.x0 + 1) * TILE;
    int ph = (b->footprint.y1 - b->footprint.y0 + 1) * TILE;

    /* Fin stripes along long edges (visual) */
    Color fin = (Color){140, 58, 42, 255};
    for (int x = b->footprint.x0; x <= b->footprint.x1; x += 2) {
        DrawRectangle(x * TILE + 6, b->footprint.y0 * TILE, 4, 10, fin);
        DrawRectangle(x * TILE + 6, (b->footprint.y1 + 1) * TILE - 10, 4, 10, fin);
    }
    for (int y = b->footprint.y0; y <= b->footprint.y1; y += 2) {
        DrawRectangle(b->footprint.x0 * TILE, y * TILE + 6, 10, 4, fin);
        DrawRectangle((b->footprint.x1 + 1) * TILE - 10, y * TILE + 6, 10, 4, fin);
    }

    /* Roof highlight band */
    DrawRectangleLines(px + 4, py + 4, pw - 8, ph - 8, (Color){245, 225, 210, 70});

    /* Big letter */
    char label[2] = {b->id, '\0'};
    int font_size = 52;
    int tw = MeasureText(label, font_size);
    DrawText(label, px + (pw - tw) / 2, py + (ph - font_size) / 2 - 6, font_size, (Color){255, 245, 235, 230});

    /* Small name plate near center-bottom */
    int name_size = 10;
    int nw = MeasureText(b->name, name_size);
    if (nw < pw - 10) {
        DrawText(b->name, px + (pw - nw) / 2, py + ph / 2 + 24, name_size, (Color){255, 240, 225, 180});
    }
}

static void draw_door_signs(void) {
    for (int i = 0; i < CAMPUS_DOOR_COUNT; i++) {
        const DoorDef *d = &CAMPUS_DOORS[i];
        int cx = ((d->rect.x0 + d->rect.x1 + 1) * TILE) / 2;
        int cy = ((d->rect.y0 + d->rect.y1 + 1) * TILE) / 2;
        /* Green sign plate */
        DrawRectangle(cx - 14, cy - 10, 28, 20, (Color){45, 110, 55, 230});
        DrawRectangleLines(cx - 14, cy - 10, 28, 20, (Color){220, 245, 220, 220});
        char label[2] = {d->building_id, '\0'};
        DrawText(label, cx - 6, cy - 8, 18, RAYWHITE);
    }
}

void campus_map_draw_overlays(const Map *map, Camera2D camera) {
    (void)camera;
    if (!map) return;

    /* Covered cross-corridor roof overlay (semi-transparent) */
    DrawRectangle(5 * TILE, 38 * TILE, (114 - 5 + 1) * TILE, (41 - 38 + 1) * TILE, (Color){90, 90, 95, 45});
    /* Corridor columns */
    for (int x = 6; x <= 114; x += 6) {
        /* skip when door trigger exists? (none on corridor row, but keep safe) */
        const Tile *t1 = map_tile_at_grid(map, x, 38);
        const Tile *t2 = map_tile_at_grid(map, x, 41);
        if (t1 && t1->type != TILE_DOOR_TRIGGER) {
            DrawRectangle(x * TILE + 8, 38 * TILE + 6, 16, 16, (Color){120, 70, 55, 220});
        }
        if (t2 && t2->type != TILE_DOOR_TRIGGER) {
            DrawRectangle(x * TILE + 8, 41 * TILE + 10, 16, 16, (Color){120, 70, 55, 220});
        }
    }

    /* Building labels / fins */
    for (int i = 0; i < CAMPUS_BUILDING_COUNT; i++) {
        draw_building_label_and_fins(&CAMPUS_BUILDINGS[i]);
    }

    /* Door sign plates */
    draw_door_signs();
}

void campus_map_draw_canopies(const Map *map, Camera2D camera) {
    if (!map) return;
    /* Tree canopies drawn after actors. */
    Vector2 top_left = GetScreenToWorld2D((Vector2){0, 0}, camera);
    Vector2 bottom_right = GetScreenToWorld2D((Vector2){(float)GetScreenWidth(), (float)GetScreenHeight()}, camera);
    int margin = 2 * TILE;
    float min_x = top_left.x - margin;
    float max_x = bottom_right.x + margin;
    float min_y = top_left.y - margin;
    float max_y = bottom_right.y + margin;

    for (int i = 0; i < CAMPUS_TREE_COUNT; i++) {
        float cx = (float)(CAMPUS_TREES[i].tx * TILE + TILE / 2);
        float cy = (float)(CAMPUS_TREES[i].ty * TILE + TILE / 2);
        if (cx < min_x || cx > max_x || cy < min_y || cy > max_y) continue;

        /* Canopy */
        DrawCircle((int)cx, (int)cy, 26.0f, (Color){40, 105, 38, 150});
        DrawCircle((int)cx - 6, (int)cy - 4, 18.0f, (Color){55, 130, 50, 130});
        DrawCircle((int)cx + 8, (int)cy + 5, 16.0f, (Color){30, 90, 30, 120});
    }
}
