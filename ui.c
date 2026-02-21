/**
 * @file  ui.c
 * @brief Terminal UI implementation for BeakerBoss.
 *
 *  Compiled with -DUSE_ANSI  → pure ANSI-escape / scanf path (no deps).
 *  Default (no flag)         → ncurses path.
 *
 *  The ncurses path uses:
 *    CP_*      colour-pair IDs from config.h
 *    ncurses   windows (stdscr only – no panels needed for this project)
 *    keypad()  for arrow-key menu navigation
 */

#include "ui.h"
#include "config.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ═══════════════════════════════════════════════════════════════════
   ██████████████████   ncurses PATH   ██████████████████████████████
   ═══════════════════════════════════════════════════════════════════ */
#ifndef USE_ANSI

#ifdef _WIN32
#  include <pdcurses.h>   /* PDCurses on Windows                      */
#else
#  include <ncurses.h>    /* ncurses on Linux / macOS                 */
#endif

/* ─── Internal helpers ────────────────────────────────────────────── */

static void setColor(int pair) { attron(COLOR_PAIR(pair)); }
static void unsetColor(int pair) { attroff(COLOR_PAIR(pair)); }

/* Centre a string in a field of width w; print it. */
static void printCentered(const char *str, int w) {
    int len = (int)strlen(str);
    int pad = (w - len) / 2;
    if (pad < 0) pad = 0;
    for (int i = 0; i < pad; i++) addch(' ');
    addstr(str);
    int right = w - len - pad;
    for (int i = 0; i < right; i++) addch(' ');
}

/* ─── Lifecycle ───────────────────────────────────────────────────── */

void ui_init(void) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    if (has_colors()) {
        start_color();
        init_pair(CP_NORMAL,    COLOR_GREEN,  COLOR_BLACK);
        init_pair(CP_HEADER,    COLOR_WHITE,  COLOR_BLUE);
        init_pair(CP_WARNING,   COLOR_YELLOW, COLOR_BLACK);
        init_pair(CP_DANGER,    COLOR_RED,    COLOR_BLACK);
        init_pair(CP_HIGHLIGHT, COLOR_BLACK,  COLOR_CYAN);
        init_pair(CP_BORDER,    COLOR_BLUE,   COLOR_BLACK);
        init_pair(CP_LABEL,     COLOR_CYAN,   COLOR_BLACK);
        init_pair(CP_SUCCESS,   COLOR_GREEN,  COLOR_BLACK);
        init_pair(CP_ERROR,     COLOR_RED,    COLOR_BLACK);
        init_pair(CP_DIM,       COLOR_WHITE,  COLOR_BLACK);
    }
    clear();
    refresh();
}

void ui_cleanup(void) {
    endwin();
}

/* ─── Header ──────────────────────────────────────────────────────── */

void ui_drawHeader(void) {
    int w = getmaxx(stdscr);

    /* Top banner – full width, white-on-blue */
    move(0, 0);
    setColor(CP_HEADER);
    attron(A_BOLD);
    for (int i = 0; i < w; i++) addch(' ');   /* blank row */
    move(1, 0);
    char title[128];
    snprintf(title, sizeof(title), "  %s  v%s  |  %s",
             APP_NAME, APP_VERSION, APP_COURSE);
    printCentered(title, w);
    move(2, 0);
    for (int i = 0; i < w; i++) addch(' ');
    attroff(A_BOLD);
    unsetColor(CP_HEADER);
    move(3, 0);
    refresh();
}

/* ─── Section header ──────────────────────────────────────────────── */

void ui_sectionHeader(const char *title, const char *symbol) {
    int w = getmaxx(stdscr);
    int y, x; getyx(stdscr, y, x); (void)x;
    move(y + 1, 0);

    setColor(CP_BORDER);
    for (int i = 0; i < w; i++) addch('-');
    move(y + 2, 2);
    unsetColor(CP_BORDER);

    setColor(CP_LABEL);
    attron(A_BOLD);
    if (symbol) { addstr(symbol); addch(' '); }
    addstr(title);
    attroff(A_BOLD);
    unsetColor(CP_LABEL);

    move(y + 3, 0);
    setColor(CP_BORDER);
    for (int i = 0; i < w; i++) addch('-');
    unsetColor(CP_BORDER);
    move(y + 4, 0);
    refresh();
}

/* ─── Status bar ──────────────────────────────────────────────────── */

void ui_drawStatusBar(int itemCount) {
    int h = getmaxy(stdscr);
    int w = getmaxx(stdscr);

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d  %H:%M", tm_info);

    char bar[256];
    snprintf(bar, sizeof(bar), "  Items: %d   |   %s  ", itemCount, timebuf);

    move(h - 1, 0);
    setColor(CP_HEADER);
    attron(A_BOLD);
    for (int i = 0; i < w; i++) addch(' ');
    move(h - 1, 0);
    addstr(bar);
    attroff(A_BOLD);
    unsetColor(CP_HEADER);
    refresh();
}

/* ─── Main menu (arrow-key navigation) ───────────────────────────── */

int ui_runMenu(const char **items, int count) {
    int selection = 0;

    while (1) {
        /* Redraw header each time */
        clear();
        ui_drawHeader();

        int w = getmaxx(stdscr);
        int startRow = 5;

        /* Draw menu box */
        setColor(CP_BORDER);
        int boxW = 50;
        int boxX = (w - boxW) / 2;
        mvaddch(startRow - 1, boxX, '+');
        for (int i = 0; i < boxW - 2; i++) addch('-');
        addch('+');

        for (int i = 0; i < count; i++) {
            mvaddch(startRow + i, boxX, '|');

            if (i == selection) {
                unsetColor(CP_BORDER);
                setColor(CP_HIGHLIGHT);
                attron(A_BOLD);
            } else {
                unsetColor(CP_BORDER);
                setColor(CP_NORMAL);
            }

            move(startRow + i, boxX + 2);
            char line[60];
            snprintf(line, sizeof(line), " %s%-46s",
                     (i == selection ? SYM_ARROW " " : "  "), items[i]);
            addstr(line);

            if (i == selection) {
                attroff(A_BOLD);
                unsetColor(CP_HIGHLIGHT);
            } else {
                unsetColor(CP_NORMAL);
            }

            setColor(CP_BORDER);
            mvaddch(startRow + i, boxX + boxW - 1, '|');
        }

        /* Bottom of box */
        mvaddch(startRow + count, boxX, '+');
        for (int i = 0; i < boxW - 2; i++) addch('-');
        addch('+');
        unsetColor(CP_BORDER);

        /* Navigation hint */
        setColor(CP_DIM);
        mvaddstr(startRow + count + 2, boxX + 5,
                 "  Arrow keys: navigate    Enter: select  ");
        unsetColor(CP_DIM);

        refresh();

        int ch = getch();
        if (ch == KEY_UP)    selection = (selection - 1 + count) % count;
        if (ch == KEY_DOWN)  selection = (selection + 1)         % count;
        if (ch == '\n' || ch == '\r' || ch == KEY_ENTER) break;
        if (ch == 'q' || ch == 'Q') { selection = count - 1; break; }
    }
    return selection;
}

/* ─── Table ───────────────────────────────────────────────────────── */

void ui_printTableHeader(void) {
    int y, x; getyx(stdscr, y, x); (void)x;
    move(y + 1, 0);

    setColor(CP_LABEL);
    attron(A_BOLD);
    printw("  %-*s %-*s %-*s %*s %-*s %*s %-*s %-*s\n",
           COL_ID,   "ID",
           COL_NAME, "Name",
           COL_CAT,  "Category",
           COL_QTY,  "Qty",
           COL_UNIT, "Unit",
           COL_HAZ,  "Haz",
           COL_LOC,  "Location",
           COL_EXP,  "Expiry");
    attroff(A_BOLD);
    unsetColor(CP_LABEL);

    setColor(CP_BORDER);
    int w = getmaxx(stdscr);
    for (int i = 0; i < w; i++) addch('-');
    unsetColor(CP_BORDER);
    addch('\n');
    refresh();
}

void ui_printTableRow(const Item *it, RowColor rc) {
    int pair = (rc == RC_DANGER)  ? CP_DANGER  :
               (rc == RC_WARNING) ? CP_WARNING : CP_NORMAL;
    setColor(pair);

    printw("  %-*s %-*s %-*s %*.2f %-*s %*d %-*s %-*s\n",
           COL_ID,   it->id,
           COL_NAME, it->name,
           COL_CAT,  it->category,
           COL_QTY,  it->quantity,
           COL_UNIT, it->unit,
           COL_HAZ,  it->hazardLevel,
           COL_LOC,  it->storageLocation,
           COL_EXP,  it->expiryDate);

    unsetColor(pair);
    refresh();
}

void ui_printTableFooter(int count, float totalQty) {
    setColor(CP_BORDER);
    int w = getmaxx(stdscr);
    for (int i = 0; i < w; i++) addch('-');
    unsetColor(CP_BORDER);
    addch('\n');

    setColor(CP_DIM);
    if (totalQty >= 0.0f)
        printw("  %d item(s)   Total qty: %.2f\n", count, totalQty);
    else
        printw("  %d item(s)\n", count);
    unsetColor(CP_DIM);
    refresh();
}

/* ─── Summary panel ───────────────────────────────────────────────── */

void ui_printSummary(int total, float totalQty,
                     int hazardHigh, int lowStock, int expired) {
    ui_sectionHeader("Inventory Summary", NULL);

    int w = getmaxx(stdscr);
    int boxW = 44;
    int boxX = (w - boxW) / 2;
    int y, x; getyx(stdscr, y, x); (void)x;

    /* Box top */
    setColor(CP_BORDER);
    mvaddch(y,     boxX, '+'); for(int i=0;i<boxW-2;i++) addch('='); addch('+');
    mvaddch(y + 1, boxX, '|'); unsetColor(CP_BORDER);
    setColor(CP_LABEL); attron(A_BOLD);
    printCentered(" INVENTORY STATISTICS ", boxW - 2);
    attroff(A_BOLD); unsetColor(CP_LABEL);
    setColor(CP_BORDER); addch('|');

    /* Rows */
    const char *labels[] = { "Total Items", "Total Quantity",
                              "High Hazard (>=4)", "Low Stock (<10)", "Expired" };
    int hi[] = { 0, 0, hazardHigh > 0, lowStock > 0, expired > 0 };
    char vals[5][32];
    snprintf(vals[0], 32, "%d",   total);
    snprintf(vals[1], 32, "%.2f", totalQty);
    snprintf(vals[2], 32, "%d",   hazardHigh);
    snprintf(vals[3], 32, "%d",   lowStock);
    snprintf(vals[4], 32, "%d",   expired);

    for (int i = 0; i < 5; i++) {
        mvaddch(y + 2 + i, boxX, '|');
        unsetColor(CP_BORDER);
        setColor(hi[i] ? (i >= 2 ? CP_DANGER : CP_WARNING) : CP_NORMAL);
        printw("  %-22s  %-12s", labels[i], vals[i]);
        unsetColor(hi[i] ? (i >= 2 ? CP_DANGER : CP_WARNING) : CP_NORMAL);
        setColor(CP_BORDER);
        addch('|');
    }

    mvaddch(y + 7, boxX, '+'); for(int i=0;i<boxW-2;i++) addch('='); addch('+');
    unsetColor(CP_BORDER);
    move(y + 8, 0);
    refresh();
}

/* ─── Messages ────────────────────────────────────────────────────── */

void ui_msg(MsgLevel level, const char *text) {
    int pair = (level == MSG_SUCCESS) ? CP_SUCCESS :
               (level == MSG_ERROR)   ? CP_ERROR   :
               (level == MSG_WARNING) ? CP_WARNING : CP_DIM;
    const char *icon = (level == MSG_SUCCESS) ? SYM_CHECK " " :
                       (level == MSG_ERROR)   ? SYM_CROSS " " :
                       (level == MSG_WARNING) ? SYM_WARN  " " : "  ";
    setColor(pair);
    attron(A_BOLD);
    printw("\n  %s%s\n", icon, text);
    attroff(A_BOLD);
    unsetColor(pair);
    refresh();
}

void ui_pause(void) {
    setColor(CP_DIM);
    addstr("\n  Press any key to continue...");
    unsetColor(CP_DIM);
    refresh();
    getch();
}

/* ─── Input prompt ────────────────────────────────────────────────── */

char *ui_prompt(const char *label, char *buf, int bufSize) {
    /* ncurses: temporarily switch back to echo mode for text entry */
    echo();
    nocbreak();
    printw("\n  %s: ", label);
    refresh();
    (void)getnstr(buf, bufSize - 1);
    buf[strcspn(buf, "\r\n")] = '\0';
    noecho();
    cbreak();
    return buf;
}


/* ═══════════════════════════════════════════════════════════════════
   ████████████████████   ANSI FALLBACK   ████████████████████████████
   ═══════════════════════════════════════════════════════════════════ */
#else   /* USE_ANSI */

#ifdef _WIN32
#  include <windows.h>
#endif

/* ─── Lifecycle ───────────────────────────────────────────────────── */

void ui_init(void) {
#ifdef _WIN32
    /* Enable VT100 / ANSI processing on Windows 10+ */
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD  mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(65001);   /* UTF-8 */
#endif
}

void ui_cleanup(void) { /* no-op for ANSI */ }

/* ─── Internal colour helpers ────────────────────────────────────── */

static const char *ansiForRow(RowColor rc) {
    if (rc == RC_DANGER)  return ANSI_DANGER;
    if (rc == RC_WARNING) return ANSI_WARN;
    return ANSI_NORMAL;
}

/* ─── Header ──────────────────────────────────────────────────────── */

void ui_drawHeader(void) {
    printf("\n%s", ANSI_HEADER);
    printRule(' ', TABLE_WIDTH);
    printf("  " APP_NAME "  v" APP_VERSION "  |  " APP_COURSE "\n");
    printRule(' ', TABLE_WIDTH);
    printf(A_RESET "\n");
}

/* ─── Section header ──────────────────────────────────────────────── */

void ui_sectionHeader(const char *title, const char *symbol) {
    printf("\n%s", ANSI_LABEL A_BOLD);
    printRule('-', TABLE_WIDTH);
    if (symbol) printf("  %s ", symbol);
    else        printf("  ");
    printf("%s\n", title);
    printRule('-', TABLE_WIDTH);
    printf(A_RESET);
}

/* ─── Status bar ──────────────────────────────────────────────────── */

void ui_drawStatusBar(int itemCount) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M", tm_info);
    printf("\n%s  Items: %d  |  %s  %s\n", ANSI_HEADER, itemCount, timebuf, A_RESET);
}

/* ─── Main menu (numeric) ─────────────────────────────────────────── */

int ui_runMenu(const char **items, int count) {
    ui_drawHeader();
    printf("\n%s  Main Menu%s\n\n", ANSI_LABEL A_BOLD, A_RESET);

    for (int i = 0; i < count; i++) {
        if (i == count - 1)
            printf("  %s[ 0 ]  %s%s\n", ANSI_DANGER, items[i], A_RESET);
        else
            printf("  %s[%2d ]  %s%s\n", ANSI_NORMAL, i + 1, items[i], A_RESET);
    }

    int choice;
    while (1) {
        printf("\n  %s Enter choice: %s", ANSI_LABEL, A_RESET);
        if (scanf("%d", &choice) == 1) {
            clearInputBuffer();
            if (choice == 0) return count - 1;
            if (choice >= 1 && choice < count) return choice - 1;
        } else {
            clearInputBuffer();
        }
        printf("  %s[!] Invalid choice. Try again.%s\n", ANSI_ERROR, A_RESET);
    }
}

/* ─── Table ───────────────────────────────────────────────────────── */

void ui_printTableHeader(void) {
    printf("\n%s" A_BOLD, ANSI_LABEL);
    printf("  %-*s %-*s %-*s %*s %-*s %*s %-*s %-*s\n",
           COL_ID,   "ID",
           COL_NAME, "Name",
           COL_CAT,  "Category",
           COL_QTY,  "Qty",
           COL_UNIT, "Unit",
           COL_HAZ,  "Haz",
           COL_LOC,  "Location",
           COL_EXP,  "Expiry");
    printf(A_RESET);
    printRule('-', TABLE_WIDTH);
}

void ui_printTableRow(const Item *it, RowColor rc) {
    printf("%s  %-*s %-*s %-*s %*.2f %-*s %*d %-*s %-*s%s\n",
           ansiForRow(rc),
           COL_ID,   it->id,
           COL_NAME, it->name,
           COL_CAT,  it->category,
           COL_QTY,  it->quantity,
           COL_UNIT, it->unit,
           COL_HAZ,  it->hazardLevel,
           COL_LOC,  it->storageLocation,
           COL_EXP,  it->expiryDate,
           A_RESET);
}

void ui_printTableFooter(int count, float totalQty) {
    printRule('-', TABLE_WIDTH);
    printf("%s", ANSI_DIM);
    if (totalQty >= 0.0f)
        printf("  %d item(s)   Total qty: %.2f\n", count, totalQty);
    else
        printf("  %d item(s)\n", count);
    printf(A_RESET);
}

/* ─── Summary panel ───────────────────────────────────────────────── */

void ui_printSummary(int total, float totalQty,
                     int hazardHigh, int lowStock, int expired) {
    ui_sectionHeader("Inventory Summary", NULL);
    printf("\n");
    printf("  %-26s %s%d%s\n",   "Total Items",         ANSI_NORMAL,  total,      A_RESET);
    printf("  %-26s %s%.2f%s\n", "Total Quantity",       ANSI_NORMAL,  totalQty,   A_RESET);
    printf("  %-26s %s%d%s\n",   "High Hazard (>=4)",
           hazardHigh > 0 ? ANSI_DANGER   : ANSI_NORMAL, hazardHigh, A_RESET);
    printf("  %-26s %s%d%s\n",   "Low Stock (<10 units)",
           lowStock   > 0 ? ANSI_WARN     : ANSI_NORMAL, lowStock,   A_RESET);
    printf("  %-26s %s%d%s\n",   "Expired Items",
           expired    > 0 ? ANSI_DANGER   : ANSI_NORMAL, expired,    A_RESET);
    printf("\n");
}

/* ─── Messages ────────────────────────────────────────────────────── */

void ui_msg(MsgLevel level, const char *text) {
    const char *color = (level == MSG_SUCCESS) ? ANSI_SUCCESS :
                        (level == MSG_ERROR)   ? ANSI_ERROR   :
                        (level == MSG_WARNING) ? ANSI_WARN    : ANSI_DIM;
    const char *icon  = (level == MSG_SUCCESS) ? SYM_CHECK " " :
                        (level == MSG_ERROR)   ? SYM_CROSS " " :
                        (level == MSG_WARNING) ? SYM_WARN  " " : "  ";
    printf("\n  %s%s%s%s\n", color, A_BOLD, icon, A_RESET);
    printf("  %s%s%s\n", color, text, A_RESET);
}

void ui_pause(void) {
    printf("\n%s  Press Enter to continue...%s", ANSI_DIM, A_RESET);
    clearInputBuffer();
    getchar();
}

/* ─── Input prompt ────────────────────────────────────────────────── */

char *ui_prompt(const char *label, char *buf, int bufSize) {
    printf("\n  %s%s:%s ", ANSI_LABEL, label, A_RESET);
    return readLine(buf, bufSize);
}

#endif /* USE_ANSI */
