#include "common.h"

const char *status_to_string(Status_t status)
{
    switch (status)
    {
        case STATUS_SUCCESS: return "Success";
        case STATUS_INVALID_ARGUMENT: return "Invalid argument";
        case STATUS_INVALID_INPUT: return "Invalid input";
        case STATUS_DUPLICATE: return "Duplicate record";
        case STATUS_NOT_FOUND: return "Record not found";
        case STATUS_CAPACITY_REACHED: return "Maximum capacity reached";
        case STATUS_FILE_ERROR: return "File operation failed";
        case STATUS_DATA_ERROR: return "Invalid data in file";
        default: return "Unknown status";
    }
}

const char *compliance_to_string(ComplianceStatus_t status)
{
    switch (status)
    {
        case COMPLIANCE_NORMAL: return "NORMAL";
        case COMPLIANCE_LOW: return "LOW";
        case COMPLIANCE_HIGH: return "HIGH";
        default: return "UNKNOWN";
    }
}
