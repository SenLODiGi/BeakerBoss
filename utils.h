/**
 * @file  utils.h
 * @brief Declarations for small utility helpers used across BeakerBoss.
 *
 *  Includes: date parsing, expiry checking, case-insensitive search,
 *  string trimming, and portable clear-screen.
 */

#ifndef BEAKERBOSS_UTILS_H
#define BEAKERBOSS_UTILS_H

#include <stddef.h>   /* size_t */

/* ─── Input helpers ─────────────────────────────────────────────── */

/** Drain characters from stdin until newline or EOF. */
void clearInputBuffer(void);

/**
 * Read a line from stdin into buf (max bufSize chars including NUL).
 * Strips trailing newline. Returns buf.
 */
char *readLine(char *buf, int bufSize);

/**
 * Read a positive float from stdin.
 * Keeps prompting until the user enters value > 0.
 * @param prompt  text to display before input
 * @return validated positive float
 */
float readPositiveFloat(const char *prompt);

/**
 * Read an integer in [lo, hi] from stdin.
 * Keeps prompting until input is valid.
 */
int readIntInRange(const char *prompt, int lo, int hi);

/* ─── String helpers ────────────────────────────────────────────── */

/**
 * Case-insensitive substring search.
 * @return pointer to first occurrence of needle inside haystack,
 *         or NULL if not found.
 */
const char *stristr(const char *haystack, const char *needle);

/**
 * Trim leading and trailing whitespace from str in-place.
 * Returns str.
 */
char *strTrim(char *str);

/* ─── Date / expiry helpers ─────────────────────────────────────── */

/**
 * Compute how many days remain until the given date string.
 * @param dateStr  "YYYY-MM-DD" or "N/A"
 * @param daysLeft output: days until expiry (negative = already expired;
 *                 9999 if dateStr is "N/A")
 * @return 1 if already expired, 0 otherwise
 */
int daysUntilExpiry(const char *dateStr, int *daysLeft);

/* ─── Screen helpers ────────────────────────────────────────────── */

/** Clear the terminal screen (cross-platform). */
void clearScreen(void);

/**
 * Print a horizontal rule of width chars using character ch.
 * E.g. printRule('─', 60)  prints 60 box-drawing dashes.
 */
void printRule(char ch, int width);

#endif /* BEAKERBOSS_UTILS_H */
