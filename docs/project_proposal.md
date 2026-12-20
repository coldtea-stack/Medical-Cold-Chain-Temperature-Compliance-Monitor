# Project Proposal

## 1. Project Information

- **Title:** Medical Cold-Chain Temperature Compliance Monitor
- **Engineering domain:** Healthcare storage management
- **Student:** [Enter name]
- **Roll number:** [Enter roll number]
- **Division/batch:** [Enter division]
- **Repository:** medical-cold-chain-temperature-monitor
- **Interface:** Terminal-based
- **Language:** C

## 2. Engineering Scenario

Hospitals, pharmacies and laboratories may store temperature-sensitive medical products in refrigerators or other controlled storage units. Staff need to record temperature observations and compare them with the permitted limits for the particular product or unit. Manual registers make searching, checking and preparing summaries time-consuming.

## 3. Problem Statement

In healthcare storage environments, staff need to maintain temperature records for multiple storage units. Manual records can be difficult to validate, search and analyse. The proposed software provides structured record entry, range checking, file storage, searching and summary reports so that users can review recorded conditions more consistently.

## 4. Proposed Solution

A menu-driven C application will register storage units, store configurable minimum and maximum temperature limits, accept dated readings, classify readings as NORMAL/LOW/HIGH, save records to text files, search records and generate summary reports.

## 5. Target Users

- Hospital storage staff
- Pharmacy personnel
- Laboratory personnel
- Storage supervisors

## 6. Scope

### In scope
- Register and list storage units
- Configure per-unit temperature limits
- Enter temperature readings with date/time
- Validate input
- Determine reading status
- Save/load text records
- Search by storage-unit ID
- Generate summary statistics and a report

### Out of scope
- Physical sensors and real-time monitoring
- Refrigerator control
- Cloud or mobile application
- SMS/email alerts
- Medical certification or regulatory approval

## 7. Requirements

See the full requirement and traceability tables in `docs/detailed_design.md`.

## 8. Architecture

Terminal menu -> application modules -> validation/compliance logic -> file handling -> text data and report files.

## 9. Planned C Concepts

Structures, enumerations, functions, arrays, strings, pointers, constants, file handling, validation, status codes and modular multi-file compilation.

## 10. Project Limitations

The first version uses manually entered readings and local text files. Compliance percentage is based on the number of readings, not elapsed time. Temperature limits must be configured according to relevant product/storage instructions. This application is an educational prototype, not a certified monitoring system.
