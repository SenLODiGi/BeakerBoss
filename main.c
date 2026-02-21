/**
 * @file  main.c
 * @brief BeakerBoss – program entry point and main menu driver.
 *
 *  Responsibilities:
 *    1. Initialise the UI layer (ncurses or ANSI).
 *    2. Auto-load inventory from SAVE_FILE on startup.
 *    3. Present the interactive main menu.
 *    4. Dispatch each selection to the appropriate function.
 *    5. Prompt to save on exit, then clean up all resources.
 *
 *  Build targets
 *  ─────────────
 *  ncurses (Linux/macOS):
 *    gcc -std=c11 -Wall -Wextra -o beakerboss \
 *        main.c inventory.c reports.c ui.c utils.c -lncurses
 *
 *  ncurses (Windows – PDCurses):
 *    gcc -std=c11 -Wall -Wextra -o beakerboss.exe \
 *        main.c inventory.c reports.c ui.c utils.c -lpdcurses
 *
 *  ANSI fallback (any platform, no ncurses):
 *    gcc -std=c11 -Wall -Wextra -DUSE_ANSI -o beakerboss \
 *        main.c inventory.c reports.c ui.c utils.c
 */

#include "types.h"
#include "config.h"
#include "inventory.h"
#include "reports.h"
#include "ui.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Global list head ──────────────────────────────────────────── */
static Node *g_head = NULL;

/* ─── Menu labels ───────────────────────────────────────────────── */
static const char *MENU_ITEMS[] = {
    /* 0 */ "Add Item  (at rear / normal priority)",
    /* 1 */ "Add Item  (at front / high priority)",
    /* 2 */ "Insert After Specific Item",
    /* 3 */ "Display All Items",
    /* 4 */ "Search Item",
    /* 5 */ "Update Item",
    /* 6 */ "Delete Item",
    /* 7 */ "Sort Inventory",
    /* 8 */ "Filter by Category",
    /* 9 */ "─────  Reports & Alerts  ─────",
    /* 10*/ "Low Stock Alert",
    /* 11*/ "Near-Expiry Warning",
    /* 12*/ "High Hazard Report",
    /* 13*/ "Inventory Summary",
    /* 14*/ "─────  File Operations  ──────",
    /* 15*/ "Save Inventory to File",
    /* 16*/ "Load Inventory from File",
    /* 17*/ "Exit"
};
#define MENU_COUNT  ((int)(sizeof(MENU_ITEMS) / sizeof(MENU_ITEMS[0])))
#define IDX_EXIT    (MENU_COUNT - 1)

/* ─── Section-separator indices (not selectable actions) ─────────── */
static int isSeparator(int idx) {
    return (idx == 9 || idx == 14);
}

/* ═══════════════════════════════════════════════════════════════════
   INTERNAL ACTION HANDLERS
   Each handler is a thin wrapper that reads any needed IDs / keys
   from the user, then delegates to inventory.c / reports.c.
   ═══════════════════════════════════════════════════════════════════ */

static void action_addRear(void) {
    ui_sectionHeader("Add New Item  (rear)", NULL);
    insertRear(&g_head);
}

static void action_addFront(void) {
    ui_sectionHeader("Add New Item  (front / priority)", NULL);
    insertFront(&g_head);
}

static void action_insertAfter(void) {
    ui_sectionHeader("Insert After Specific Item", NULL);
    char id[ID_LEN];
    ui_prompt("Insert after ID", id, ID_LEN);
    insertAfterID(&g_head, id);
}

static void action_displayAll(void) {
    ui_sectionHeader("Full Inventory Listing", NULL);
    displayAll(g_head);
}

static void action_search(void) {
    ui_sectionHeader("Search Inventory", NULL);

    int byId;
    printf("\n  Search by:  1 = ID (exact)   0 = Name (partial): ");
    byId = readIntInRange("", 0, 1);

    char key[NAME_LEN];
    if (byId)
        ui_prompt("Enter Item ID", key, ID_LEN);
    else
        ui_prompt("Enter name keyword", key, NAME_LEN);

    searchAll(g_head, key, byId);
}

static void action_update(void) {
    ui_sectionHeader("Update Item", NULL);
    char id[ID_LEN];
    ui_prompt("Item ID to update", id, ID_LEN);
    updateItem(g_head, id);
}

static void action_delete(void) {
    ui_sectionHeader("Delete Item", NULL);
    char id[ID_LEN];
    ui_prompt("Item ID to delete", id, ID_LEN);
    deleteByID(&g_head, id);
}

static void action_sort(void) {
    ui_sectionHeader("Sort Inventory", NULL);
    printf("\n  Sort by:\n");
    printf("  1. Name (A-Z)          2. ID (A-Z)\n");
    printf("  3. Hazard (high first) 4. Quantity (low first)\n");
    printf("  5. Expiry date\n");
    int key = readIntInRange("  Choice: ", 1, 5);
    sortList(&g_head, key);
}

static void action_filterCategory(void) {
    ui_sectionHeader("Filter by Category", NULL);
    char cat[CAT_LEN];
    ui_prompt("Category keyword", cat, CAT_LEN);
    filterByCategory(g_head, cat);
}

static void action_lowStock(void) {
    lowStockAlert(g_head, LOW_STOCK_THRESHOLD);
}

static void action_expiry(void) {
    checkExpiry(g_head, EXPIRY_WARN_DAYS_1, EXPIRY_WARN_DAYS_2);
}

static void action_hazard(void) {
    hazardReport(g_head, HIGH_HAZARD_LEVEL);
}

static void action_summary(void) {
    inventorySummary(g_head);
}

static void action_save(void) {
    ui_sectionHeader("Save to File", NULL);
    saveToFile(g_head, SAVE_FILE);
}

static void action_load(void) {
    ui_sectionHeader("Load from File", NULL);
    loadFromFile(&g_head, SAVE_FILE);
}

/* Dispatch table aligned with MENU_ITEMS[] */
typedef void (*ActionFn)(void);
static const ActionFn ACTIONS[] = {
    /* 0  */ action_addRear,
    /* 1  */ action_addFront,
    /* 2  */ action_insertAfter,
    /* 3  */ action_displayAll,
    /* 4  */ action_search,
    /* 5  */ action_update,
    /* 6  */ action_delete,
    /* 7  */ action_sort,
    /* 8  */ action_filterCategory,
    /* 9  */ NULL,                  /* separator */
    /* 10 */ action_lowStock,
    /* 11 */ action_expiry,
    /* 12 */ action_hazard,
    /* 13 */ action_summary,
    /* 14 */ NULL,                  /* separator */
    /* 15 */ action_save,
    /* 16 */ action_load,
    /* 17 */ NULL                   /* Exit – handled in loop */
};

/* ═══════════════════════════════════════════════════════════════════
   ITEM COUNT (for status bar)
   ═══════════════════════════════════════════════════════════════════ */
static int listCount(void) {
    int n = 0;
    const Node *cur = g_head;
    while (cur) { n++; cur = cur->next; }
    return n;
}

/* ═══════════════════════════════════════════════════════════════════
   MAIN
   ═══════════════════════════════════════════════════════════════════ */
int main(void) {

    /* ── 1. Initialise UI ──────────────────────────────────────── */
    ui_init();

    /* ── 2. Auto-load saved inventory ────────────────────────────
       Attempt silently; a missing file is not a fatal error.       */
    loadFromFile(&g_head, SAVE_FILE);

    /* ── 3. Main menu loop ───────────────────────────────────────── */
    int running = 1;
    while (running) {

        /* Draw status bar (ncurses path draws it at bottom;
           ANSI path just prints it before the menu).                */
        ui_drawStatusBar(listCount());

        /* Get user choice (arrow-key or numeric depending on path) */
        int choice = ui_runMenu(MENU_ITEMS, MENU_COUNT);

        /* Ignore separator rows */
        if (isSeparator(choice)) continue;

        /* Exit */
        if (choice == IDX_EXIT) {
            /* Offer to save before leaving */
            char ans[4];
            ui_prompt("Save inventory before exiting? (y/n)", ans, sizeof(ans));
            if (ans[0] == 'y' || ans[0] == 'Y')
                saveToFile(g_head, SAVE_FILE);
            running = 0;
            break;
        }

        /* Dispatch to the action handler */
        if (choice >= 0 && choice < MENU_COUNT && ACTIONS[choice])
            ACTIONS[choice]();

        ui_pause();
    }

    /* ── 4. Cleanup ──────────────────────────────────────────────── */
    freeList(&g_head);
    ui_cleanup();

    /* Friendly farewell on ANSI path (ncurses restores terminal). */
#ifdef USE_ANSI
    printf("\nStay safe in the lab!  Goodbye.\n\n");
#endif

    return 0;
}
