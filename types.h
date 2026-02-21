/**
 * @file  types.h
 * @brief Core data structures for BeakerBoss.
 *
 *  Defines the Item record (a single chemical / equipment entry)
 *  and the singly-linked-list Node that wraps it.
 *  All other translation units #include this header.
 */

#ifndef BEAKERBOSS_TYPES_H
#define BEAKERBOSS_TYPES_H

/* ─── Field-size constants ─────────────────────────────────────────── */
#define ID_LEN       15   /* e.g. "CHM-001"                             */
#define NAME_LEN     60
#define CAT_LEN      30
#define UNIT_LEN     10
#define LOC_LEN      40
#define DATE_LEN     11   /* "YYYY-MM-DD" or "N/A"                      */

/* ─── Hazard-level limits ──────────────────────────────────────────── */
#define HAZARD_MIN    0
#define HAZARD_MAX    5

/* ─── Inventory record ─────────────────────────────────────────────── */
typedef struct {
    char  id[ID_LEN];              /* unique identifier, e.g. CHM-001   */
    char  name[NAME_LEN];          /* human-readable chemical/equipment  */
    char  category[CAT_LEN];       /* e.g. "Acid", "Solvent", "Glassware"*/
    float quantity;                /* amount in stock                    */
    char  unit[UNIT_LEN];          /* g / mL / L / pcs …               */
    int   hazardLevel;             /* 0 = safe  …  5 = extremely dangerous*/
    char  storageLocation[LOC_LEN];/* cabinet / shelf / fridge label     */
    char  expiryDate[DATE_LEN];    /* "YYYY-MM-DD" or "N/A"             */
} Item;

/* ─── Singly-linked-list node ──────────────────────────────────────── */
typedef struct Node {
    Item         data;
    struct Node *next;
} Node;

#endif /* BEAKERBOSS_TYPES_H */
