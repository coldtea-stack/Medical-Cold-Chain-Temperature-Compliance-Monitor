#include "storage_unit.h"
#include "validation.h"

#include <string.h>

int find_storage_unit_by_id(const StorageUnit_t units[],
                            size_t unit_count,
                            const char *storage_id)
{
    if (units == NULL || storage_id == NULL)
    {
        return -1;
    }

    for (size_t i = 0; i < unit_count; ++i)
    {
        if (strcmp(units[i].storage_id, storage_id) == 0)
        {
            return (int)i;
        }
    }

    return -1;
}

Status_t add_storage_unit(StorageUnit_t units[],
                          size_t *unit_count,
                          const StorageUnit_t *new_unit)
{
    if (units == NULL || unit_count == NULL || new_unit == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    if (*unit_count >= MAX_STORAGE_UNITS)
    {
        return STATUS_CAPACITY_REACHED;
    }

    if (validate_storage_id(new_unit->storage_id) != STATUS_SUCCESS ||
        validate_unit_name(new_unit->unit_name) != STATUS_SUCCESS ||
        validate_temperature_limits(new_unit->min_temp,
                                    new_unit->max_temp) != STATUS_SUCCESS)
    {
        return STATUS_INVALID_INPUT;
    }

    if (find_storage_unit_by_id(units, *unit_count,
                                new_unit->storage_id) >= 0)
    {
        return STATUS_DUPLICATE;
    }

    units[*unit_count] = *new_unit;
    ++(*unit_count);

    return STATUS_SUCCESS;
}
