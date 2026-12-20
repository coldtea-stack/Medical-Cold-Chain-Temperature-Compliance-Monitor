# Viva Guide — Understand the Project in Simple Words

Use your own words. Do not memorise code line by line. Understand the reason behind each part.

## 1. Explain your project in 30 seconds

"My project is a Medical Cold-Chain Temperature Compliance Monitor. It is a terminal-based C application that stores temperature readings for medical storage units. I can register a storage unit, set its minimum and maximum temperature, enter readings with date and time, and the program tells me whether each reading is normal, low or high. It saves records in files and creates a summary report. It is a software prototype and does not use a real sensor."

## 2. Common viva questions

**Q1. Why did you select this project?**  
Because temperature records are important in healthcare storage. A structured program can make entering, finding and reviewing records easier than manually checking a register.

**Q2. What is cold-chain storage?**  
It means keeping temperature-sensitive products within the required temperature conditions during storage and handling.

**Q3. Does your project measure temperature automatically?**  
No. The first version accepts manually entered or simulated readings. A sensor connection is outside the current scope.

**Q4. Why did you use C?**  
The assignment requires C and it lets me demonstrate functions, structures, enumerations, arrays, pointers, file handling and modular programming.

**Q5. Why use a structure?**  
A structure groups related information. For example, a storage unit has an ID, name, minimum temperature and maximum temperature. Keeping them together makes the data easier to pass to functions.

**Q6. Why use an enum?**  
An enum represents a fixed set of named values. `COMPLIANCE_NORMAL`, `COMPLIANCE_LOW` and `COMPLIANCE_HIGH` are clearer than using unexplained numbers such as 0, 1 and 2.

**Q7. Why are there multiple .c and .h files?**  
Each module has one responsibility. This makes the program easier to read, test, fix and extend. Header files tell other modules which functions and types are available.

**Q8. Why is main.c small?**  
`main.c` controls the program flow and menu. The actual work is done by separate modules, so the whole application is not mixed into one file.

**Q9. What is input validation?**  
It means checking user data before using or saving it. For example, a date such as 2026-02-30 is rejected because that date does not exist.

**Q10. Why do you check min_temp < max_temp?**  
If the minimum is equal to or greater than the maximum, the allowed interval does not make sense. So the configuration is rejected.

**Q11. Why are the boundaries inclusive?**  
A reading exactly equal to the configured minimum or maximum is still inside the allowed interval. The rule is min <= reading <= max.

**Q12. What is an excursion?**  
An excursion is a reading outside the configured range. In this program, a below-minimum reading is LOW and an above-maximum reading is HIGH.

**Q13. Why store date and time?**  
They tell the user when the reading was entered and help organise the record history.

**Q14. Why use file handling?**  
Without files, data in normal program memory disappears when the application closes. Files preserve records for the next run.

**Q15. What is the purpose of fopen?**  
It opens a file in a selected mode, such as reading (`r`) or writing (`w`). The program checks whether the returned file pointer is valid.

**Q16. Why use fgets instead of unsafe input functions?**  
`fgets` reads a bounded line into a buffer. It helps avoid writing beyond the buffer size.

**Q17. What is the purpose of a Makefile?**  
It automates compilation and common tasks. Instead of manually compiling every source file, I can use `make all`, `make run`, `make test` and `make clean`.

**Q18. Why use gTest if the project is written in C?**  
Google Test is a C++ testing framework. The application logic is still C. The C++ test file calls the C functions using `extern "C"` linkage.

**Q19. What is a unit test?**  
A unit test checks one small function separately. For example, it checks that a reading exactly at the minimum is classified as NORMAL.

**Q20. What is a boundary test?**  
It tests values at the edge of the allowed range. Here, the minimum and maximum temperatures are boundary values.

**Q21. How is compliance percentage calculated?**  
Number of NORMAL readings divided by total valid readings, multiplied by 100. It is reading-based, not time-based.

**Q22. What happens if there are no records?**  
The report says there is no data. The program does not divide by zero.

**Q23. Why store a snapshot of the limits in each reading?**  
Suppose the unit's limits are changed later. The snapshot preserves the limits that applied when the reading was entered, so the old reading can still be evaluated fairly.

**Q24. What is the limitation of the project?**  
It has no sensor, no real-time monitoring and no automatic alert. It is not a certified medical or regulatory compliance system.

**Q25. What can be added in future?**  
Sensor integration, alerting, audit history for limit changes, excursion duration analysis and a graphical dashboard.

## 3. Explain each module in one line

- `main.c`: shows menu and coordinates the application.
- `common.c`: converts status values into readable text.
- `validation.c`: checks IDs, names, temperature values, dates and times.
- `storage_unit.c`: adds and searches storage units.
- `temperature.c`: adds readings and determines NORMAL/LOW/HIGH.
- `file_handler.c`: saves and loads data files.
- `report.c`: calculates statistics and writes the summary report.

## 4. Important code logic to understand

### Compliance
- If reading < minimum: LOW.
- Else if reading > maximum: HIGH.
- Otherwise: NORMAL.

Why use `else if`? Once a reading is below minimum, it cannot also be above maximum when minimum is less than maximum.

### Compliance percentage
`normal_count / total_count * 100`

Why check total_count? To avoid division by zero when there are no records.

### Duplicate IDs
Before inserting a new unit or reading, the program searches existing records. This protects the uniqueness rule.

### File persistence
On start, load files. During exit, save current arrays. This means records remain available after restarting the application.

## 5. Viva practice: answer these yourself

1. Draw the architecture without looking at the report.
2. Explain the difference between a structure and an enumeration.
3. Explain why the minimum and maximum are inclusive.
4. Explain how a duplicate ID is detected.
5. Explain what happens if a data file is missing.
6. Explain how you would test an invalid date.
7. Explain why the report percentage is not the same as time-in-range.
8. Explain why the program is not a certified medical monitor.
