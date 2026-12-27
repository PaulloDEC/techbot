/*
 * port_ahead.c - run-ahead for smooth motion (Enhanced mode).
 *
 * Smooth motion draws in-between frames while the game waits for its next
 * update (~16 a second).  Without run-ahead it glides from the previous
 * update to the newest one, so the picture is always about one update
 * (~60 ms) behind the game.  With run-ahead, right after each update the
 * next one is worked out as well - from a snapshot of the whole game, with
 * the controls as they are held now - recorded, and thrown away: the game
 * goes back to the snapshot exactly.  Smooth motion then glides from the
 * newest update towards that next one, so what is on screen is the game as
 * it is about to be.
 *
 * When the controls change before the real update comes, the next one is
 * worked out again with the new controls: a press shows within a refresh
 * or two instead of an update or two.  Only a change in the last moments
 * before the update can still differ from the guess, by one update's worth
 * of glide.
 *
 * The extra update is the same code as the real one (simulate(), loop.c)
 * with nothing that reaches outside the game: no sound, no screen updates,
 * no waiting.  An update that wants to wait (a message box, a fade, the
 * death sequence) is given up at that point (port_ahead_abort) and those
 * frames glide as without run-ahead.  It never runs in Original mode, while
 * a demo plays or records, or in Shrapnel's play-tests.
 */
#include "dn1.h"
#include "port.h"
#include <setjmp.h>

void simulate(void);                    /* loop.c */
void update_sparks(void);
void draw_mirrors(void);
void recenter_view(void);

int port_ahead;
static jmp_buf ahead_jb;
static PortState *snap;
static unsigned done_serial = ~0u;      /* the update the guess was made after */
static int done_input = -1;             /* ... and the controls it was made with */

static int controls(void)
{
    return (in_up ? 1 : 0) | (in_down ? 2 : 0) | (in_left ? 4 : 0) | (in_right ? 8 : 0) |
           (in_fire ? 16 : 0) | (in_jump ? 32 : 0);
}

void port_ahead_abort(void) { if (port_ahead) longjmp(ahead_jb, 1); }

static void run_ahead(void)
{
    volatile int ok = 0;
    uint8_t group = dl_group;
    if (!snap) snap = port_state_new();
    if (!snap) return;
    port_state_save(snap);
    port_ahead = 1;
    dl_ahead_begin();
    if (!setjmp(ahead_jb)) {
        /* as the real update does after its wait (loop.c) */
        timer_ticks = 0;
        recenter_view();
        simulate();
        update_sparks();
        draw_mirrors();
        ok = 1;
    }
    dl_ahead_end(ok);
    port_ahead = 0;
    port_state_load_quiet(snap);
    dl_group = group;
}

/* called between updates while the game waits (pf_sdl.c, pf_headless.c) */
void port_ahead_service(void)
{
    int in;
    if (!cfg.run_ahead || !cfg.smooth || cfg.mode != MODE_ENHANCED) return;
    if (!dl_waiting || !dl_active() || !dl_frame_ready()) return;
    if (demo_play || demo_record || port_frame_input || port_no_disk) return;
    in = controls();
    if (dl_serial() == done_serial && in == done_input) return;   /* still good */
    done_serial = dl_serial();
    done_input = in;
    run_ahead();
}
