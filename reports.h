/**
 * @file  reports.h
 * @brief Prototypes for display and special-report functions.
 *
 *  Functions here read the list but never modify it.
 */

#ifndef BEAKERBOSS_REPORTS_H
#define BEAKERBOSS_REPORTS_H

#include "types.h"

/* ─── Inventory display ─────────────────────────────────────────── */

/**
 * Display every item in the list in a formatted colour-coded table.
 * Shows a summary footer (total count, total qty).
 */
void displayAll(Node *head);

/* ─── Special alerts / reports ──────────────────────────────────── */

/**
 * Print all items whose quantity < threshold.
 * @param threshold  configurable; default = LOW_STOCK_THRESHOLD
 */
void lowStockAlert(Node *head, float threshold);

/**
 * Print items grouped by expiry urgency:
 *   RED    – already expired
 *   YELLOW – expires within warnDays1 days
 *   (items in the EXPIRY_WARN_DAYS_2 band shown in a brighter tone)
 */
void checkExpiry(Node *head, int warnDays1, int warnDays2);

/**
 * Print all items with hazardLevel >= minLevel in red.
 */
void hazardReport(Node *head, int minLevel);

/**
 * Print items whose category matches cat (case-insensitive partial).
 */
void filterByCategory(Node *head, const char *cat);

/**
 * Print a one-screen statistics summary:
 *   total items, total qty, high-hazard count, low-stock count,
 *   expired count.
 */
void inventorySummary(Node *head);

/* ─── Persistence ───────────────────────────────────────────────── */

/**
 * Write the entire list to a CSV file.
 * First row is a header.  Returns 0 on success, -1 on failure.
 */
int saveToFile(Node *head, const char *filename);

/**
 * Load items from a CSV file previously written by saveToFile.
 * Clears the existing list first.  Returns number of items loaded,
 * or -1 on failure.
 */
int loadFromFile(Node **headRef, const char *filename);

#endif /* BEAKERBOSS_REPORTS_H */
