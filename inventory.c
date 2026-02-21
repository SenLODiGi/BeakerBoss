/**
 * @file  inventory.c
 * @brief Core singly-linked-list operations for BeakerBoss.
 *
 *  All user-facing messages use the ui_msg() helper from ui.h so they
 *  respect the active rendering mode (ncurses / ANSI).
 */

#include "inventory.h"
#include "utils.h"
#include "config.h"
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ═══════════════════════════════════════════════════════════════════
   INTERNAL HELPER – print one table row
   ═══════════════════════════════════════════════════════════════════ */

static void printItemRow(const Item *it, int daysLeft, int expired) {
    /* Choose a row colour depending on hazard / expiry / stock level */
    RowColor rc = RC_NORMAL;
    if (expired || it->hazardLevel >= HIGH_HAZARD_LEVEL)
        rc = RC_DANGER;
    else if (it->quantity < LOW_STOCK_THRESHOLD || daysLeft <= EXPIRY_WARN_DAYS_2)
        rc = RC_WARNING;

    ui_printTableRow(it, rc);
}

/* ═══════════════════════════════════════════════════════════════════
   NODE CONSTRUCTION
   ═══════════════════════════════════════════════════════════════════ */

Node *newNode(void) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node) {
        ui_msg(MSG_ERROR, "Memory allocation failed!");
        return NULL;
    }

    printf("\n");

    /* ID */
    printf("  Item ID (e.g. CHM-001) : ");
    scanf("%14s", node->data.id);
    clearInputBuffer();
    strTrim(node->data.id);

    /* Name */
    printf("  Name                   : ");
    readLine(node->data.name, NAME_LEN);
    strTrim(node->data.name);

    /* Category */
    printf("  Category               : ");
    readLine(node->data.category, CAT_LEN);
    strTrim(node->data.category);

    /* Quantity */
    node->data.quantity = readPositiveFloat("  Quantity              : ");

    /* Unit */
    printf("  Unit (g/mL/L/pcs/...)  : ");
    scanf("%9s", node->data.unit);
    clearInputBuffer();

    /* Hazard level – validated 0-5 */
    node->data.hazardLevel = readIntInRange("  Hazard Level (0-5)    : ",
                                            HAZARD_MIN, HAZARD_MAX);

    /* Storage location */
    printf("  Storage Location       : ");
    readLine(node->data.storageLocation, LOC_LEN);
    strTrim(node->data.storageLocation);

    /* Expiry date */
    printf("  Expiry (YYYY-MM-DD/N/A): ");
    scanf("%10s", node->data.expiryDate);
    clearInputBuffer();

    node->next = NULL;
    return node;
}

/* ═══════════════════════════════════════════════════════════════════
   INSERTION
   ═══════════════════════════════════════════════════════════════════ */

void insertFront(Node **headRef) {
    Node *n = newNode();
    if (!n) return;
    n->next  = *headRef;
    *headRef = n;
    ui_msg(MSG_SUCCESS, "Item added at front (priority).");
}

void insertRear(Node **headRef) {
    Node *n = newNode();
    if (!n) return;

    if (*headRef == NULL) {
        *headRef = n;
    } else {
        Node *tmp = *headRef;
        while (tmp->next) tmp = tmp->next;
        tmp->next = n;
    }
    ui_msg(MSG_SUCCESS, "Item added at rear.");
}

void insertAfterID(Node **headRef, const char *targetID) {
    Node *cur = *headRef;
    while (cur) {
        if (strcmp(cur->data.id, targetID) == 0) {
            Node *n  = newNode();
            if (!n) return;
            n->next  = cur->next;
            cur->next = n;
            ui_msg(MSG_SUCCESS, "Item inserted successfully.");
            return;
        }
        cur = cur->next;
    }
    ui_msg(MSG_ERROR, "Target ID not found.");
}

/* ═══════════════════════════════════════════════════════════════════
   SEARCH
   ═══════════════════════════════════════════════════════════════════ */

Node *searchByID(Node *head, const char *key) {
    while (head) {
        if (strcmp(head->data.id, key) == 0) return head;
        head = head->next;
    }
    return NULL;
}

void searchAll(Node *head, const char *key, int byId) {
    int found = 0;

    ui_printTableHeader();

    while (head) {
        int match = 0;
        if (byId) {
            match = (strcmp(head->data.id, key) == 0);
        } else {
            match = (stristr(head->data.name, key) != NULL);
        }

        if (match) {
            int daysLeft;
            int expired = daysUntilExpiry(head->data.expiryDate, &daysLeft);
            printItemRow(&head->data, daysLeft, expired);
            found++;
        }
        head = head->next;
    }

    ui_printTableFooter(found, -1);  /* -1 = don't show total qty */

    if (!found)
        ui_msg(MSG_WARNING, "No matching items found.");
}

/* ═══════════════════════════════════════════════════════════════════
   DELETION
   ═══════════════════════════════════════════════════════════════════ */

void deleteByID(Node **headRef, const char *id) {
    Node *cur  = *headRef;
    Node *prev = NULL;

    while (cur) {
        if (strcmp(cur->data.id, id) == 0) {
            if (prev) prev->next = cur->next;
            else      *headRef   = cur->next;
            free(cur);
            ui_msg(MSG_SUCCESS, "Item deleted successfully.");
            return;
        }
        prev = cur;
        cur  = cur->next;
    }
    ui_msg(MSG_ERROR, "Item not found.");
}

/* ═══════════════════════════════════════════════════════════════════
   UPDATE
   ═══════════════════════════════════════════════════════════════════ */

void updateItem(Node *head, const char *id) {
    Node *node = searchByID(head, id);
    if (!node) {
        ui_msg(MSG_ERROR, "Item not found.");
        return;
    }

    Item *it = &node->data;

    printf("\n  What to update?\n");
    printf("  1. Name            2. Category\n");
    printf("  3. Quantity        4. Unit\n");
    printf("  5. Hazard Level    6. Storage Location\n");
    printf("  7. Expiry Date\n");

    int sub = readIntInRange("  Choice: ", 1, 7);

    switch (sub) {
        case 1:
            printf("  New Name: ");
            readLine(it->name, NAME_LEN);
            strTrim(it->name);
            break;
        case 2:
            printf("  New Category: ");
            readLine(it->category, CAT_LEN);
            strTrim(it->category);
            break;
        case 3:
            it->quantity = readPositiveFloat("  New Quantity: ");
            break;
        case 4:
            printf("  New Unit: ");
            scanf("%9s", it->unit);
            clearInputBuffer();
            break;
        case 5:
            it->hazardLevel = readIntInRange("  New Hazard Level (0-5): ",
                                             HAZARD_MIN, HAZARD_MAX);
            break;
        case 6:
            printf("  New Storage Location: ");
            readLine(it->storageLocation, LOC_LEN);
            strTrim(it->storageLocation);
            break;
        case 7:
            printf("  New Expiry (YYYY-MM-DD/N/A): ");
            scanf("%10s", it->expiryDate);
            clearInputBuffer();
            break;
    }

    ui_msg(MSG_SUCCESS, "Item updated successfully.");
}

/* ═══════════════════════════════════════════════════════════════════
   SORT  (bubble sort – swap data only, not node pointers)
   ═══════════════════════════════════════════════════════════════════ */

void sortList(Node **headRef, int sortKey) {
    if (!*headRef || !(*headRef)->next) {
        ui_msg(MSG_WARNING, "Need at least 2 items to sort.");
        return;
    }

    int swapped;
    do {
        swapped = 0;
        Node *cur = *headRef;
        while (cur->next) {
            int doSwap = 0;
            Item *a = &cur->data;
            Item *b = &cur->next->data;

            switch (sortKey) {
                case 1: doSwap = (strcmp(a->name,       b->name)       > 0); break;
                case 2: doSwap = (strcmp(a->id,         b->id)         > 0); break;
                case 3: doSwap = (a->hazardLevel        < b->hazardLevel);   break;
                case 4: doSwap = (a->quantity           > b->quantity);       break;
                case 5: doSwap = (strcmp(a->expiryDate, b->expiryDate) > 0); break;
                default: break;
            }
            if (doSwap) {
                Item tmp  = *a;
                *a        = *b;
                *b        = tmp;
                swapped   = 1;
            }
            cur = cur->next;
        }
    } while (swapped);

    ui_msg(MSG_SUCCESS, "List sorted successfully.");
}

/* ═══════════════════════════════════════════════════════════════════
   MEMORY
   ═══════════════════════════════════════════════════════════════════ */

void freeList(Node **headRef) {
    Node *tmp;
    while (*headRef) {
        tmp      = *headRef;
        *headRef = (*headRef)->next;
        free(tmp);
    }
}
