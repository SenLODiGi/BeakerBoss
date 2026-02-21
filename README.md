# BeakerBoss v2.0
### Chemistry Laboratory Inventory & Safety Management System
**Course:** Data Structures and Algorithms – PST 21207  
**Institution:** Sabaragamuwa University of Sri Lanka  
**Year:** 2026

---

## Project Structure

```
beakerboss/
├── main.c          – Entry point, menu loop, action dispatcher
├── types.h         – Item struct, Node struct, field-size constants
├── config.h        – Thresholds, ncurses colour-pair IDs, ANSI macros, symbols
├── inventory.h/.c  – Linked-list operations (insert/search/delete/update/sort)
├── reports.h/.c    – Display, alerts, and CSV persistence
├── ui.h/.c         – Terminal UI (ncurses interactive OR ANSI fallback)
├── utils.h/.c      – Date helpers, string utils, validated input readers
└── README.md       – This file
```

---

## Features

### Core DSA Operations (Singly Linked List)
| # | Operation | Description |
|---|-----------|-------------|
| 1 | Insert Rear | Normal add – O(n) |
| 2 | Insert Front | Priority add – O(1) |
| 3 | Insert After | After a specific node by ID |
| 4 | Search by ID | Exact match |
| 5 | Search by Name | Partial, case-insensitive |
| 6 | Delete by ID | Unlink and free |
| 7 | Display All | Full colour-coded table |
| 8 | Update Item | Field-level edit |
| 9 | Sort | 5 criteria (bubble sort) |

### Special / Novelty Features
| Feature | Trigger |
|---------|---------|
| Low Stock Alert | qty < 10 (configurable) |
| Near-Expiry Warning | < 60 days → yellow, < 30 days → red |
| Expired items | past date → red + ☠ |
| High Hazard Report | hazardLevel ≥ 4 |
| Category Filter | partial case-insensitive match |
| Inventory Summary | stats panel (totals, counts) |
| CSV Persistence | save / auto-load on startup |

---

## Build Instructions

### Option A – ncurses (recommended, colourful interactive UI)

#### Linux / macOS
```bash
# Install ncurses if needed
sudo apt install libncurses-dev      # Debian/Ubuntu
brew install ncurses                 # macOS

# Compile
cd beakerboss
gcc -std=c11 -Wall -Wextra -o beakerboss \
    main.c inventory.c reports.c ui.c utils.c -lncurses

# Run
./beakerboss
```

#### Windows (PDCurses via MSYS2 / MinGW)
```bash
# In MSYS2 MinGW64 shell:
pacman -S mingw-w64-x86_64-pdcurses

gcc -std=c11 -Wall -Wextra -o beakerboss.exe \
    main.c inventory.c reports.c ui.c utils.c -lpdcurses

beakerboss.exe
```

---

### Option B – ANSI fallback (no external library)
Works on any platform with a terminal that supports VT100 colour codes.  
Windows 10 v1511+ / Windows Terminal / ConEmu all support ANSI.

```bash
# Linux / macOS
gcc -std=c11 -Wall -Wextra -DUSE_ANSI -o beakerboss \
    main.c inventory.c reports.c ui.c utils.c

# Windows (MinGW / MSYS2)
gcc -std=c11 -Wall -Wextra -DUSE_ANSI -o beakerboss.exe \
    main.c inventory.c reports.c ui.c utils.c
```

---

## Colour Scheme

| Colour | Meaning |
|--------|---------|
| **White on Blue** | Title / header bar |
| **Cyan bold** | Column headers, labels, prompts |
| **Green** | Normal / safe items |
| **Yellow** | Low stock, near-expiry (< 60 days) |
| **Red** | Expired, high-hazard (level ≥ 4), errors |
| **Black on Cyan** | Selected menu row (ncurses) |

---

## UI Paths: ncurses vs ANSI

| Aspect | ncurses path | ANSI fallback (`-DUSE_ANSI`) |
|--------|-------------|------------------------------|
| Menu navigation | ↑ ↓ arrow keys + Enter | Type a number + Enter |
| Screen management | `clear()` / `refresh()` | `system("cls")` / `system("clear")` |
| Colour | `COLOR_PAIR` + `attron` | ANSI escape sequences |
| Input | `getch()` / `getnstr()` | `scanf` / `fgets` |
| Dependency | libncurses / PDCurses | none |

---

## Data File

Inventory is stored as `inventory.csv` in the working directory.  
Format (auto-generated header):

```
ID,Name,Category,Quantity,Unit,HazardLevel,StorageLocation,ExpiryDate
CHM-001,Hydrochloric Acid,Acid,250.00,mL,4,Cabinet A-1,2026-06-30
EQP-012,Erlenmeyer Flask,Glassware,15.00,pcs,0,Shelf B-3,N/A
```

The file is **loaded automatically on startup** and saved when you choose  
*"Save Inventory to File"* or confirm save on exit.

---

## Dependencies

| Library | Version | Purpose | Install |
|---------|---------|---------|---------|
| ncurses | ≥ 6.x | Interactive TUI | `apt install libncurses-dev` |
| PDCurses | ≥ 3.9 | ncurses for Windows | `pacman -S mingw-w64-x86_64-pdcurses` |
| libc | C11 | Standard library | included |

> **No dependency** is needed when building with `-DUSE_ANSI`.

---

## Quick Sample Session

```
  [startup]  → auto-loads inventory.csv
  [menu]     → press ↓ to "Display All Items", Enter
  [display]  → colour-coded table, total count and qty shown
  [menu]     → "Low Stock Alert"
  [report]   → yellow rows for items below threshold
  [menu]     → "Exit" → y → saves → goodbye
```
