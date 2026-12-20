#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_STORAGE_UNITS 50
#define MAX_TEMPERATURE_RECORDS 1000
#define STORAGE_ID_SIZE 16
#define UNIT_NAME_SIZE 40
#define DATE_SIZE 11
#define TIME_SIZE 6

#define STORAGE_FILE "data/storage_units.csv"
#define RECORD_FILE "data/temperature_records.csv"
#define REPORT_FILE "reports/summary_report.txt"

typedef enum
{
    STATUS_SUCCESS = 0,
    STATUS_INVALID_ARGUMENT,
    STATUS_INVALID_INPUT,
    STATUS_DUPLICATE,
    STATUS_NOT_FOUND,
    STATUS_CAPACITY_REACHED,
    STATUS_FILE_ERROR,
    STATUS_DATA_ERROR
} Status_t;

typedef enum
{
    COMPLIANCE_NORMAL = 0,
    COMPLIANCE_LOW,
    COMPLIANCE_HIGH
} ComplianceStatus_t;

typedef struct
{
    char storage_id[STORAGE_ID_SIZE];
    char unit_name[UNIT_NAME_SIZE];
    double min_temp;
    double max_temp;
} StorageUnit_t;

typedef struct
{
    unsigned int record_id;
    char storage_id[STORAGE_ID_SIZE];
    double temperature;
    char date[DATE_SIZE];
    char time[TIME_SIZE];

    /* Snapshot of the limits that applied when this reading was entered. */
    double min_temp_at_reading;
    double max_temp_at_reading;
} TemperatureRecord_t;

typedef struct
{
    size_t total_count;
    size_t normal_count;
    size_t low_count;
    size_t high_count;
    double average_temperature;
    double minimum_temperature;
    double maximum_temperature;
    double compliance_percentage;
    bool has_data;
} ReportStats_t;

const char *status_to_string(Status_t status);
const char *compliance_to_string(ComplianceStatus_t status);

#endif
