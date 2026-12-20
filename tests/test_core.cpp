#include <gtest/gtest.h>

extern "C" {
#include "common.h"
#include "validation.h"
#include "storage_unit.h"
#include "temperature.h"
#include "report.h"
}

TEST(ValidationTest, AcceptsValidStorageId)
{
    EXPECT_EQ(validate_storage_id("VACC-01"), STATUS_SUCCESS);
}

TEST(ValidationTest, RejectsEmptyStorageId)
{
    EXPECT_EQ(validate_storage_id(""), STATUS_INVALID_INPUT);
}

TEST(ValidationTest, RejectsInvalidStorageIdCharacter)
{
    EXPECT_EQ(validate_storage_id("VACC 01"), STATUS_INVALID_INPUT);
}

TEST(ValidationTest, AcceptsLeapDay)
{
    EXPECT_EQ(validate_date("2024-02-29"), STATUS_SUCCESS);
}

TEST(ValidationTest, RejectsImpossibleDate)
{
    EXPECT_EQ(validate_date("2026-02-30"), STATUS_INVALID_INPUT);
}

TEST(ValidationTest, RejectsInvalidTime)
{
    EXPECT_EQ(validate_time("25:70"), STATUS_INVALID_INPUT);
}

TEST(StorageUnitTest, AddsValidUnit)
{
    StorageUnit_t units[MAX_STORAGE_UNITS] = {};
    size_t count = 0;
    StorageUnit_t unit = {"VACC-01", "Vaccine Fridge", 2.0, 8.0};

    EXPECT_EQ(add_storage_unit(units, &count, &unit), STATUS_SUCCESS);
    EXPECT_EQ(count, 1U);
}

TEST(StorageUnitTest, RejectsDuplicateUnit)
{
    StorageUnit_t units[MAX_STORAGE_UNITS] = {};
    size_t count = 0;
    StorageUnit_t unit = {"VACC-01", "Vaccine Fridge", 2.0, 8.0};

    ASSERT_EQ(add_storage_unit(units, &count, &unit), STATUS_SUCCESS);
    EXPECT_EQ(add_storage_unit(units, &count, &unit), STATUS_DUPLICATE);
    EXPECT_EQ(count, 1U);
}

TEST(StorageUnitTest, RejectsEqualLimits)
{
    StorageUnit_t units[MAX_STORAGE_UNITS] = {};
    size_t count = 0;
    StorageUnit_t unit = {"VACC-01", "Vaccine Fridge", 5.0, 5.0};

    EXPECT_EQ(add_storage_unit(units, &count, &unit), STATUS_INVALID_INPUT);
    EXPECT_EQ(count, 0U);
}

TEST(ComplianceTest, MinimumBoundaryIsNormal)
{
    EXPECT_EQ(determine_compliance(2.0, 2.0, 8.0), COMPLIANCE_NORMAL);
}

TEST(ComplianceTest, MaximumBoundaryIsNormal)
{
    EXPECT_EQ(determine_compliance(8.0, 2.0, 8.0), COMPLIANCE_NORMAL);
}

TEST(ComplianceTest, ReadingBelowMinimumIsLow)
{
    EXPECT_EQ(determine_compliance(1.9, 2.0, 8.0), COMPLIANCE_LOW);
}

TEST(ComplianceTest, ReadingAboveMaximumIsHigh)
{
    EXPECT_EQ(determine_compliance(8.1, 2.0, 8.0), COMPLIANCE_HIGH);
}

TEST(TemperatureRecordTest, RejectsReadingForUnknownUnit)
{
    StorageUnit_t units[MAX_STORAGE_UNITS] = {};
    TemperatureRecord_t records[MAX_TEMPERATURE_RECORDS] = {};
    size_t record_count = 0;
    TemperatureRecord_t record = {1, "VACC-99", 4.5, "2026-12-20",
                                  "10:30", 0.0, 0.0};

    EXPECT_EQ(add_temperature_record(records, &record_count, units, 0,
                                    &record), STATUS_NOT_FOUND);
    EXPECT_EQ(record_count, 0U);
}

TEST(ReportTest, CalculatesReadingBasedCompliance)
{
    TemperatureRecord_t records[2] = {};
    ReportStats_t stats = {};

    records[0] = {1, "VACC-01", 4.0, "2026-12-20", "10:00", 2.0, 8.0};
    records[1] = {2, "VACC-01", 9.0, "2026-12-20", "11:00", 2.0, 8.0};

    ASSERT_EQ(calculate_report_stats(records, 2, nullptr, &stats),
              STATUS_SUCCESS);
    EXPECT_EQ(stats.total_count, 2U);
    EXPECT_EQ(stats.normal_count, 1U);
    EXPECT_DOUBLE_EQ(stats.compliance_percentage, 50.0);
}

TEST(ReportTest, HandlesEmptyRecordsWithoutDivisionByZero)
{
    TemperatureRecord_t records[1] = {};
    ReportStats_t stats = {};

    ASSERT_EQ(calculate_report_stats(records, 0, nullptr, &stats),
              STATUS_SUCCESS);
    EXPECT_FALSE(stats.has_data);
    EXPECT_DOUBLE_EQ(stats.compliance_percentage, 0.0);
}
