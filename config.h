/**
 * @file  config.h
 * @brief Runtime thresholds, ncurses colour-pair IDs, and ANSI escape
 *        fallback macros for BeakerBoss.
 *
 *  To build WITHOUT ncurses define  USE_ANSI  at compile time:
 *      gcc ... -DUSE_ANSI ...
 *  Otherwise ncurses colour pairs are used automatically.
 */

#ifndef BEAKERBOSS_CONFIG_H
#define BEAKERBOSS_CONFIG_H

/* ═══════════════════════════════════════════════════════════════════
   1.  RUNTIME THRESHOLDS
   ═══════════════════════════════════════════════════════════════════ */
#define LOW_STOCK_THRESHOLD   10.0f   /* qty < this  → low-stock alert  */
#define EXPIRY_WARN_DAYS_1    60      /* yellow warning band            */
#define EXPIRY_WARN_DAYS_2    30      /* red / critical band            */
#define HIGH_HAZARD_LEVEL      4      /* hazard ≥ this → hazard report  */

/* ─── Default save file ─────────────────────────────────────────── */
#define SAVE_FILE "inventory.csv"

/* ─── Application metadata ───────────────────────────────────────── */
#define APP_NAME    "BeakerBoss"
#define APP_VERSION "2.0"
#define APP_AUTHOR  "Sabaragamuwa University of Sri Lanka"
#define APP_COURSE  "Data Structures & Algorithms  |  PST 21207"

/* ═══════════════════════════════════════════════════════════════════
   2.  COLOUR CONFIGURATION
   Ncurses colour-pair IDs  (init_pair is called in ui.c)
   ═══════════════════════════════════════════════════════════════════ */
#define CP_NORMAL      1   /* green on black  – standard rows           */
#define CP_HEADER      2   /* bold white on blue – title / header bar   */
#define CP_WARNING     3   /* yellow on black – low-stock / near-expiry */
#define CP_DANGER      4   /* red on black    – expired / high-hazard   */
#define CP_HIGHLIGHT   5   /* black on cyan   – selected menu item      */
#define CP_BORDER      6   /* blue on black   – box borders             */
#define CP_LABEL       7   /* cyan on black   – column headers / labels */
#define CP_SUCCESS     8   /* bold green on black – success messages    */
#define CP_ERROR       9   /* bold red on black   – error messages      */
#define CP_DIM        10   /* white on black  – dimmed / secondary text */

/* ═══════════════════════════════════════════════════════════════════
   3.  ANSI FALLBACK MACROS
   Used when compiled with  -DUSE_ANSI  (no ncurses dependency).
   ═══════════════════════════════════════════════════════════════════ */
#ifdef USE_ANSI

#define A_RESET     "\033[0m"
#define A_BOLD      "\033[1m"
#define A_DIM       "\033[2m"

#define A_FG_RED    "\033[31m"
#define A_FG_GREEN  "\033[32m"
#define A_FG_YELLOW "\033[33m"
#define A_FG_BLUE   "\033[34m"
#define A_FG_CYAN   "\033[36m"
#define A_FG_WHITE  "\033[37m"

#define A_BG_BLUE   "\033[44m"
#define A_BG_BLACK  "\033[40m"

/* Convenience composites */
#define ANSI_HEADER   A_BOLD A_FG_WHITE A_BG_BLUE
#define ANSI_NORMAL   A_FG_GREEN
#define ANSI_WARN     A_FG_YELLOW
#define ANSI_DANGER   A_BOLD A_FG_RED
#define ANSI_LABEL    A_BOLD A_FG_CYAN
#define ANSI_SUCCESS  A_BOLD A_FG_GREEN
#define ANSI_ERROR    A_BOLD A_FG_RED
#define ANSI_DIM      A_DIM A_FG_WHITE

#endif /* USE_ANSI */

/* ═══════════════════════════════════════════════════════════════════
   4.  UNICODE SYMBOLS (UTF-8)
   ═══════════════════════════════════════════════════════════════════ */
#define SYM_WARN    "\xe2\x9a\xa0"   /* ⚠  */
#define SYM_SKULL   "\xe2\x98\xa0"   /* ☠  */
#define SYM_CLOCK   "\xe2\x8f\xb3"   /* ⏳ */
#define SYM_CHECK   "\xe2\x9c\x94"   /* ✔  */
#define SYM_CROSS   "\xe2\x9c\x98"   /* ✘  */
#define SYM_FLASK   "\xf0\x9f\xa7\xaa" /* 🧪 (may not render in all terms) */
#define SYM_ARROW   "\xe2\x96\xba"   /* ►  (menu pointer)                */

/* ═══════════════════════════════════════════════════════════════════
   5.  TABLE LAYOUT
   ═══════════════════════════════════════════════════════════════════ */
#define COL_ID    12
#define COL_NAME  26
#define COL_CAT   14
#define COL_QTY    9
#define COL_UNIT   6
#define COL_HAZ    4
#define COL_LOC   22
#define COL_EXP   12

/* Total printed width of the inventory table (sum + separators) */
#define TABLE_WIDTH  (COL_ID + COL_NAME + COL_CAT + COL_QTY + \
                      COL_UNIT + COL_HAZ + COL_LOC + COL_EXP + 9)

#endif /* BEAKERBOSS_CONFIG_H */
