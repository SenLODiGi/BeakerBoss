/**
 * @file  ui.h
 * @brief Prototypes for all terminal-UI functions.
 *
 *  Two rendering paths are supported:
 *
 *    ncurses path  (default)
 *      – Initialised by ui_init() / torn down by ui_cleanup().
 *      – Uses colour pairs defined in config.h.
 *      – Arrow-key interactive menu via ui_runMenu().
 *
 *    ANSI fallback  (compile with -DUSE_ANSI)
 *      – Plain printf with ANSI escape codes.
 *      – Numeric menu selection instead of arrow keys.
 *      – No ncurses dependency.
 *
 *  The same function signatures are used in both paths so the rest
 *  of the codebase never needs to #ifdef around UI calls.
 */

#ifndef BEAKERBOSS_UI_H
#define BEAKERBOSS_UI_H

#include "types.h"   /* Item */

/* ─── Message severity levels ───────────────────────────────────── */
typedef enum {
    MSG_SUCCESS,
    MSG_WARNING,
    MSG_ERROR,
    MSG_INFO
} MsgLevel;

/* ─── Row colour hints for table rendering ──────────────────────── */
typedef enum {
    RC_NORMAL,    /* green   */
    RC_WARNING,   /* yellow  */
    RC_DANGER     /* red     */
} RowColor;

/* ═══════════════════════════════════════════════════════════════════
   LIFECYCLE
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Initialise the UI layer.
 * ncurses path: calls initscr(), start_color(), keypad(), cbreak(), etc.
 * ANSI path:    sets locale / code page for UTF-8 output on Windows.
 */
void ui_init(void);

/**
 * Tear down the UI layer.
 * ncurses path: calls endwin().
 * ANSI path:    no-op.
 */
void ui_cleanup(void);

/* ═══════════════════════════════════════════════════════════════════
   SCREEN STRUCTURE
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Draw the application title banner across the full terminal width.
 * ncurses: white-on-blue attribute pair in a top window.
 * ANSI:    ANSI_HEADER escape codes.
 */
void ui_drawHeader(void);

/**
 * Draw a named section divider with an optional symbol prefix.
 * @param title  section name (e.g. "Low Stock Alert")
 * @param symbol UTF-8 symbol string, or NULL for none
 */
void ui_sectionHeader(const char *title, const char *symbol);

/**
 * Draw a status bar at the bottom of the screen.
 * Shows item count and current date/time.
 */
void ui_drawStatusBar(int itemCount);

/* ═══════════════════════════════════════════════════════════════════
   MAIN MENU
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Display and drive the interactive main menu.
 *
 * ncurses path:
 *   – Renders menu items in a centred box.
 *   – Highlighted (black-on-cyan) cursor row.
 *   – Arrow keys UP/DOWN + ENTER to select.
 *   – Returns the 0-based index of the chosen item.
 *
 * ANSI path:
 *   – Prints numbered items and reads a number with scanf.
 *   – Returns the 0-based index of the chosen item.
 *
 * @param items   array of menu item label strings
 * @param count   number of items in the array
 * @return 0-based index of selected item
 */
int ui_runMenu(const char **items, int count);

/* ═══════════════════════════════════════════════════════════════════
   TABLE RENDERING
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Print the column header row for the inventory table.
 * Uses CP_LABEL colour pair (ncurses) or ANSI_LABEL (ANSI).
 */
void ui_printTableHeader(void);

/**
 * Print one data row of the inventory table.
 * @param item  pointer to the Item to display
 * @param rc    colour hint for this row
 */
void ui_printTableRow(const Item *item, RowColor rc);

/**
 * Print the table footer (item count + optional total quantity).
 * @param count     number of rows shown
 * @param totalQty  sum of quantities; pass -1.0f to omit
 */
void ui_printTableFooter(int count, float totalQty);

/* ═══════════════════════════════════════════════════════════════════
   SUMMARY PANEL
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Render a statistics summary box.
 */
void ui_printSummary(int total, float totalQty,
                     int hazardHigh, int lowStock, int expired);

/* ═══════════════════════════════════════════════════════════════════
   MESSAGES
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Show a one-line coloured status message.
 * ncurses: printed in the lower area, then waits for a keypress.
 * ANSI:    printed with appropriate ANSI colour.
 */
void ui_msg(MsgLevel level, const char *text);

/**
 * Pause execution and wait for the user to press any key.
 * ncurses: uses getch().
 * ANSI:    prints "Press Enter to continue..." and reads a char.
 */
void ui_pause(void);

/* ═══════════════════════════════════════════════════════════════════
   INPUT PROMPTS  (printed in consistent style)
   ═══════════════════════════════════════════════════════════════════ */

/**
 * Print a styled input prompt and read a single token into buf.
 * @return buf
 */
char *ui_prompt(const char *label, char *buf, int bufSize);

#endif /* BEAKERBOSS_UI_H */
