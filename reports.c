/**
 * @file  reports.c
 * @brief Implementations of display, alert, and persistence functions.
 */

#include "reports.h"
#include "inventory.h"   /* freeList */
#include "utils.h"
#include "config.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ═══════════════════════════════════════════════════════════════════
   DISPLAY ALL
   ═══════════════════════════════════════════════════════════════════ */

void displayAll(Node *head) {
    if (!head) {
        ui_msg(MSG_WARNING, "Inventory is empty.");
        return;
    }

    int   total = 0;
    float totalQty = 0.0f;

    ui_printTableHeader();

    const Node *cur = head;
    while (cur) {
        int  daysLeft;
        int  expired = daysUntilExpiry(cur->data.expiryDate, &daysLeft);

        /* Select row colour */
        RowColor rc = RC_NORMAL;
        if (expired || cur->data.hazardLevel >= HIGH_HAZARD_LEVEL)
            rc = RC_DANGER;
        else if (cur->data.quantity < LOW_STOCK_THRESHOLD ||
                 daysLeft <= EXPIRY_WARN_DAYS_2)
            rc = RC_WARNING;

        ui_printTableRow(&cur->data, rc);

        total++;
        totalQty += cur->data.quantity;
        cur = cur->next;
    }

    ui_printTableFooter(total, totalQty);
}

/* ═══════════════════════════════════════════════════════════════════
   LOW STOCK ALERT
   ═══════════════════════════════════════════════════════════════════ */

void lowStockAlert(Node *head, float threshold) {
    ui_sectionHeader("Low Stock Alert", SYM_WARN);

    int found = 0;
    const Node *cur = head;

    ui_printTableHeader();
    while (cur) {
        if (cur->data.quantity < threshold) {
            ui_printTableRow(&cur->data, RC_WARNING);
            found++;
        }
        cur = cur->next;
    }
    ui_printTableFooter(found, -1.0f);

    if (!found)
        ui_msg(MSG_SUCCESS, "All items are sufficiently stocked.");
}

/* ═══════════════════════════════════════════════════════════════════
   EXPIRY WARNING
   ═══════════════════════════════════════════════════════════════════ */

void checkExpiry(Node *head, int warnDays1, int warnDays2) {
    ui_sectionHeader("Expiry Warning Report", SYM_CLOCK);

    int found = 0;
    const Node *cur = head;

    ui_printTableHeader();
    while (cur) {
        int  daysLeft;
        int  expired = daysUntilExpiry(cur->data.expiryDate, &daysLeft);

        if (expired) {
            ui_printTableRow(&cur->data, RC_DANGER);
            found++;
        } else if (daysLeft <= warnDays1) {
            /* closer expiry → more alarming colour */
            RowColor rc = (daysLeft <= warnDays2) ? RC_DANGER : RC_WARNING;
            ui_printTableRow(&cur->data, rc);
            found++;
        }
        cur = cur->next;
    }
    ui_printTableFooter(found, -1.0f);

    if (!found)
        ui_msg(MSG_SUCCESS, "No items near expiry.");
}

/* ═══════════════════════════════════════════════════════════════════
   HIGH HAZARD REPORT
   ═══════════════════════════════════════════════════════════════════ */

void hazardReport(Node *head, int minLevel) {
    ui_sectionHeader("High Hazard Items Report", SYM_SKULL);

    int found = 0;
    const Node *cur = head;

    ui_printTableHeader();
    while (cur) {
        if (cur->data.hazardLevel >= minLevel) {
            ui_printTableRow(&cur->data, RC_DANGER);
            found++;
        }
        cur = cur->next;
    }
    ui_printTableFooter(found, -1.0f);

    if (!found)
        ui_msg(MSG_SUCCESS, "No high-hazard items in inventory.");
}

/* ═══════════════════════════════════════════════════════════════════
   FILTER BY CATEGORY
   ═══════════════════════════════════════════════════════════════════ */

void filterByCategory(Node *head, const char *cat) {
    char title[80];
    snprintf(title, sizeof(title), "Category Filter: \"%s\"", cat);
    ui_sectionHeader(title, NULL);

    int found = 0;
    const Node *cur = head;

    ui_printTableHeader();
    while (cur) {
        if (stristr(cur->data.category, cat)) {
            int  daysLeft;
            int  expired = daysUntilExpiry(cur->data.expiryDate, &daysLeft);
            RowColor rc = RC_NORMAL;
            if (expired || cur->data.hazardLevel >= HIGH_HAZARD_LEVEL)
                rc = RC_DANGER;
            else if (cur->data.quantity < LOW_STOCK_THRESHOLD)
                rc = RC_WARNING;
            ui_printTableRow(&cur->data, rc);
            found++;
        }
        cur = cur->next;
    }
    ui_printTableFooter(found, -1.0f);

    if (!found)
        ui_msg(MSG_WARNING, "No items found in that category.");
}

/* ═══════════════════════════════════════════════════════════════════
   INVENTORY SUMMARY
   ═══════════════════════════════════════════════════════════════════ */

void inventorySummary(Node *head) {
    int   total = 0, hazardHigh = 0, lowStock = 0, expired = 0;
    float totalQty = 0.0f;

    const Node *cur = head;
    while (cur) {
        total++;
        totalQty += cur->data.quantity;
        if (cur->data.hazardLevel >= HIGH_HAZARD_LEVEL) hazardHigh++;
        if (cur->data.quantity    <  LOW_STOCK_THRESHOLD) lowStock++;
        int daysLeft;
        if (daysUntilExpiry(cur->data.expiryDate, &daysLeft)) expired++;
        cur = cur->next;
    }

    ui_printSummary(total, totalQty, hazardHigh, lowStock, expired);
}

/* ═══════════════════════════════════════════════════════════════════
   SAVE TO FILE
   ═══════════════════════════════════════════════════════════════════ */

int saveToFile(Node *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        ui_msg(MSG_ERROR, "Cannot open file for writing.");
        return -1;
    }

    /* CSV header */
    fprintf(fp, "ID,Name,Category,Quantity,Unit,HazardLevel,"
                "StorageLocation,ExpiryDate\n");

    int count = 0;
    const Node *cur = head;
    while (cur) {
        const Item *it = &cur->data;
        fprintf(fp, "%s,%s,%s,%.4f,%s,%d,%s,%s\n",
                it->id, it->name, it->category, it->quantity,
                it->unit, it->hazardLevel,
                it->storageLocation, it->expiryDate);
        count++;
        cur = cur->next;
    }
    fclose(fp);

    char msg[80];
    snprintf(msg, sizeof(msg), "%d item(s) saved to \"%s\".", count, filename);
    ui_msg(MSG_SUCCESS, msg);
    return 0;
}

/* ═══════════════════════════════════════════════════════════════════
   LOAD FROM FILE
   ═══════════════════════════════════════════════════════════════════ */

int loadFromFile(Node **headRef, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        ui_msg(MSG_WARNING, "Save file not found – starting fresh.");
        return -1;
    }

    /* Clear existing list to avoid duplicates */
    freeList(headRef);

    char line[400];
    fgets(line, sizeof(line), fp);   /* skip CSV header row */

    int count = 0;
    while (fgets(line, sizeof(line), fp)) {
        /* Strip trailing newline/CR */
        line[strcspn(line, "\r\n")] = '\0';

        Node *node = (Node *)malloc(sizeof(Node));
        if (!node) { ui_msg(MSG_ERROR, "Memory error during load."); break; }
        node->next = NULL;

        char *tok;

#define NEXT_TOK(delim) strtok((tok == NULL ? line : NULL), delim)

        tok = strtok(line, ",");
        if (!tok) { free(node); continue; }
        strncpy(node->data.id, tok, ID_LEN - 1);
        node->data.id[ID_LEN - 1] = '\0';

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        strncpy(node->data.name, tok, NAME_LEN - 1);
        node->data.name[NAME_LEN - 1] = '\0';

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        strncpy(node->data.category, tok, CAT_LEN - 1);
        node->data.category[CAT_LEN - 1] = '\0';

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        node->data.quantity = (float)atof(tok);

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        strncpy(node->data.unit, tok, UNIT_LEN - 1);
        node->data.unit[UNIT_LEN - 1] = '\0';

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        node->data.hazardLevel = atoi(tok);

        tok = NEXT_TOK(",");
        if (!tok) { free(node); continue; }
        strncpy(node->data.storageLocation, tok, LOC_LEN - 1);
        node->data.storageLocation[LOC_LEN - 1] = '\0';

        tok = NEXT_TOK("\n");
        if (!tok) { free(node); continue; }
        strncpy(node->data.expiryDate, tok, DATE_LEN - 1);
        node->data.expiryDate[DATE_LEN - 1] = '\0';
        node->data.expiryDate[strcspn(node->data.expiryDate, "\r\n")] = '\0';

#undef NEXT_TOK

        /* Append to rear of list */
        if (!*headRef) {
            *headRef = node;
        } else {
            Node *tail = *headRef;
            while (tail->next) tail = tail->next;
            tail->next = node;
        }
        count++;
    }
    fclose(fp);

    char msg[80];
    snprintf(msg, sizeof(msg), "%d item(s) loaded from \"%s\".", count, filename);
    ui_msg(MSG_SUCCESS, msg);
    return count;
}
