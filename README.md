# Pedal Point — Bicycle Rental & Analytics System (M5-A1)

- **Live Project Page:** [https://ravirajjad.github.io/pedal-point/](https://ravirajjad.github.io/pedal-point/)
- **Client:** Mr. Kunal Vyas, Pedal Point (Sabarmati Riverfront, Ahmedabad)

## Repository Structure

```text
pedal-point/
├── pedal-point.code-workspace    # Double-click to open directly in VS Code
├── .vscode/
│   ├── settings.json
│   └── tasks.json                # Press Ctrl+Shift+B in VS Code to build & run C++
├── index.html                    # Responsive Bootstrap 5 live project page
├── README.md                     # Project documentation & setup guide
├── program/
│   ├── rentals.cpp               # OOP C++ counter rental & billing application
│   ├── items.txt                 # Persistent fleet state
│   └── rentals.txt               # Persistent rental & late-fee records
├── database/
│   ├── schema.sql                # 1. Database tables, constraints & seed data
│   ├── queries.sql               # 2. rental_details view & analytical queries (D2-D4)
│   └── programs.sql              # 3. monthly_summary, new_rental transaction & trigger (D1, D5)
└── planning/
    ├── kanban_board.drawio       # 8 user stories across To Do / In Progress / Done
    ├── class_and_er_diagrams.drawio
    ├── class_diagram.svg
    └── er_diagram.svg
```

## How to Open & Run in VS Code

1. Extract `pedal-point-complete.zip` and double-click `pedal-point.code-workspace` (or open the `pedal-point/` folder in VS Code).
2. To test **T1–T8** from a clean state, delete `program/items.txt` and `program/rentals.txt` first.
3. Press **`Ctrl + Shift + B`** in VS Code, or run in terminal:
   ```bash
   cd program
   g++ -Wall -Wextra -std=c++17 rentals.cpp -o rentals
   ./rentals
   ```

## Order to Run the MySQL 8 Scripts

1. `database/schema.sql` — Creates `rental_db`, tables, foreign keys, and inserts seed data.
2. `database/queries.sql` — Creates the `rental_details` view and runs checks **D2–D4**.
3. `database/programs.sql` — Creates the `AFTER INSERT` trigger, `monthly_summary`, and `new_rental` procedures for **D1 & D5**.
