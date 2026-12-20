# Medical Cold-Chain Temperature Compliance Monitor

**Domain:** Healthcare storage management  
**Language:** C  
**Interface:** Terminal-based menu application  
**Project type:** Individual C Programming and Software Engineering mini project

## 1. What does this project do?

This application keeps temperature records for storage units such as medical refrigerators. A user can register a storage unit, set its allowed minimum and maximum temperature, enter a dated reading, see whether the reading is normal/low/high, search records and generate a summary report.

The limits are configured for each storage unit. The often-used example of 2°C to 8°C in sample demonstrations is only an example, not a universal medical rule.

**Important limitation:** This is an educational record-management program. It does not read a physical sensor, control a refrigerator, issue real-time alerts or certify medical/regulatory compliance.

## 2. Why did we build it this way?

- **Structures** keep related information (unit ID, name and limits) together.
- **Enumerations** represent fixed results such as NORMAL, LOW and HIGH.
- **Functions and modules** divide the work into small parts that can be understood and tested.
- **Validation** prevents malformed dates, times, IDs and invalid limits from entering the system.
- **Files** preserve records after the program closes.
- **gTest** checks important functions automatically.
- **Makefile** gives standard commands to build, run, test and clean the project.

## 3. Features

1. Register a storage unit with unique ID and configurable temperature limits.
2. View registered units.
3. Add temperature readings with date and time.
4. Classify readings as NORMAL, LOW or HIGH.
5. View all records or search by storage-unit ID.
6. Generate a report with counts, average, minimum, maximum and reading-based compliance percentage.
7. Save and load records from text files.

## 4. Project structure

```text
medical_cold_chain_project/
├── src/
│   ├── main.c
│   ├── common.c
│   ├── validation.c
│   ├── storage_unit.c
│   ├── temperature.c
│   ├── file_handler.c
│   └── report.c
├── include/
│   ├── common.h
│   ├── validation.h
│   ├── storage_unit.h
│   ├── temperature.h
│   ├── file_handler.h
│   └── report.h
├── tests/
│   └── test_core.cpp
├── data/
├── reports/
├── docs/
├── Makefile
├── README.md
└── .gitignore
```

## 5. Build requirements

- GCC C compiler
- G++ C++ compiler
- GNU Make
- Google Test development library

The application itself is written in C. The test file is C++ because Google Test is a C++ testing framework. The tests call C functions through `extern "C"` declarations.

## 6. Build and run

Open a terminal in the project root:

```sh
make all
make run
```

To run automated tests:

```sh
make test
```

To remove generated build files:

```sh
make clean
```

The Makefile uses `-Wall -Wextra -Wpedantic` for the C and C++ compilation.

If Google Test is installed in a non-standard location, provide its include/library flags through your compiler environment or adjust `GTEST_LIBS` in the Makefile. Do not remove the test target from the final submission.

## 7. Example use

1. Select `1` and register a unit:
   - ID: `VACC-01`
   - Name: `Vaccine Fridge`
   - Minimum: `2`
   - Maximum: `8`
2. Select `3` and add a reading:
   - Record ID: `1`
   - Storage ID: `VACC-01`
   - Temperature: `4.5`
   - Date: `2026-12-20`
   - Time: `10:30`
3. The application classifies 4.5°C as `NORMAL` because it is between the configured limits, inclusive.
4. Select `6` to generate a summary report.

## 8. Data format

`data/storage_units.csv` uses pipe-separated text records:

```text
VACC-01|Vaccine Fridge|2.000000|8.000000
```

`data/temperature_records.csv` stores the record ID, unit ID, reading, date, time and the limit snapshot used when the reading was entered:

```text
1|VACC-01|4.500000|2026-12-20|10:30|2.000000|8.000000
```

The saved limit snapshot is important: if a unit's configured limits are changed in a later version, an old reading can still be assessed using the limits that applied when it was entered.

## 9. Compliance calculation

A reading is NORMAL if:

`minimum temperature <= reading <= maximum temperature`

A reading below the minimum is LOW. A reading above the maximum is HIGH.

The report's compliance percentage is:

`(number of NORMAL readings / total valid readings) * 100`

This is a **reading-based percentage**, not a measure of the total time spent within range.

## 10. Unit tests

The Google Test suite includes positive, negative and boundary cases for:
- ID/date/time validation
- Storage-unit insertion and duplicate detection
- Inclusive minimum and maximum temperature boundaries
- LOW and HIGH classification
- Missing storage-unit handling
- Report percentage calculation and empty-data handling

Run with `make test`. Record the actual number of passed/failed tests after running it on your machine.

## 11. Known limitations

- Readings are entered manually; there is no sensor connection.
- Data is stored locally in text files.
- The first version uses fixed-size arrays.
- The report percentage is based on reading count, not elapsed time.
- This is not a certified monitoring or regulatory-compliance product.

## 12. Future enhancements

- Sensor/CSV import
- User authentication
- Audit history for threshold changes
- Excursion duration analysis using timestamp intervals
- Graphical dashboard

## 13. Student information

- Student name: [Enter your name]
- Roll number: [Enter roll number]
- Division/batch: [Enter division]
- GitHub repository: [Add after publishing]

## 14. Academic integrity

Understand and be prepared to explain every module and test. Maintain your own Git history and make changes yourself. Do not submit another student's design or code as your own.
