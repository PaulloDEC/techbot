# Changes

What changed in each release of Techbot and Shrapnel, newest first.  Things
done since the last release go under **Unreleased**; when a release is made,
that heading becomes its version and date, and its list is the release notes.

## Unreleased

### Techbot
- Enhanced mode: picking up the grappling claws now plays the pickup sound,
  as the boots, robohand and access card do.  The original game plays no
  sound for the claws, which looks like an oversight; Original mode keeps
  it silent.
- Windows: Techbot no longer gets stuck at startup when the PC has no sound
  output device; it now starts without sound and says so in TECHBOT.LOG.
  (Thanks to fgsfds.)
- Enhanced mode is now the default for new installs.  An existing
  TECHBOT.CFG keeps the mode already chosen.
- In fullscreen, the mouse cursor now hides 3 seconds after the mouse last
  moved, and comes back when it moves.
- Run-ahead for smooth motion (Enhanced mode, on by default): the picture no
  longer trails the game by one update (about 60 ms), so controls answer as
  quickly with smoothing on as with it off.  *Options > Run-ahead* turns it
  off.
- Options menu: *Fullscreen* and *Window size* are now one row, *Display*
  (Window x1 to x8, or Fullscreen), to make room for *Run-ahead*.

### Shrapnel
- Quitting a play-test (Play here, then Esc and Y) no longer asks for a
  high-score name or shows the high-score table: it just ends the play-test.
- Play in Techbot no longer asks for a high-score name at the end of a game,
  or writes high scores: a test run no longer puts its score in the custom
  level's table, or, for a patch, in the stock episode's.

## v1.0.0 - 2026-11-15

First release built automatically on GitHub.
