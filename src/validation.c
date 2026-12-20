#include "validation.h"

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static bool is_leap_year(int year)
{
    return ((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0);
}

Status_t validate_storage_id(const char *storage_id)
{
    size_t length;

    if (storage_id == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    length = strlen(storage_id);
    if (length == 0 || length >= STORAGE_ID_SIZE)
    {
        return STATUS_INVALID_INPUT;
    }

    for (size_t i = 0; i < length; ++i)
    {
        unsigned char character = (unsigned char)storage_id[i];
        if (!isalnum(character) && character != '-' && character != '_')
        {
            return STATUS_INVALID_INPUT;
        }
    }

    return STATUS_SUCCESS;
}

Status_t validate_unit_name(const char *unit_name)
{
    size_t length;

    if (unit_name == NULL)
    {
        return STATUS_INVALID_ARGUMENT;
    }

    length = strlen(unit_name);
    if (length == 0 || length >= UNIT_NAME_SIZE)
    {
        return STATUS_INVALID_INPUT;
    }

    if (strchr(unit_name, '|') != NULL)
    {
        return STATUS_INVALID_INPUT;
    }

    return STATUS_SUCCESS;
}

Status_t validate_temperature(double temperature)
{
    return isfinite(temperature) ? STATUS_SUCCESS : STATUS_INVALID_INPUT;
}

Status_t validate_temperature_limits(double min_temp, double max_temp)
{
    if (!isfinite(min_temp) || !isfinite(max_temp) || min_temp >= max_temp)
    {
        return STATUS_INVALID_INPUT;
    }

    return STATUS_SUCCESS;
}

Status_t validate_date(const char *date)
{
    int year;
    int month;
    int day;
    int days_in_month[] = {0, 31, 28, 31, 30, 31, 30,
                           31, 31, 30, 31, 30, 31};

    if (date == NULL || strlen(date) != 10)
    {
        return STATUS_INVALID_INPUT;
    }

    if (sscanf(date, "%4d-%2d-%2d", &year, &month, &day) != 3 ||
        date[4] != '-' || date[7] != '-')
    {
        return STATUS_INVALID_INPUT;
    }

    if (year < 2000 || year > 2100 || month < 1 || month > 12)
    {
        return STATUS_INVALID_INPUT;
    }

    if (is_leap_year(year))
    {
        days_in_month[2] = 29;
    }

    if (day < 1 || day > days_in_month[month])
    {
        return STATUS_INVALID_INPUT;
    }

    return STATUS_SUCCESS;
}

Status_t validate_time(const char *time)
{
    int hour;
    int minute;

    if (time == NULL || strlen(time) != 5 ||
        time[2] != ':' ||
        sscanf(time, "%2d:%2d", &hour, &minute) != 2)
    {
        return STATUS_INVALID_INPUT;
    }

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59)
    {
        return STATUS_INVALID_INPUT;
    }

    return STATUS_SUCCESS;
}
