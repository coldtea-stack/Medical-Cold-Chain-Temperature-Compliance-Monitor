#ifndef REPORT_H
#define REPORT_H

#include "common.h"

Status_t calculate_report_stats(const TemperatureRecord_t records[],
                                size_t record_count,
                                const char *storage_id,
                                ReportStats_t *stats);

Status_t write_report(const char *filename,
                      const TemperatureRecord_t records[],
                      size_t record_count,
                      const char *storage_id);

#endif
