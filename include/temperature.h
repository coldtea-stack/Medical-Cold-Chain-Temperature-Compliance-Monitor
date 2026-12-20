#ifndef TEMPERATURE_H
#define TEMPERATURE_H

#include "common.h"

ComplianceStatus_t determine_compliance(double temperature,
                                        double min_temp,
                                        double max_temp);

Status_t add_temperature_record(TemperatureRecord_t records[],
                                size_t *record_count,
                                const StorageUnit_t units[],
                                size_t unit_count,
                                const TemperatureRecord_t *new_record);

#endif
