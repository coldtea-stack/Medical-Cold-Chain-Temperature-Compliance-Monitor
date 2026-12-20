#include "common.h"
#include "file_handler.h"
#include "report.h"
#include "storage_unit.h"
#include "temperature.h"
#include "validation.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static StorageUnit_t storage_units[MAX_STORAGE_UNITS];
static TemperatureRecord_t temperature_records[MAX_TEMPERATURE_RECORDS];
static size_t storage_unit_count = 0;
static size_t temperature_record_count = 0;

static bool read_line(const char *prompt, char *buffer, size_t size)
{
    size_t length;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return false;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n')
    {
        buffer[length - 1] = '\0';
    }
    else
    {
        int character;
        while ((character = getchar()) != '\n' && character != EOF)
        {
            /* Discard the rest of an overlong input line. */
        }
    }

    return true;
}

static bool read_double_value(const char *prompt, double *value)
{
    char input[64];
    char *end_pointer;
    double parsed_value;

    if (value == NULL || !read_line(prompt, input, sizeof(input)))
    {
        return false;
    }

    errno = 0;
    parsed_value = strtod(input, &end_pointer);
    if (input[0] == '\0' || end_pointer == input ||
        *end_pointer != '\0' || errno == ERANGE)
    {
        return false;
    }

    *value = parsed_value;
    return true;
}

static bool read_unsigned_value(const char *prompt, unsigned int *value)
{
    char input[32];
    char *end_pointer;
    unsigned long parsed_value;

    if (value == NULL || !read_line(prompt, input, sizeof(input)))
    {
        return false;
    }

    errno = 0;
    parsed_value = strtoul(input, &end_pointer, 10);
    if (input[0] == '\0' || end_pointer == input ||
        *end_pointer != '\0' || errno == ERANGE ||
        parsed_value == 0 || parsed_value > 4294967295UL)
    {
        return false;
    }

    *value = (unsigned int)parsed_value;
    return true;
}

static void show_result(Status_t status)
{
    if (status == STATUS_SUCCESS)
    {
        puts("Operation completed successfully.");
    }
    else
    {
        printf("Operation failed: %s\n", status_to_string(status));
    }
}

static void add_unit_menu(void)
{
    StorageUnit_t unit = {0};

    if (!read_line("Storage ID (example: VACC-01): ",
                   unit.storage_id, sizeof(unit.storage_id)) ||
        !read_line("Storage unit name: ",
                   unit.unit_name, sizeof(unit.unit_name)) ||
        !read_double_value("Minimum temperature (C): ", &unit.min_temp) ||
        !read_double_value("Maximum temperature (C): ", &unit.max_temp))
    {
        puts("Invalid input. Please enter the values again.");
        return;
    }

    show_result(add_storage_unit(storage_units, &storage_unit_count, &unit));
}

static void list_units(void)
{
    if (storage_unit_count == 0)
    {
        puts("No storage units are registered.");
        return;
    }

    puts("\nREGISTERED STORAGE UNITS");
    puts("ID              NAME                         MIN (C)   MAX (C)");
    for (size_t i = 0; i < storage_unit_count; ++i)
    {
        printf("%-15s %-28s %7.2f %9.2f\n",
               storage_units[i].storage_id,
               storage_units[i].unit_name,
               storage_units[i].min_temp,
               storage_units[i].max_temp);
    }
}

static void add_reading_menu(void)
{
    TemperatureRecord_t record = {0};

    if (!read_unsigned_value("Record ID (positive number): ",
                             &record.record_id) ||
        !read_line("Storage ID: ", record.storage_id,
                   sizeof(record.storage_id)) ||
        !read_double_value("Temperature (C): ", &record.temperature) ||
        !read_line("Date (YYYY-MM-DD): ", record.date,
                   sizeof(record.date)) ||
        !read_line("Time (HH:MM, 24-hour): ", record.time,
                   sizeof(record.time)))
    {
        puts("Invalid input. No reading was saved.");
        return;
    }

    show_result(add_temperature_record(temperature_records,
                                       &temperature_record_count,
                                       storage_units, storage_unit_count,
                                       &record));

    if (temperature_record_count > 0 &&
        temperature_records[temperature_record_count - 1].record_id ==
            record.record_id)
    {
        const TemperatureRecord_t *saved =
            &temperature_records[temperature_record_count - 1];
        ComplianceStatus_t status =
            determine_compliance(saved->temperature,
                                 saved->min_temp_at_reading,
                                 saved->max_temp_at_reading);
        printf("Reading status: %s\n", compliance_to_string(status));
    }
}

static void list_readings(const char *filter_id)
{
    bool found = false;

    puts("\nTEMPERATURE RECORDS");
    for (size_t i = 0; i < temperature_record_count; ++i)
    {
        const TemperatureRecord_t *record = &temperature_records[i];

        if (filter_id != NULL && strcmp(filter_id, record->storage_id) != 0)
        {
            continue;
        }

        found = true;
        printf("Record: %u | Unit: %s | %.2f C | %s %s | %s\n",
               record->record_id, record->storage_id, record->temperature,
               record->date, record->time,
               compliance_to_string(determine_compliance(
                   record->temperature, record->min_temp_at_reading,
                   record->max_temp_at_reading)));
    }

    if (!found)
    {
        puts("No matching readings were found.");
    }
}

static void report_menu(void)
{
    char storage_id[STORAGE_ID_SIZE];
    const char *filter = NULL;
    Status_t result;

    if (!read_line("Storage ID for one unit, or press Enter for all: ",
                   storage_id, sizeof(storage_id)))
    {
        puts("Could not read selection.");
        return;
    }

    if (storage_id[0] != '\0')
    {
        if (find_storage_unit_by_id(storage_units, storage_unit_count,
                                    storage_id) < 0)
        {
            puts("Storage unit not found.");
            return;
        }
        filter = storage_id;
    }

    result = write_report(REPORT_FILE, temperature_records,
                          temperature_record_count, filter);
    show_result(result);

    if (result == STATUS_SUCCESS)
    {
        printf("Report saved to %s\n", REPORT_FILE);
    }
}

static void save_all_data(void)
{
    Status_t units_result =
        save_storage_units(STORAGE_FILE, storage_units, storage_unit_count);
    Status_t records_result =
        save_temperature_records(RECORD_FILE, temperature_records,
                                 temperature_record_count);

    if (units_result != STATUS_SUCCESS || records_result != STATUS_SUCCESS)
    {
        puts("Warning: one or more data files could not be saved.");
    }
}

int main(void)
{
    int choice;
    char input[32];

    Status_t unit_load = load_storage_units(STORAGE_FILE,
                                            storage_units,
                                            &storage_unit_count);
    Status_t record_load = load_temperature_records(RECORD_FILE,
                                                      temperature_records,
                                                      &temperature_record_count);

    puts("==============================================");
    puts(" MEDICAL COLD-CHAIN TEMPERATURE MONITOR");
    puts("==============================================");

    if (unit_load != STATUS_SUCCESS || record_load != STATUS_SUCCESS)
    {
        puts("Warning: saved data could not be fully loaded.");
        puts("Check the data files before adding new records.");
    }

    do
    {
        puts("\nMAIN MENU");
        puts("1. Register a storage unit");
        puts("2. View storage units");
        puts("3. Add a temperature reading");
        puts("4. View all temperature readings");
        puts("5. Search readings by storage ID");
        puts("6. Generate summary report");
        puts("0. Save and exit");

        if (!read_line("Enter your choice: ", input, sizeof(input)))
        {
            choice = 0;
        }
        else
        {
            char *end_pointer;
            long parsed_choice = strtol(input, &end_pointer, 10);
            if (input[0] == '\0' || *end_pointer != '\0')
            {
                choice = -1;
            }
            else
            {
                choice = (int)parsed_choice;
            }
        }

        switch (choice)
        {
            case 1: add_unit_menu(); break;
            case 2: list_units(); break;
            case 3: add_reading_menu(); break;
            case 4: list_readings(NULL); break;
            case 5:
            {
                char storage_id[STORAGE_ID_SIZE];
                if (read_line("Enter storage ID: ", storage_id,
                              sizeof(storage_id)))
                {
                    list_readings(storage_id);
                }
                break;
            }
            case 6: report_menu(); break;
            case 0: save_all_data(); puts("Data saved. Goodbye."); break;
            default: puts("Invalid menu choice. Select an option from 0 to 6.");
        }
    } while (choice != 0);

    return 0;
}
