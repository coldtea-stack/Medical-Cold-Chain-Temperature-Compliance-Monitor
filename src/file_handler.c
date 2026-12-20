#include "file_handler.h"
#include "storage_unit.h"
#include "temperature.h"
#include "validation.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool file_is_missing(const char *filename)
{
    FILE *file;

    errno = 0;
    file = fopen(filename, "r");
    if (file == NULL)
    {
        return errno == ENOENT;
    }

    fclose(file);
    return false;
}

Status_t load_storage_units(const char *filename,
                            StorageUnit_t units[],
                            size_t *unit_count)
{
    FILE *file;
    char line[256];

    if (filename == NULL || units == NULL || unit_count == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    *unit_count = 0;
    file = fopen(filename, "r");
    if (file == NULL)
    {
        return file_is_missing(filename) ? STATUS_SUCCESS : STATUS_FILE_ERROR;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        StorageUnit_t unit = {0};
        int consumed = 0;
        int fields = sscanf(line, "%15[^|]|%39[^|]|%lf|%lf%n",
                            unit.storage_id, unit.unit_name,
                            &unit.min_temp, &unit.max_temp, &consumed);

        if (fields != 4 || (line[consumed] != '\n' && line[consumed] != '\0'))
        {
            fclose(file);
            return STATUS_DATA_ERROR;
        }

        Status_t result = add_storage_unit(units, unit_count, &unit);
        if (result != STATUS_SUCCESS)
        {
            fclose(file);
            return STATUS_DATA_ERROR;
        }
    }

    if (ferror(file) != 0)
    {
        fclose(file);
        return STATUS_FILE_ERROR;
    }

    if (fclose(file) != 0)
    {
        return STATUS_FILE_ERROR;
    }

    return STATUS_SUCCESS;
}

Status_t save_storage_units(const char *filename,
                            const StorageUnit_t units[],
                            size_t unit_count)
{
    FILE *file;

    if (filename == NULL || units == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    file = fopen(filename, "w");
    if (file == NULL)
    {
        return STATUS_FILE_ERROR;
    }

    for (size_t i = 0; i < unit_count; ++i)
    {
        if (fprintf(file, "%s|%s|%.6f|%.6f\n",
                    units[i].storage_id, units[i].unit_name,
                    units[i].min_temp, units[i].max_temp) < 0)
        {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

Status_t load_temperature_records(const char *filename,
                                  TemperatureRecord_t records[],
                                  size_t *record_count)
{
    FILE *file;
    char line[256];

    if (filename == NULL || records == NULL || record_count == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    *record_count = 0;
    file = fopen(filename, "r");
    if (file == NULL)
    {
        return file_is_missing(filename) ? STATUS_SUCCESS : STATUS_FILE_ERROR;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        TemperatureRecord_t record = {0};
        int consumed = 0;
        int fields = sscanf(line, "%u|%15[^|]|%lf|%10[^|]|%5[^|]|%lf|%lf%n",
                            &record.record_id, record.storage_id,
                            &record.temperature, record.date, record.time,
                            &record.min_temp_at_reading,
                            &record.max_temp_at_reading, &consumed);

        if (fields != 7 || (line[consumed] != '\n' && line[consumed] != '\0') ||
            record.record_id == 0 ||
            validate_storage_id(record.storage_id) != STATUS_SUCCESS ||
            validate_temperature(record.temperature) != STATUS_SUCCESS ||
            validate_date(record.date) != STATUS_SUCCESS ||
            validate_time(record.time) != STATUS_SUCCESS ||
            validate_temperature_limits(record.min_temp_at_reading,
                                        record.max_temp_at_reading) != STATUS_SUCCESS ||
            *record_count >= MAX_TEMPERATURE_RECORDS)
        {
            fclose(file);
            return STATUS_DATA_ERROR;
        }

        for (size_t i = 0; i < *record_count; ++i)
        {
            if (records[i].record_id == record.record_id)
            {
                fclose(file);
                return STATUS_DATA_ERROR;
            }
        }

        records[*record_count] = record;
        ++(*record_count);
    }

    if (ferror(file) != 0)
    {
        fclose(file);
        return STATUS_FILE_ERROR;
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}

Status_t save_temperature_records(const char *filename,
                                  const TemperatureRecord_t records[],
                                  size_t record_count)
{
    FILE *file;

    if (filename == NULL || records == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    file = fopen(filename, "w");
    if (file == NULL)
    {
        return STATUS_FILE_ERROR;
    }

    for (size_t i = 0; i < record_count; ++i)
    {
        if (fprintf(file, "%u|%s|%.6f|%s|%s|%.6f|%.6f\n",
                    records[i].record_id, records[i].storage_id,
                    records[i].temperature, records[i].date,
                    records[i].time, records[i].min_temp_at_reading,
                    records[i].max_temp_at_reading) < 0)
        {
            fclose(file);
            return STATUS_FILE_ERROR;
        }
    }

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}
