#ifndef UI_H
#define UI_H

/*
 * Small immediate-mode UI toolkit (STAGE 10).
 *
 * Conventions:
 *   - Drawing helpers only draw; input is handled in scene update functions
 *     with the ui_nav_* / ui_mouse_* helpers so every menu works with both
 *     mouse and keyboard, and a click is never processed twice.
 *   - Text helpers that take a box shrink the font (down to UI_FONT_MIN) and
 *     then truncate with "..." so text never spills out of its box.
 */

#include <stdbool.h>
#include "raylib.h"

#define UI_COLOR_BG          ((Color){18, 22, 28, 255})
#define UI_COLOR_PANEL       ((Color){0, 0, 0, 150})
#define UI_COLOR_PANEL2      ((Color){20, 26, 34, 210})
#define UI_COLOR_ROW         ((Color){0, 0, 0, 90})
#define UI_COLOR_BORDER      ((Color){70, 75, 85, 200})
#define UI_COLOR_ACCENT      ((Color){181, 82, 59, 255})   /* #B5523B brick-red */
#define UI_COLOR_ACCENT_SOFT ((Color){181, 82, 59, 90})
#define UI_COLOR_GREEN       ((Color){59, 181, 74, 255})   /* #3BB54A campus-green ("completed") */
#define UI_COLOR_GREEN_SOFT  ((Color){59, 181, 74, 70})
#define UI_COLOR_TEXT        ((Color){235, 238, 242, 255})
#define UI_COLOR_MUTED       ((Color){160, 170, 180, 255})
#define UI_COLOR_LOCKED      ((Color){130, 130, 140, 255})
#define UI_COLOR_GOLD        ((Color){255, 220, 120, 255})
#define UI_COLOR_DANGER      ((Color){225, 95, 80, 255})

#define UI_FONT_MIN 10

typedef enum UiAlign {
    UI_ALIGN_LEFT = 0,
    UI_ALIGN_CENTER,
    UI_ALIGN_RIGHT
} UiAlign;

typedef struct UiListItem {
    const char *label;
    const char *right;
    bool selected;
    bool disabled;
    bool completed; /* green */
} UiListItem;

/* ---- Panels / backgrounds ------------------------------------------------ */
void ui_draw_screen_bg(void);
void ui_draw_dim(unsigned char alpha);
void ui_draw_panel(Rectangle r, Color bg, Color border);

/* ---- Text ------------------------------------------------------------------ */
/* Largest font size <= size (>= UI_FONT_MIN) at which text fits max_w. */
int  ui_fit_font(const char *text, int max_w, int size);
/* Draws text inside box (vertically centred), shrinking/truncating to fit. */
void ui_draw_text_box(const char *text, Rectangle box, int size, UiAlign align, Color color);
/* Draws text centred horizontally on screen at y (fits to screen width). */
void ui_draw_text_center(const char *text, int y, int font_size, Color color);
/* Word-wraps text inside box; returns the y just below the last line drawn. */
int  ui_draw_text_wrapped(const char *text, Rectangle box, int size, int line_gap, Color color);
void ui_draw_title(const char *title, const char *subtitle);
void ui_draw_footer_hint(const char *text);
void ui_draw_toast(const char *text, float timer, int y);

/* ---- Widgets (draw only) ---------------------------------------------------- */
void ui_draw_button(Rectangle r, const char *label, bool selected, bool disabled);
void ui_draw_list_row(Rectangle r, const UiListItem *item);
/* Pill-shaped status label. Returns the badge rectangle actually drawn. */
Rectangle ui_draw_badge(float x, float y, const char *text, int size, Color fill, Color text_color, UiAlign anchor);
void ui_draw_progress(Rectangle r, float t, Color fill, Color back);
void ui_draw_pips(float x, float y, int filled, int total, float pip_size, Color on, Color off);

/* ---- Layout -------------------------------------------------------------------- */
Rectangle ui_center_rect(float w, float h, float y);
/* Content frame centred horizontally: width min(max_w, screen_w - 2*margin). */
Rectangle ui_frame(float max_w, float top, float height);
/* Vertical stack of equally sized items centred on cx. */
void ui_stack_rects(Rectangle *out, int count, float cx, float top, float w, float h, float gap);

/* ---- Input ----------------------------------------------------------------------- */
bool ui_point_in_rect(Vector2 p, Rectangle r);
bool ui_mouse_in(Rectangle r);
bool ui_mouse_clicked(Rectangle r);
bool ui_mouse_moved(void);
/* Index of the rect under the mouse, or -1. */
int  ui_hit_index(const Rectangle *rects, int count);
/* Up/Down (W/S) with wrap, skipping disabled entries (disabled may be NULL). */
bool ui_nav_vertical(int *selected, int count, const bool *disabled);
/* Left/Right (A/D): returns -1, 0 or +1. */
int  ui_nav_horizontal(void);
bool ui_key_accept(void);
bool ui_key_back(void);

/*
 * Standard button-stack behaviour: keyboard navigation, mouse hover selects
 * (only when the mouse moves, so it doesn't fight the keyboard), click or
 * Enter/Space activates. Returns the activated index or -1.
 */
int  ui_menu_update(int *selected, const Rectangle *rects, const bool *disabled, int count);
void ui_menu_draw(const Rectangle *rects, const char *const *labels, const bool *disabled, int count, int selected);

#endif /* UI_H */
