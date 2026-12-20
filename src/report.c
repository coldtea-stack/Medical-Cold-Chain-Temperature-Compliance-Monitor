#include "report.h"
#include "temperature.h"

#include <stdio.h>
#include <string.h>

Status_t calculate_report_stats(const TemperatureRecord_t records[],
                                size_t record_count,
                                const char *storage_id,
                                ReportStats_t *stats)
{
    double total_temperature = 0.0;

    if (records == NULL || stats == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    memset(stats, 0, sizeof(*stats));

    for (size_t i = 0; i < record_count; ++i)
    {
        if (storage_id != NULL && storage_id[0] != '\0' &&
            strcmp(records[i].storage_id, storage_id) != 0)
        {
            continue;
        }

        ComplianceStatus_t status =
            determine_compliance(records[i].temperature,
                                 records[i].min_temp_at_reading,
                                 records[i].max_temp_at_reading);

        if (!stats->has_data)
        {
            stats->minimum_temperature = records[i].temperature;
            stats->maximum_temperature = records[i].temperature;
            stats->has_data = true;
        }
        else
        {
            if (records[i].temperature < stats->minimum_temperature)
            {
                stats->minimum_temperature = records[i].temperature;
            }
            if (records[i].temperature > stats->maximum_temperature)
            {
                stats->maximum_temperature = records[i].temperature;
            }
        }

        total_temperature += records[i].temperature;
        ++stats->total_count;

        if (status == COMPLIANCE_NORMAL)
        {
            ++stats->normal_count;
        }
        else if (status == COMPLIANCE_LOW)
        {
            ++stats->low_count;
        }
        else
        {
            ++stats->high_count;
        }
    }

    if (stats->total_count > 0)
    {
        stats->average_temperature =
            total_temperature / (double)stats->total_count;
        stats->compliance_percentage =
            ((double)stats->normal_count / (double)stats->total_count) * 100.0;
    }

    return STATUS_SUCCESS;
}

Status_t write_report(const char *filename,
                      const TemperatureRecord_t records[],
                      size_t record_count,
                      const char *storage_id)
{
    FILE *file;
    ReportStats_t stats;

    if (filename == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    if (calculate_report_stats(records, record_count,
                               storage_id, &stats) != STATUS_SUCCESS)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    file = fopen(filename, "w");
    if (file == NULL)
    {
        return STATUS_FILE_ERROR;
    }

    fprintf(file, "MEDICAL COLD-CHAIN TEMPERATURE SUMMARY\n");
    fprintf(file, "=======================================\n");
    fprintf(file, "Storage unit: %s\n",
            (storage_id == NULL || storage_id[0] == '\0') ? "ALL" : storage_id);

    if (!stats.has_data)
    {
        fprintf(file, "No readings are available for this selection.\n");
    }
    else
    {
        fprintf(file, "Total readings: %zu\n", stats.total_count);
        fprintf(file, "Normal readings: %zu\n", stats.normal_count);
        fprintf(file, "Low readings: %zu\n", stats.low_count);
        fprintf(file, "High readings: %zu\n", stats.high_count);
        fprintf(file, "Average temperature: %.2f C\n", stats.average_temperature);
        fprintf(file, "Minimum temperature: %.2f C\n", stats.minimum_temperature);
        fprintf(file, "Maximum temperature: %.2f C\n", stats.maximum_temperature);
        fprintf(file, "Reading-based compliance: %.2f%%\n",
                stats.compliance_percentage);
    }

    fprintf(file, "\nNote: This report is based on entered readings only.\n");
    fprintf(file, "It is not a certified medical or regulatory compliance report.\n");

    return fclose(file) == 0 ? STATUS_SUCCESS : STATUS_FILE_ERROR;
}
