#ifndef VALIDATION_H
#define VALIDATION_H

#include "common.h"

Status_t validate_storage_id(const char *storage_id);
Status_t validate_unit_name(const char *unit_name);
Status_t validate_temperature(double temperature);
Status_t validate_temperature_limits(double min_temp, double max_temp);
Status_t validate_date(const char *date);
Status_t validate_time(const char *time);

#endif
