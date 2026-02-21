/**
 * @file  inventory.h
 * @brief Prototypes for all core singly-linked-list operations.
 *
 *  Operations covered:
 *    newNode          – allocate + fill an Item from user input
 *    insertFront      – O(1) prepend
 *    insertRear       – O(n) append
 *    insertAfterID    – insert immediately after a node with given ID
 *    searchByID       – exact ID match, returns node pointer
 *    searchAll        – tabular display of all partial-name or exact-ID matches
 *    deleteByID       – unlink and free a node
 *    updateItem       – field-level edit of an existing item
 *    sortList         – in-place bubble-sort with 5 sort keys
 *    freeList         – release all allocated memory
 */

#ifndef BEAKERBOSS_INVENTORY_H
#define BEAKERBOSS_INVENTORY_H

#include "types.h"

/* ─── Node construction ─────────────────────────────────────────── */

/**
 * Prompt the user to enter all Item fields and return a new heap-
 * allocated Node, or NULL on memory failure.
 */
Node *newNode(void);

/* ─── Insertion ─────────────────────────────────────────────────── */

/** Prepend a new item at the front (O(1)). */
void insertFront(Node **headRef);

/** Append a new item at the rear (O(n)). */
void insertRear(Node **headRef);

/**
 * Insert a new item immediately after the node whose ID equals targetID.
 * Prints an error if targetID is not found.
 */
void insertAfterID(Node **headRef, const char *targetID);

/* ─── Search ────────────────────────────────────────────────────── */

/**
 * Return the first node whose ID matches key exactly.
 * Returns NULL if not found.
 */
Node *searchByID(Node *head, const char *key);

/**
 * Print a formatted table of all nodes that match key.
 * If byId == 1 – exact ID match;
 * If byId == 0 – case-insensitive partial name match.
 */
void searchAll(Node *head, const char *key, int byId);

/* ─── Deletion ──────────────────────────────────────────────────── */

/**
 * Remove and free the node with the given ID.
 * Prints a success or not-found message.
 */
void deleteByID(Node **headRef, const char *id);

/* ─── Update ────────────────────────────────────────────────────── */

/**
 * Prompt the user to choose which field to update on the node
 * with the given ID, then apply the change.
 */
void updateItem(Node *head, const char *id);

/* ─── Sort ──────────────────────────────────────────────────────── */

/**
 * Bubble-sort the list in-place.
 * sortKey:
 *   1 – Name (A→Z)
 *   2 – ID   (A→Z)
 *   3 – Hazard level (high → low)
 *   4 – Quantity     (low  → high)
 *   5 – Expiry date  (earliest first)
 */
void sortList(Node **headRef, int sortKey);

/* ─── Memory ────────────────────────────────────────────────────── */

/** Free every node in the list and set *headRef = NULL. */
void freeList(Node **headRef);

#endif /* BEAKERBOSS_INVENTORY_H */
