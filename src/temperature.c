#include "temperature.h"
#include "storage_unit.h"
#include "validation.h"

#include <string.h>

ComplianceStatus_t determine_compliance(double temperature,
                                        double min_temp,
                                        double max_temp)
{
    if (temperature < min_temp)
    {
        return COMPLIANCE_LOW;
    }

    if (temperature > max_temp)
    {
        return COMPLIANCE_HIGH;
    }

    return COMPLIANCE_NORMAL;
}

Status_t add_temperature_record(TemperatureRecord_t records[],
                                size_t *record_count,
                                const StorageUnit_t units[],
                                size_t unit_count,
                                const TemperatureRecord_t *new_record)
{
    int unit_index;

    if (records == NULL || record_count == NULL ||
        units == NULL || new_record == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    if (*record_count >= MAX_TEMPERATURE_RECORDS)
    {
        return STATUS_CAPACITY_REACHED;
    }

    if (new_record->record_id == 0 ||
        validate_storage_id(new_record->storage_id) != STATUS_SUCCESS ||
        validate_temperature(new_record->temperature) != STATUS_SUCCESS ||
        validate_date(new_record->date) != STATUS_SUCCESS ||
        validate_time(new_record->time) != STATUS_SUCCESS)
    {
        return STATUS_INVALID_INPUT;
    }

    unit_index = find_storage_unit_by_id(units, unit_count,
                                         new_record->storage_id);
    if (unit_index < 0)
    {
        return STATUS_NOT_FOUND;
    }

    for (size_t i = 0; i < *record_count; ++i)
    {
        if (records[i].record_id == new_record->record_id)
        {
            return STATUS_DUPLICATE;
        }
    }

    records[*record_count] = *new_record;
    records[*record_count].min_temp_at_reading = units[unit_index].min_temp;
    records[*record_count].max_temp_at_reading = units[unit_index].max_temp;
    ++(*record_count);

    return STATUS_SUCCESS;
}
