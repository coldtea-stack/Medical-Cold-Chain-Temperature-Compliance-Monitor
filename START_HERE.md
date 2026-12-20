# START HERE — Read this first

You are a beginner, so do not try to understand every file at once.

## Recommended order

1. Read `README.md` to understand what the application does.
2. Read `docs/VIVA_GUIDE.md` to learn the purpose of each concept.
3. Open `include/common.h`. Understand the structures and enums first.
4. Read `src/validation.c`. It checks data before we trust it.
5. Read `src/storage_unit.c`. It adds a unit and prevents duplicate IDs.
6. Read `src/temperature.c`. It checks the unit and classifies the reading.
7. Read `src/file_handler.c`. It saves and loads data.
8. Read `src/report.c`. It calculates statistics.
9. Read `src/main.c` last. It connects everything through the menu.

## Why this order?

We start with the data because every module uses it. Then we learn validation, then the operations that use validated data, then storage and reports. `main.c` comes last because it mostly calls the other modules.

## First practical exercise

Register one storage unit:
- ID: `VACC-01`
- Name: `Vaccine Fridge`
- Minimum: `2`
- Maximum: `8`

Then enter three readings:
- 4.5 -> NORMAL
- 1.5 -> LOW
- 8.5 -> HIGH

Explain why each result occurs before moving to the next feature.

## Important

Do not claim the project is complete just because the files exist. Build it, run it, test it, understand it, make your own Git commits and verify the GitHub repository.
