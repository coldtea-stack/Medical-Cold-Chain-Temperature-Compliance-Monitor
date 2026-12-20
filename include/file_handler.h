#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "common.h"

Status_t load_storage_units(const char *filename,
                            StorageUnit_t units[],
                            size_t *unit_count);

Status_t save_storage_units(const char *filename,
                            const StorageUnit_t units[],
                            size_t unit_count);

Status_t load_temperature_records(const char *filename,
                                  TemperatureRecord_t records[],
                                  size_t *record_count);

Status_t save_temperature_records(const char *filename,
                                  const TemperatureRecord_t records[],
                                  size_t record_count);

#endif
