/*
 * port_options.c - the Options menu (Game Setup > Options) and its
 * controller / keyboard remapping screens.
 *
 * Built only from the game's own dialog box, font and cursor, laid out like
 * the original menus: label at the left, current value at the right.
 * Left/right (or confirm) changes a value; Esc / B goes back.
 */
#include "dn1.h"
#include "port.h"
#include <stdio.h>
#include <string.h>

void ui_box(int x, int row, int h);
void ui_text(const char *s, int x, int row);
void save_keys(const char *name);
void ui_wait_cursor(int x, int row);

#define KEY_CANCEL 0x01
enum { K0 = 0xE0 };          /* item keys: not real scancodes, only returned on confirm */

/* ---------------------------------------------------------------- names */
static const char *key_name(uint8_t sc)
{
    static char buf[8];
    static const char *const row1 = "1234567890-=";
    static const char *const row2 = "QWERTYUIOP[]";
    static const char *const row3 = "ASDFGHJKL;'`";
    static const char *const row4 = "\\ZXCVBNM,./";
    if (sc >= 0x02 && sc <= 0x0D) { buf[0] = row1[sc - 0x02]; buf[1] = 0; return buf; }
    if (sc >= 0x10 && sc <= 0x1B) { buf[0] = row2[sc - 0x10]; buf[1] = 0; return buf; }
    if (sc >= 0x1E && sc <= 0x29) { buf[0] = row3[sc - 0x1E]; buf[1] = 0; return buf; }
    if (sc >= 0x2B && sc <= 0x35) { buf[0] = row4[sc - 0x2B]; buf[1] = 0; return buf; }
    if (sc >= 0x3B && sc <= 0x44) { snprintf(buf, sizeof buf, "F%d", sc - 0x3A); return buf; }
    switch (sc) {
    case 0x01: return "Esc";    case 0x0E: return "Bksp";   case 0x0F: return "Tab";
    case 0x1C: return "Enter";  case 0x1D: return "Ctrl";   case 0x2A: return "LShift";
    case 0x36: return "RShift"; case 0x38: return "Alt";    case 0x39: return "Space";
    case 0x3A: return "Caps";   case 0x47: return "Home";   case 0x48: return "Up";
    case 0x49: return "PgUp";   case 0x4B: return "Left";   case 0x4D: return "Right";
    case 0x4F: return "End";    case 0x50: return "Down";   case 0x51: return "PgDn";
    case 0x52: return "Ins";    case 0x53: return "Del";
    case 0x37: return "Pad *";  case 0x4A: return "Pad -";  case 0x4C: return "Pad 5";
    case 0x4E: return "Pad +";  case 0x45: return "NumLk";  case 0x46: return "ScrLk";
    }
    snprintf(buf, sizeof buf, "#%02X", sc);
    return buf;
}

static const char *btn_label(int b)
{
    static const char *const n[] = { "A", "B", "X", "Y", "Back", "Guide", "Start", "L3", "R3",
                                     "LB", "RB", "D-Up", "D-Down", "D-Left", "D-Right" };
    return (b >= 0 && b < (int)(sizeof n / sizeof n[0])) ? n[b] : "-";
}

/* ---------------------------------------------------------------- layout:
 * the dialog box is 13 tiles wide; its inside spans byte columns x+2..x+23 */
static void frame_at(int x, const char *title, int title_row)
{
    WRITE_MODE_LATCH();
    ui_box(x, 2, 8);
    WRITE_MODE_NORMAL();
    ui_text(title, x + 2 + (22 - (int)strlen(title)) / 2, title_row);
}
static void frame(int x, const char *title) { frame_at(x, title, 7); }
static void row(int x, int r, const char *label, const char *value)
{
    ui_text(label, x + 4, r);
    if (value) ui_text(value, x + 24 - (int)strlen(value), r);
}
static void centre(int x, int r, const char *s) { ui_text(s, x + 2 + (22 - (int)strlen(s)) / 2, r); }

static void items(MenuItem *it, const int *rows, int n, int x)
{
    int i;
    for (i = 0; i < n; i++) { it[i].col = (uint8_t)(x + 2); it[i].row = (uint8_t)rows[i]; it[i].key = (uint8_t)(K0 + i); }
}
/* run the cursor; returns -1 back, otherwise the row index with *dir set to
 * -1 / +1 for left / right and 0 for confirm */
static int choose(const MenuItem *it, int n, int *sel, int *dir)
{
    for (;;) {
        uint8_t sc;
        ui_select(it, n, sel);
        sc = last_scancode;
        if (sc == KEY_CANCEL) return -1;
        if (sc == 0x4B) { *dir = -1; return *sel; }
        if (sc == 0x4D) { *dir = +1; return *sel; }
        if (sc >= K0 && sc < K0 + n) { *dir = 0; return sc - K0; }
    }
}

static void save_cfg(void) { cfg_save(game_path(PORT_CFG_FILE)); }

/* ---------------------------------------------------------------- keyboard */
static void keyboard_menu(int x)
{
    static const char *const act[9] = { "Up", "Down", "Left", "Right", "Fire", "Jump", "Quicksave", "Quickload", "HUD toggle" };
    static const int rows[11] = { 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    MenuItem it[11];
    int sel = 0, dir, i, k;
    items(it, rows, 11, x);
    for (;;) {
        frame(x, "Keyboard");
        for (i = 0; i < 6; i++) row(x, rows[i], act[i], key_name(key_bind[i]));
        row(x, rows[6], act[6], key_name(cfg.key_qsave));
        row(x, rows[7], act[7], key_name(cfg.key_qload));
        row(x, rows[8], act[8], key_name(cfg.key_hud));
        row(x, 18, "Defaults", NULL);
        row(x, 19, "Done", NULL);
        k = choose(it, 11, &sel, &dir);
        if (k < 0 || k == 10) return;
        if (k == 9) {                                   /* the EXE's own initial bindings */
            for (i = 0; i < 6; i++) key_bind[i] = ds_u8((uint16_t)(0x02F4 + i));
            save_keys(ds_str(0x0AB2));
            cfg.key_qsave = 0x3F; cfg.key_qload = 0x43; cfg.key_hud = 0x0F;
            save_cfg();
            continue;
        }
        if (dir) continue;
        frame(x, "Keyboard");
        centre(x, 10, "Press a key for");
        centre(x, 11, act[k]);
        centre(x, 13, "Esc cancels");
        pf_present();
        {
            int prev = ui_context;
            ui_context = UI_CTX_CAPTURE;
            last_scancode = 0;
            while (last_scancode == 0 || (last_scancode & 0x80)) { if (last_scancode & 0x80) last_scancode = 0; pf_service(); }
            ui_context = prev;
        }
        if (last_scancode != KEY_CANCEL) {
            uint8_t sc = last_scancode, *slot[9], old;
            for (i = 0; i < 6; i++) slot[i] = &key_bind[i];
            slot[6] = &cfg.key_qsave; slot[7] = &cfg.key_qload; slot[8] = &cfg.key_hud;
            old = *slot[k];
            for (i = 0; i < 9; i++) if (i != k && *slot[i] == sc) *slot[i] = old;   /* swap */
            *slot[k] = sc;
            save_keys(ds_str(0x0AB2));                  /* KEYS.DN1, as the original's own screen does */
            save_cfg();                                 /* quicksave keys live in TECHBOT.CFG */
        }
        last_scancode = 0;
    }
}

/* ---------------------------------------------------------------- controller */
static void controller_menu(int x)
{
    static const char *const act[PADACT_COUNT] = { "Up", "Down", "Left", "Right", "Fire", "Jump",
                                                   "Menu", "Back", "Quicksave", "Quickload" };
    static const int rows[13] = { 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    MenuItem it[13];
    int sel = 0, dir, i, k;
    char v[24];
    items(it, rows, 13, x);
    for (;;) {
        WRITE_MODE_LATCH();
        ui_box(x, 2, 8);
        WRITE_MODE_NORMAL();
        centre(x, 6, pf_pad_connected() ? "Controller" : "Controller (none)");
        for (i = 0; i < PADACT_COUNT; i++) {
            if (cfg.pad_alt[i] >= 0) snprintf(v, sizeof v, "%s / %s", btn_label(cfg.pad[i]), btn_label(cfg.pad_alt[i]));
            else                     snprintf(v, sizeof v, "%s", btn_label(cfg.pad[i]));
            row(x, rows[i], act[i], v);
        }
        snprintf(v, sizeof v, "%d%%", (int)((long)cfg.deadzone * 100 / 32767));
        row(x, 17, "Deadzone", v);
        row(x, 18, "Defaults", NULL);
        row(x, 19, "Done", NULL);
        k = choose(it, 13, &sel, &dir);
        if (k < 0 || k == 12) { save_cfg(); return; }
        if (k == 10) {
            cfg.deadzone += (dir < 0 ? -2000 : 2000);
            if (cfg.deadzone < 2000) cfg.deadzone = 2000;
            if (cfg.deadzone > 30000) cfg.deadzone = 30000;
            continue;
        }
        if (k == 11) { cfg_default_pad(); continue; }
        if (dir) continue;
        frame(x, "Controller");
        centre(x, 10, "Press a button for");
        centre(x, 11, act[k]);
        centre(x, 13, "Esc cancels");
        pf_present();
        {
            int prev = ui_context, b = -1;
            long waited = 0;
            ui_context = UI_CTX_CAPTURE;
            pf_pad_capture();                           /* forget the press that opened this */
            last_scancode = 0;
            while (b < 0 && last_scancode != KEY_CANCEL && waited < 8000) {
                pf_delay_ms(10); waited += 10;
                b = pf_pad_capture();
            }
            ui_context = prev;
            if (b >= 0) {
                for (i = 0; i < PADACT_COUNT; i++) {
                    if (i == k) continue;
                    if (cfg.pad[i] == b) cfg.pad[i] = cfg.pad[k];     /* swap with the old owner */
                    if (cfg.pad_alt[i] == b) cfg.pad_alt[i] = PAD_NONE;
                }
                cfg.pad[k] = b;
                cfg.pad_alt[k] = PAD_NONE;
            }
        }
        last_scancode = 0;
    }
}

/* ---------------------------------------------------------------- episode select
 * Lists the episodes whose EXE is in the folder, by the names the game's own
 * ordering screen gives them ("Episode TWO:    Mission: Moonbase" - every
 * episode's EXE has all three lines). */
static void episode_name(int e, char *out, size_t n)
{
    static const uint16_t line[3] = { 0x1732, 0x175B, 0x1784 };   /* DN1 offsets */
    const char *s = strchr(ds_str(line[e - 1]), ':');
    size_t k;
    if (!s) { snprintf(out, n, "Episode %d", e); return; }
    for (s++; *s == ' '; s++) ;
    snprintf(out, n, "%s", s);
    for (k = strlen(out); k > 0 && (out[k - 1] == ' ' || out[k - 1] == '!'); k--) out[k - 1] = 0;
}

int ui_episode_select(int x)
{
    MenuItem it[3];
    int ep_of[3], n = 0, e, sel = 0, dir, k;
    char name[40];
    /* laid out like the main menu it replaces on screen */
    WRITE_MODE_LATCH();
    ui_box(x, 2, 8);
    WRITE_MODE_NORMAL();
    centre(x, 6, "EPISODE SELECT");
    centre(x, 7, "--------------");
    for (e = 1; e <= 3; e++) {
        if (!episode_available(e)) continue;
        episode_name(e, name, sizeof name);
        name[21] = 0;                                    /* the box holds 21 characters here */
        ui_text(name, x + 3, 9 + n);
        it[n].col = (uint8_t)(x + 2); it[n].row = (uint8_t)(9 + n); it[n].key = (uint8_t)(K0 + n);
        if (e == episode) sel = n;
        ep_of[n++] = e;
    }
    for (;;) {
        k = choose(it, n, &sel, &dir);
        if (k < 0) { last_scancode = 0; return 0; }
        if (dir == 0) { last_scancode = 0; return ep_of[k]; }
    }
}

/* ---------------------------------------------------------------- custom levels
 * The levels and episodes made in Shrapnel in the game folder's LEVELS
 * folder, ten to a page (left / right turn the pages).  Picking one opens it
 * (or restarts in its episode, if its art is another episode's): 1 when it is
 * open and ready to play. */
/* until no key or controller button is down: the press that brought a
 * message up (or its key repeat, or its release) mustn't also close it */
static int any_held(void)
{
    int k;
    for (k = 1; k < 128; k++) if (port_key_held[k]) return 1;
    return joy_present && (pf_joystick_buttons() & 0x30) != 0x30;
}
static void message(int x, const char *a, const char *b, const char *c)
{
    frame_at(x, "USER LEVELS", 6);
    centre(x, 7, "-----------");
    if (a) centre(x, 10, a);
    if (b) centre(x, 11, b);
    if (c) centre(x, 12, c);
    SPIN_WHILE(any_held());
    ui_wait_cursor(x + 0x18, 0x12);
    last_scancode = 0;
}
int ui_pick_pack(int x)
{
    static PackInfo list[200];
    int n = pack_list(list, 200), page = 0, sel = 0, dir, k;
    if (n == 0) {
        message(x, "None yet. Put levels", "made in Shrapnel in the", "LEVELS folder.");
        return 0;
    }
    for (;;) {
        MenuItem it[10];
        int first = page * 10, m = n - first < 10 ? n - first : 10, i;
        char line[40];
        frame_at(x, "USER LEVELS", 6);
        centre(x, 7, "-----------");
        for (i = 0; i < m; i++) {
            const PackInfo *p = &list[first + i];
            if (p->levels > 1) snprintf(line, sizeof line, "%.16s (%d)", p->name, p->levels);
            else snprintf(line, sizeof line, "%.21s", p->name);
            ui_text(line, x + 3, 8 + i);
            it[i].col = (uint8_t)(x + 2); it[i].row = (uint8_t)(8 + i); it[i].key = (uint8_t)(K0 + i);
        }
        if (n > 10) {
            snprintf(line, sizeof line, "< page %d of %d >", page + 1, (n + 9) / 10);
            centre(x, 18, line);
        }
        if (sel >= m) sel = m - 1;
        k = choose(it, m, &sel, &dir);
        if (k < 0) { last_scancode = 0; return 0; }
        if (dir) { page = (page + dir + (n + 9) / 10) % ((n + 9) / 10); continue; }
        {
            const PackInfo *p = &list[first + k];
            char err[1200];
            if (!episode_available(p->episode)) {
                snprintf(line, sizeof line, "DN%d.EXE", p->episode);
                message(x, "It needs episode", p->episode == 2 ? "two's art:" : p->episode == 3 ? "three's art:" : "one's art:", line);
                continue;
            }
            if (p->episode != episode) { port_switch_pack(p->path); return 0; }
            if (!pack_open(p->path, err, sizeof err)) { message(x, "That file can't", "be played:", "is it damaged?"); continue; }
            last_scancode = 0;
            return 1;
        }
    }
}

/* ---------------------------------------------------------------- patches
 * Game setup > Patches: the patches in the game folder's PATCHES folder, each
 * switched on or off (confirm, left or right).  Every one switched on applies
 * in Enhanced mode, in this order (a later one wins where two change the same
 * cell); a change shows the next time a level starts. */
static void patch_message(int x, const char *a, const char *b, const char *c)
{
    frame_at(x, "PATCHES", 6);
    centre(x, 7, "-------");
    if (a) centre(x, 10, a);
    if (b) centre(x, 11, b);
    if (c) centre(x, 12, c);
    SPIN_WHILE(any_held());
    ui_wait_cursor(x + 0x18, 0x12);
    last_scancode = 0;
}
void ui_patches(int x)
{
    static PatchInfo list[100];
    int n = patch_list(list, 100), page = 0, sel = 0, dir, k;
    if (n == 0) {
        patch_message(x, "None yet. Put patches", "made in Shrapnel in the", "PATCHES folder.");
        return;
    }
    for (;;) {
        MenuItem it[9];
        int first = page * 9, m = n - first < 9 ? n - first : 9, i, pages = (n + 8) / 9;
        char line[40];
        frame_at(x, "PATCHES", 6);
        centre(x, 7, "-------");
        for (i = 0; i < m; i++) {
            const PatchInfo *p = &list[first + i];
            snprintf(line, sizeof line, "%.15s", p->name);
            row(x, 8 + i, line, patch_enabled(p->file) ? "On" : "Off");
            it[i].col = (uint8_t)(x + 2); it[i].row = (uint8_t)(8 + i); it[i].key = (uint8_t)(K0 + i);
        }
        if (cfg.mode != MODE_ENHANCED) centre(x, 18, "Enhanced mode only");
        else if (pages > 1) { snprintf(line, sizeof line, "< page %d of %d >", page + 1, pages); centre(x, 18, line); }
        else centre(x, 18, "Applies at level start");
        if (sel >= m) sel = m - 1;
        k = choose(it, m, &sel, &dir);
        if (k < 0) break;
        if (dir && pages > 1) { page = (page + dir + pages) % pages; continue; }   /* (more than a page: left / right turn them) */
        {
            const PatchInfo *p = &list[first + k];
            patch_set_enabled(p->file, !patch_enabled(p->file));
            save_cfg();
        }
    }
    last_scancode = 0;
}

/* ---------------------------------------------------------------- top level */
void ui_options(int x)
{
    /* twelve rows: the title sits higher than in the other screens */
    static const int rows[12] = { 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    MenuItem it[12];
    int sel = 0, dir, k;
    char v[16];
    items(it, rows, 12, x);
    for (;;) {
        frame_at(x, "Options", 6);
        row(x, 8,  "Game mode", cfg.mode == MODE_ENHANCED ? "Enhanced" : "Original");
        row(x, 9,  "Menus", cfg.cursor_menus ? "Cursor" : "Classic");
        /* one row for both: full screen, or a window of that size */
        if (cfg.fullscreen) strcpy(v, "Fullscreen");
        else snprintf(v, sizeof v, "Window x%d", cfg.scale);
        row(x, 10, "Display", v);
        row(x, 11, "Scaling", cfg.scaling == SCALE_NEAREST ? "Nearest" : "Sharp");
        /* smooth motion is an Enhanced-mode feature: Original shows every
         * frame exactly as DN1.EXE drew it */
        {
            static char sm[16];
            if (!cfg.smooth) strcpy(sm, "Off");
            else if (cfg.smooth > 0) snprintf(sm, sizeof sm, "%d fps", cfg.smooth);
            else strcpy(sm, "Display");
            if (cfg.smooth && cfg.mode != MODE_ENHANCED) strcpy(sm, "Enh. only");
            row(x, 12, "Smoothing", sm);
            /* run-ahead (port_ahead.c): with smooth motion only, in Enhanced mode */
            row(x, 13, "Run-ahead", cfg.mode != MODE_ENHANCED ? "Enh. only" : cfg.run_ahead ? "On" : "Off");
        }
        row(x, 14, "Aspect", !cfg.widescreen ? "Classic" : cfg.mode != MODE_ENHANCED ? "Enh. only"
                               : cfg.widescreen == ASPECT_16_9 ? "Wide (16:9)" : "Wide (Fill)");
        row(x, 15, "HUD", !cfg.hud ? "Classic" : cfg.mode != MODE_ENHANCED ? "Enh. only"
                            : cfg.hud == HUD_IMMERSIVE ? "Slim Overlay" : cfg.hud == HUD_OFF ? "Off" : "Slim Fixed");
        row(x, 16, "Sound", !cfg.sound ? "Classic" : cfg.mode != MODE_ENHANCED ? "Enh. only"
                              : cfg.sound == SND_OVERLAP ? "Improved" : "Wacky");
        row(x, 17, "Controller", NULL);
        row(x, 18, "Keyboard", NULL);
        row(x, 19, "Done", NULL);
        k = choose(it, 12, &sel, &dir);
        if (k < 0 || k == 11) break;
        switch (k) {
        case 0:
            cfg.mode = !cfg.mode;
            if (cfg.mode == MODE_ENHANCED) joystick_mode = 0;   /* see dlg_game_setup */
            pf_apply_settings();
            break;
        case 1: cfg.cursor_menus = !cfg.cursor_menus; break;
        case 2:     /* left/right: Window x1 .. x8, Fullscreen; confirm: full screen on/off */
            if (!dir) cfg.fullscreen = !cfg.fullscreen;
            else if (cfg.fullscreen) { cfg.fullscreen = 0; cfg.scale = dir < 0 ? 8 : 1; }
            else {
                cfg.scale += dir;
                if (cfg.scale < 1 || cfg.scale > 8) { cfg.fullscreen = 1; cfg.scale = cfg.scale < 1 ? 1 : 8; }
            }
            pf_apply_settings();
            break;
        case 3: cfg.scaling = !cfg.scaling; break;
        case 5: cfg.run_ahead = !cfg.run_ahead; break;
        case 4: {   /* Off, 30, 60, 120, Display (left/right steps through them) */
            static const int steps[5] = { 0, 30, 60, 120, -1 };
            int i, cur = 4;
            for (i = 0; i < 5; i++) if (steps[i] == cfg.smooth) cur = i;
            cur = (cur + (dir < 0 ? 4 : 1)) % 5;
            cfg.smooth = steps[cur];
            break;
        }
        case 6: {                                   /* Classic -> Wide (16:9) -> Wide (Fill) */
            static const int order[3] = { ASPECT_CLASSIC, ASPECT_16_9, ASPECT_WIDE };
            int k2 = 0;
            while (k2 < 3 && order[k2] != cfg.widescreen) k2++;
            cfg.widescreen = order[(k2 + (dir < 0 ? 2 : 1)) % 3];
            pf_apply_settings();
            break;
        }
        case 7: cfg.hud = (cfg.hud + (dir < 0 ? 3 : 1)) % 4; pf_apply_settings(); break;
        case 8: cfg.sound = (cfg.sound + (dir < 0 ? 2 : 1)) % 3; break;
        case 9: if (!dir) controller_menu(x); break;
        case 10: if (!dir) keyboard_menu(x); break;
        }
        save_cfg();
    }
    save_cfg();
    last_scancode = 0;
}

/* ---------------------------------------------------------------- in play
 * the HUD toggle key: Off <-> the Immersive HUD last used (Immersive or
 * Immersive Alt); nothing with the Classic HUD or in Original mode */
volatile uint8_t port_hud_request;
void port_toggle_hud(void)
{
    static int last = HUD_IMMERSIVE;
    if (cfg.mode != MODE_ENHANCED || cfg.hud == HUD_CLASSIC) return;
    if (cfg.hud == HUD_OFF) cfg.hud = last;
    else { last = cfg.hud; cfg.hud = HUD_OFF; }
    save_cfg();
}
