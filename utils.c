/**
 * @file  utils.c
 * @brief Implementations of utility helpers for BeakerBoss.
 */

#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* ═══════════════════════════════════════════════════════════════════
   INPUT HELPERS
   ═══════════════════════════════════════════════════════════════════ */

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

char *readLine(char *buf, int bufSize) {
    if (!fgets(buf, bufSize, stdin))
        buf[0] = '\0';
    buf[strcspn(buf, "\r\n")] = '\0';   /* strip newline(s) */
    return buf;
}

float readPositiveFloat(const char *prompt) {
    float val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &val) == 1 && val > 0.0f) {
            clearInputBuffer();
            return val;
        }
        clearInputBuffer();
        printf("  [!] Please enter a number greater than 0.\n");
    }
}

int readIntInRange(const char *prompt, int lo, int hi) {
    int val;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &val) == 1 && val >= lo && val <= hi) {
            clearInputBuffer();
            return val;
        }
        clearInputBuffer();
        printf("  [!] Please enter a value between %d and %d.\n", lo, hi);
    }
}

/* ═══════════════════════════════════════════════════════════════════
   STRING HELPERS
   ═══════════════════════════════════════════════════════════════════ */

/* Case-insensitive strstr.  Returns pointer into haystack or NULL. */
const char *stristr(const char *haystack, const char *needle) {
    if (!needle || !*needle) return haystack;
    for (; *haystack; haystack++) {
        const char *h = haystack;
        const char *n = needle;
        while (*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
            h++; n++;
        }
        if (!*n) return haystack;
    }
    return NULL;
}

char *strTrim(char *str) {
    if (!str) return str;
    /* leading */
    char *start = str;
    while (*start && isspace((unsigned char)*start)) start++;
    /* trailing */
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)*(end - 1))) end--;
    *end = '\0';
    if (start != str) memmove(str, start, (size_t)(end - start + 1));
    return str;
}

/* ═══════════════════════════════════════════════════════════════════
   DATE / EXPIRY HELPERS
   ═══════════════════════════════════════════════════════════════════ */

int daysUntilExpiry(const char *dateStr, int *daysLeft) {
    if (!dateStr || strcmp(dateStr, "N/A") == 0) {
        *daysLeft = 9999;
        return 0;
    }

    int y, m, d;
    if (sscanf(dateStr, "%d-%d-%d", &y, &m, &d) != 3) {
        *daysLeft = 9999;
        return 0;
    }

    struct tm expiry = {0};
    expiry.tm_year = y - 1900;
    expiry.tm_mon  = m - 1;
    expiry.tm_mday = d;
    expiry.tm_hour = 12;   /* noon – avoids DST edge cases */

    time_t exp_t = mktime(&expiry);
    time_t now   = time(NULL);

    double diff = difftime(exp_t, now) / 86400.0;
    *daysLeft   = (int)diff;

    return (diff < 0.0);   /* 1 = expired */
}

/* ═══════════════════════════════════════════════════════════════════
   SCREEN HELPERS
   ═══════════════════════════════════════════════════════════════════ */

void clearScreen(void) {
#ifdef _WIN32
    (void)system("cls");
#else
    (void)system("clear");
#endif
}

/* Print a horizontal rule using ASCII '-' (UTF-8 would need multi-byte). */
void printRule(char ch, int width) {
    for (int i = 0; i < width; i++) putchar(ch);
    putchar('\n');
}
