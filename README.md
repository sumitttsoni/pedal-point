# Pedal Point

**Live project page:** https://sumitttsoni.github.io/pedal-point/

![Project page](assets/project-page.png)

A bicycle rental system for Pedal Point, near the Sabarmati Riverfront, Ahmedabad (case study M5-A1):
a C++ counter program and a MySQL database.

## Run the program

```bash
cd program
g++ -Wall -o rentals rentals.cpp
./rentals
```

Data is saved to `items.txt` and `rentals.txt` when you choose **6 Save & Exit**.
Delete both files to start from scratch (the six bikes are recreated in code).
To run tests T1-T8, delete the two files first and follow the case sheet in order.

## Run the SQL (MySQL 8, Workbench or CLI)

Run in this order:

1. `database/schema.sql` - drops and recreates `rental_db`, tables and seed data (safe to run twice)
2. `database/queries.sql` - the `rental_details` view and the D2-D4 queries
3. `database/programs.sql` - `monthly_summary`, `new_rental` and the AFTER INSERT trigger

Then: `CALL monthly_summary(7, 2026);` and `CALL new_rental(4, 102, '2026-07-25', 2, 300.00);` (run it twice).

## Folders

| Folder | Contents |
|---|---|
| `/` | Project page (`index.html`) and `assets/` |
| `program/` | `rentals.cpp`, `items.txt`, `rentals.txt` |
| `database/` | `schema.sql`, `queries.sql`, `programs.sql` |
| `planning/` | Kanban board, class diagram, ER diagram (PNG + editable `.drawio`) |
