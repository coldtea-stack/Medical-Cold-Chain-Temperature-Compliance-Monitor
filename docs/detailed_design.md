# Detailed Software Design — Template-Aligned Project Document

This document follows the section order of the supplied Mini Project Template. It is written in simple language for design review and viva preparation.

## 1. Project Information

- **Project title:** Medical Cold-Chain Temperature Compliance Monitor
- **Engineering domain:** Healthcare
- **Student name / roll / division:** To be filled by student
- **Repository name:** medical-cold-chain-temperature-monitor
- **GitHub link:** Add after repository creation
- **Individual project declaration:** The student must confirm that the final design, code, tests, Makefile and documentation are understood and individually maintained.

## 2. Engineering Scenario

### 2.1 Scenario description
Healthcare facilities may keep temperature-sensitive items in refrigerators. Staff enter readings into a register. The software organises unit details, limits, readings, dates and times so the user can retrieve and analyse them.

### 2.2 Problem statement
In healthcare storage environments, staff need to maintain temperature records for multiple storage units. Manual records can be difficult to validate, search and analyse. The proposed software provides structured record entry, range checking, file storage, searching and summary reports so that users can review recorded conditions more consistently.

### 2.3 Proposed solution
A terminal menu application written in C. It registers units, accepts readings, validates fields, determines NORMAL/LOW/HIGH, stores records in files and generates a report.

### 2.4 Target users
Hospital storage staff, pharmacy personnel, laboratory personnel and storage supervisors.

## 3. Project Scope

### 3.1 In-scope
1. Register storage units.
2. Configure limits separately for each unit.
3. Enter temperature/date/time records.
4. Validate input and classify readings.
5. Save and load records.
6. View and search readings.
7. Generate summary reports.

### 3.2 Out-of-scope
1. Sensor/IoT connection and real-time monitoring.
2. Automatic refrigerator control.
3. Cloud, mobile app and remote alerts.
4. Medical certification or regulatory decisions.

### 3.3 Assumptions
1. Temperature is entered in degrees Celsius.
2. Each storage unit has a unique ID.
3. Minimum and maximum limits are inclusive.
4. Readings are entered manually in the first version.
5. A reading stores a snapshot of the limits used at entry.

### 3.4 Constraints
1. Terminal interface only.
2. Local text-file storage.
3. Fixed maximum array capacities.
4. gTest requires a C++ compiler and Google Test library.

## 4. Requirements

### 4.1 Functional requirements

| ID | Requirement | Priority | Verification |
|---|---|---|---|
| FR-01 | Register a storage unit with a unique ID. | High | Test/demo |
| FR-02 | Store min/max temperature limits for each unit. | High | Test |
| FR-03 | Reject invalid limits where min >= max. | High | Test |
| FR-04 | Add a dated and timed reading for an existing unit. | High | Test/demo |
| FR-05 | Validate ID, temperature, date and time. | High | Negative tests |
| FR-06 | Classify a reading as NORMAL, LOW or HIGH. | High | Boundary tests |
| FR-07 | Prevent duplicate record IDs. | High | Test |
| FR-08 | Save and load unit and reading files. | High | File test/demo |
| FR-09 | Display all records and search by unit ID. | Medium | Demo |
| FR-10 | Calculate counts, average, minimum and maximum. | Medium | Test |
| FR-11 | Calculate reading-based compliance percentage. | Medium | Test |
| FR-12 | Generate a text summary report. | Medium | Demo |

### 4.2 Non-functional requirements

| ID | Requirement | Verification |
|---|---|---|
| NFR-01 | Compile with -Wall -Wextra -Wpedantic without warnings. | Build output |
| NFR-02 | Use modular C files and headers. | Code review |
| NFR-03 | Handle invalid input without crashing. | Negative testing |
| NFR-04 | Test important functions using gTest. | Test output |
| NFR-05 | Provide all, run, test and clean Makefile targets. | Build demo |
| NFR-06 | Maintain source and documentation in GitHub. | Repository review |
| NFR-07 | Use meaningful names and comments. | Code review |

### 4.3 Requirement traceability

| Requirement | Module | Function/feature | Test |
|---|---|---|---|
| FR-01 | storage_unit | add_storage_unit | UT-07, UT-08 |
| FR-03 | validation/storage_unit | validate_temperature_limits, add_storage_unit | UT-09 |
| FR-05 | validation | validate_storage_id, validate_date, validate_time | UT-01 to UT-06 |
| FR-06 | temperature | determine_compliance | UT-10 to UT-13 |
| FR-04 | temperature | add_temperature_record | UT-14 |
| FR-10/11 | report | calculate_report_stats | UT-15, UT-16 |
| FR-08 | file_handler | load/save functions | Manual integration test |

## 5. High-Level Architecture

### 5.1 Architecture description
`main.c` controls the menu. Storage-unit functions manage unit details. Temperature functions manage readings. Validation functions check user data. Compliance logic classifies readings. File-handler functions preserve records. Report functions calculate and write summaries.

### 5.2 Architecture diagram

```text
                  USER
                    |
                    v
             TERMINAL MENU
                 main.c
                    |
       +------------+-------------+
       |            |             |
       v            v             v
 Storage Unit  Temperature     Report
   Module        Module        Module
       |            |             |
       +------ Validation --------+
                    |
                    v
                File Handler
                    |
                    v
          Local text files / report
```

### 5.3 High-level workflow
1. Start application.
2. Load existing unit and reading files.
3. Display menu.
4. Read and validate menu choice.
5. Call the selected module.
6. Display result or error.
7. Repeat until Exit.
8. Save data and close the application.

## 6. Module Design

### 6.1 Module summary

| Module | Source | Header | Responsibility |
|---|---|---|---|
| Main | src/main.c | — | Menu and overall control |
| Common | src/common.c | include/common.h | Shared types and status text |
| Validation | src/validation.c | include/validation.h | Validate IDs, dates, times and temperatures |
| Storage unit | src/storage_unit.c | include/storage_unit.h | Add and find units |
| Temperature | src/temperature.c | include/temperature.h | Classify and add readings |
| File handler | src/file_handler.c | include/file_handler.h | Load/save data |
| Report | src/report.c | include/report.h | Calculate and write summaries |

### 6.2 Detailed module descriptions

**Main application**
- Purpose: connect the menu to the application logic.
- Functions: input helpers, menu handlers, `main`.
- Data: fixed arrays of units and readings.
- Dependencies: all application modules.
- Errors: invalid menu entry, file load/save failure.

**Validation**
- Purpose: stop invalid data entering the program.
- Public functions: `validate_storage_id`, `validate_unit_name`, `validate_temperature`, `validate_temperature_limits`, `validate_date`, `validate_time`.
- Data: receives values; owns no records.
- Errors: invalid argument or invalid input.

**Storage unit**
- Purpose: maintain registered storage-unit information.
- Public functions: `add_storage_unit`, `find_storage_unit_by_id`.
- Data: `StorageUnit_t`.
- Dependencies: validation.
- Errors: duplicate, invalid input, capacity reached.

**Temperature**
- Purpose: classify and store temperature readings.
- Public functions: `determine_compliance`, `add_temperature_record`.
- Data: `TemperatureRecord_t`.
- Dependencies: storage unit and validation.
- Errors: invalid input, duplicate record, unit not found, capacity reached.

**File handler**
- Purpose: preserve application records after exit.
- Public functions: load/save storage units and temperature records.
- Data: text files.
- Dependencies: shared types, validation and record insertion.
- Errors: file error or invalid file data.

**Report**
- Purpose: calculate statistics and write a readable report.
- Public functions: `calculate_report_stats`, `write_report`.
- Data: temperature records and `ReportStats_t`.
- Dependencies: compliance logic.
- Errors: invalid argument or file error.

## 7. Data Design

### 7.1 Structures

**StorageUnit_t** represents one refrigerator/storage unit:
```c
typedef struct
{
    char storage_id[STORAGE_ID_SIZE];
    char unit_name[UNIT_NAME_SIZE];
    double min_temp;
    double max_temp;
} StorageUnit_t;
```

**TemperatureRecord_t** represents one reading:
```c
typedef struct
{
    unsigned int record_id;
    char storage_id[STORAGE_ID_SIZE];
    double temperature;
    char date[DATE_SIZE];
    char time[TIME_SIZE];
    double min_temp_at_reading;
    double max_temp_at_reading;
} TemperatureRecord_t;
```

The two limit fields are a **snapshot**. They preserve the limits that applied when the reading was entered. Without this snapshot, changing a unit's limits later could change how old readings appear.

**ReportStats_t** stores calculated report results: counts, average, minimum, maximum and percentage.

### 7.2 Enumerations

`ComplianceStatus_t`: `COMPLIANCE_NORMAL`, `COMPLIANCE_LOW`, `COMPLIANCE_HIGH`.

`Status_t`: success, invalid argument, invalid input, duplicate, not found, capacity reached, file error and data error.

Why use enums? They give meaningful names to fixed choices instead of unexplained numbers.

### 7.3 Constants

| Constant | Value | Purpose |
|---|---:|---|
| MAX_STORAGE_UNITS | 50 | Maximum unit records |
| MAX_TEMPERATURE_RECORDS | 1000 | Maximum readings |
| STORAGE_ID_SIZE | 16 | ID buffer including null terminator |
| UNIT_NAME_SIZE | 40 | Name buffer including null terminator |
| DATE_SIZE | 11 | YYYY-MM-DD plus null |
| TIME_SIZE | 6 | HH:MM plus null |

### 7.4 Data dictionary

| Data item | Type | Rule | Meaning |
|---|---|---|---|
| storage_id | char[16] | 1–15 letters/digits/-/_ | Unit identifier |
| unit_name | char[40] | 1–39 characters; no pipe | Unit display name |
| min_temp | double | finite and less than max | Lower limit |
| max_temp | double | finite and greater than min | Upper limit |
| record_id | unsigned int | positive and unique | Reading identifier |
| temperature | double | finite | Entered temperature in °C |
| date | char[11] | Valid YYYY-MM-DD, years 2000–2100 | Reading date |
| time | char[6] | Valid HH:MM, 24-hour | Reading time |
| min_temp_at_reading | double | finite and below max snapshot | Lower limit at entry |
| max_temp_at_reading | double | finite and above min snapshot | Upper limit at entry |

## 8. Function Design

### 8.1 `validate_storage_id`
- Module: validation
- Prototype: `Status_t validate_storage_id(const char *storage_id);`
- Purpose: check ID is non-empty, within size and uses permitted characters.
- Parameter: input pointer to ID string.
- Return: `STATUS_SUCCESS`, `STATUS_INVALID_INPUT` or `STATUS_INVALID_ARGUMENT`.
- Precondition: pointer may be null; function checks it.
- Postcondition: no data is modified.
- Tests: UT-01, UT-02, UT-03.

### 8.2 `add_storage_unit`
- Module: storage_unit
- Prototype: `Status_t add_storage_unit(StorageUnit_t units[], size_t *unit_count, const StorageUnit_t *new_unit);`
- Purpose: validate and add a unique unit.
- Parameters: array, current count pointer, new unit pointer.
- Return: success, invalid argument/input, duplicate or capacity reached.
- Precondition: array has MAX_STORAGE_UNITS capacity.
- Postcondition: count increases by one only on success.
- Tests: UT-07, UT-08, UT-09.

### 8.3 `determine_compliance`
- Module: temperature
- Prototype: `ComplianceStatus_t determine_compliance(double temperature, double min_temp, double max_temp);`
- Purpose: classify one temperature.
- Rule: below min = LOW; above max = HIGH; otherwise NORMAL.
- Return: one `ComplianceStatus_t` value.
- Tests: UT-10, UT-11, UT-12, UT-13.

### 8.4 `add_temperature_record`
- Module: temperature
- Prototype: `Status_t add_temperature_record(TemperatureRecord_t records[], size_t *record_count, const StorageUnit_t units[], size_t unit_count, const TemperatureRecord_t *new_record);`
- Purpose: validate, check unit exists, reject duplicate ID and add a reading with a limit snapshot.
- Return: status code.
- Postcondition: record count increases only when successful.
- Tests: UT-14.

### 8.5 `calculate_report_stats`
- Module: report
- Prototype: `Status_t calculate_report_stats(const TemperatureRecord_t records[], size_t record_count, const char *storage_id, ReportStats_t *stats);`
- Purpose: calculate counts, average, min, max and reading-based compliance.
- Return: status code.
- Special case: zero records produces `has_data = false`; no division by zero.
- Tests: UT-15, UT-16.

## 9. Input-Validation Plan

| Input | Source | Rule | Invalid example | Behaviour |
|---|---|---|---|---|
| Unit ID | User/file | 1–15 permitted characters | `VACC 01` | Reject |
| Unit name | User/file | Non-empty, below max length, no `|` | empty | Reject |
| Limits | User/file | Finite, min < max | 8 and 2 | Reject |
| Temperature | User/file | Finite number | NaN | Reject |
| Date | User/file | Real date YYYY-MM-DD | 2026-02-30 | Reject |
| Time | User/file | 00:00–23:59 | 25:70 | Reject |
| Record ID | User/file | Positive and unique | 0 / duplicate | Reject |
| Unit reference | User | Must already exist | VACC-99 | Not found |

The application reads a complete line first, then converts and validates it. This is safer than directly scanning user input into variables without checking the result.

## 10. File-Handling Design

### 10.1 File summary

| File | Purpose | Format |
|---|---|---|
| data/storage_units.csv | Unit records | Pipe-separated text |
| data/temperature_records.csv | Reading history and limit snapshots | Pipe-separated text |
| reports/summary_report.txt | Human-readable report | Text |

### 10.2 Record format

Unit:
`VACC-01|Vaccine Fridge|2.000000|8.000000`

Reading:
`1|VACC-01|4.500000|2026-12-20|10:30|2.000000|8.000000`

The pipe character separates fields. Unit names and IDs are validated so they cannot contain the separator.

### 10.3 File operations

| Operation | Module | C function | Failure handling |
|---|---|---|---|
| Open/read | file_handler | fopen, fgets | Return file/data error |
| Write | file_handler | fopen, fprintf | Return file error |
| Close | file_handler | fclose | Check result |
| Report creation | report | fopen, fprintf, fclose | Display failure |

### 10.4 File errors
- Missing file: treated as an empty dataset on first run.
- Cannot open: return file error.
- Empty file: valid empty dataset.
- Invalid line: return data error.
- Read/write/close failure: report failure; do not claim successful save.

## 11. Error-Handling Strategy

### 11.1 Status representation
`Status_t` in `common.h` represents success and common failure categories.

### 11.2 Error catalogue

| Error | Condition | Detection | User behaviour |
|---|---|---|---|
| ERR-01 | Invalid user value | validation | Explain and ask again |
| ERR-02 | Duplicate ID | storage/record module | Do not insert duplicate |
| ERR-03 | Unit not found | temperature module | Ask user to register/select valid unit |
| ERR-04 | File failure | file handler/report | Display warning and avoid false success |
| ERR-05 | Full array | insertion function | Refuse extra record safely |
| ERR-06 | Corrupt file line | file handler | Report invalid data |

### 11.3 Recovery
An invalid operation does not increase record counts. The menu continues after ordinary input errors. A file-load error is displayed at startup. The user should correct a malformed data file before relying on its contents.

## 12. Coding Standards Plan

### 12.1 Naming
- Source files: lowercase snake_case, e.g. `file_handler.c`.
- Headers: same name with `.h`.
- Functions: lowercase snake_case, e.g. `add_storage_unit`.
- Local variables: descriptive snake_case.
- Structures/enums: PascalCase with `_t` suffix.
- Constants: uppercase snake_case.

### 12.2 Formatting
- Four spaces for indentation.
- Braces consistently placed.
- One statement per line.
- Compiler flags: `-std=c11 -Wall -Wextra -Wpedantic`.
- Comments explain intent and non-obvious decisions.

### 12.3 Function rules
- One responsibility per function.
- Validate pointer arguments.
- Return meaningful status.
- Avoid hidden global state in reusable modules.
- Check file and library function results.

### 12.4 Prohibited practices
- No complete application in `main.c`.
- No unsafe input functions such as `gets`.
- No unexplained magic numbers.
- No ignored return values.
- No unused variables or copied code that the student cannot explain.

## 13. Application Flow

### 13.1 Main flow
Start -> load files -> show menu -> read choice -> validate choice -> call selected module -> show result -> repeat -> save -> exit.

### 13.2 Add-reading flow
1. Ask for record ID, unit ID, temperature, date and time.
2. Validate each field.
3. Confirm the unit ID exists.
4. Reject duplicate record ID.
5. Copy the unit's configured limits into the record.
6. Add record and show NORMAL/LOW/HIGH.
7. Save when the user exits.

## 14. Unit-Test Plan

### 14.1 Functions selected
- Validation functions: invalid strings and dates must be rejected.
- Storage insertion: duplicates and invalid limits must not be added.
- Compliance function: exact boundaries and out-of-range values must be classified correctly.
- Report calculation: percentage and empty-data cases must be correct.

### 14.2 Test cases

| ID | Function | Category | Input/condition | Expected result | Requirement |
|---|---|---|---|---|---|
| UT-01 | validate_storage_id | Positive | VACC-01 | Success | FR-05 |
| UT-02 | validate_storage_id | Negative | Empty string | Invalid input | FR-05 |
| UT-03 | validate_storage_id | Negative | VACC 01 | Invalid input | FR-05 |
| UT-04 | validate_date | Positive | 2024-02-29 | Success | FR-05 |
| UT-05 | validate_date | Negative | 2026-02-30 | Invalid input | FR-05 |
| UT-06 | validate_time | Negative | 25:70 | Invalid input | FR-05 |
| UT-07 | add_storage_unit | Positive | New valid unit | Added | FR-01 |
| UT-08 | add_storage_unit | Negative | Duplicate unit ID | Duplicate | FR-01 |
| UT-09 | add_storage_unit | Boundary/negative | Equal limits | Invalid input | FR-03 |
| UT-10 | determine_compliance | Boundary | Exactly minimum | NORMAL | FR-06 |
| UT-11 | determine_compliance | Boundary | Exactly maximum | NORMAL | FR-06 |
| UT-12 | determine_compliance | Negative | Below minimum | LOW | FR-06 |
| UT-13 | determine_compliance | Negative | Above maximum | HIGH | FR-06 |
| UT-14 | add_temperature_record | Negative | Unknown unit | Not found | FR-04 |
| UT-15 | calculate_report_stats | Positive | 1 normal / 1 high | 50% | FR-11 |
| UT-16 | calculate_report_stats | Boundary | No records | No data, no divide by zero | FR-11 |

### 14.3 Test setup
Tests use local arrays and known values. They do not depend on application menu input. Each test starts with its own data, so test order does not matter. File tests can use temporary filenames and remove them after use.

### 14.4 Test command
`make test`

## 15. Makefile Design

Targets:
- `make all`: compile application.
- `make run`: compile if needed and run application.
- `make test`: compile test executable and run gTest.
- `make clean`: remove generated build directory.

Build configuration:
- C compiler: gcc
- C++ compiler: g++
- C flags: `-std=c11 -Wall -Wextra -Wpedantic -Iinclude`
- C++ flags: `-std=c++17 -Wall -Wextra -Wpedantic -Iinclude`
- gTest link flags: `-lgtest -lgtest_main -pthread`

## 16. Repository Structure

```text
medical_cold_chain_project/
├── src/
├── include/
├── tests/
├── data/
├── reports/
├── docs/
├── Makefile
├── README.md
└── .gitignore
```

## 17. Git and GitHub Plan

Suggested commit milestones:
1. `Create initial project structure`
2. `Add shared data types and validation`
3. `Implement storage unit management`
4. `Implement temperature record and status logic`
5. `Add file storage and report generation`
6. `Add Google Test cases`
7. `Add Makefile build and test targets`
8. `Complete README and design documentation`

Do not commit object files, executables, generated reports or temporary files. Add the final repository link after publication.

## 18. Implementation Status

This package contains a prepared source-code baseline and documentation. The student must build and run it locally, verify all test cases, fix any environment-specific issues and update this section with actual evidence. Do not mark GitHub publication complete before it exists.

## 19. Test Execution Results

**Not yet verified on the student's Windows/MinGW environment.**

After running `make all` and `make test`, record:
- Build result and compiler output.
- Total tests, passed and failed.
- Actual test output.
- Manual test outcomes for normal use, invalid input, boundary values, missing unit and file failure.

## 20. README Checklist

The root README includes project purpose, domain, problem, solution, features, architecture, module structure, C concepts, coding standards, build/run/test commands, data format, test summary, limitations and future enhancements. Add student and repository details before final submission.

## 21. Demonstration Plan

1. Introduce the healthcare storage scenario.
2. Explain the manual-record problem.
3. Show requirements and architecture.
4. Explain the folder and module structure.
5. Run `make all`.
6. Run `make run`.
7. Register a unit and enter normal/low/high readings.
8. Demonstrate invalid date/time or duplicate ID handling.
9. Generate a report.
10. Run `make test`.
11. Show Git commits and GitHub repository.
12. Explain limitations and future work.

## 22. Reflection

Complete this after implementation. Do not invent challenges or claim results before doing the work. Explain what you actually learned, what failed, how you corrected it and what you would improve.

## 23. Final Submission Checklist

- [ ] Student details completed.
- [ ] Proposal and detailed design reviewed.
- [ ] Code compiled without warnings.
- [ ] `make all`, `make run`, `make test`, `make clean` verified.
- [ ] At least 10 meaningful gTest cases pass.
- [ ] Manual tests performed.
- [ ] README completed.
- [ ] Git history contains meaningful commits.
- [ ] GitHub repository cloned and verified.
- [ ] Final report reflects actual implementation.

## 24. Final Submission Information

- Project title: Medical Cold-Chain Temperature Compliance Monitor
- Domain: Healthcare
- Student name: [Fill]
- Roll number: [Fill]
- Division/batch: [Fill]
- GitHub URL: [Fill after publication]
- Proposal: `docs/project_proposal.md`
- Detailed design: `docs/detailed_design.md`
- README: `README.md`
- Build: `make all`
- Run: `make run`
- Unit tests: `make test`
