#include <gtest/gtest.h>

import lab2.warehouse.StorageZone;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.common.Money;
import lab2.test_data;

using lab2::warehouse::RoomZone;
using lab2::warehouse::ColdZone;
using lab2::warehouse::SafeZone;

using lab2::common::Quantity;
using lab2::common::Money;

using lab2::catalog::StorageKind;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(StorageZoneTest, RejectsEmptyCodeAndZeroCapacity)
{
    EXPECT_THROW(SafeZone("", Quantity(10)), errors::InvalidValueError);
    EXPECT_THROW(SafeZone("SAFE", Quantity()), errors::InvalidValueError);
}

TEST(StorageZoneTest, NewZoneIsNotReadyUntilMeasured)
{
    const auto drug = test::make_otc();
    RoomZone   zone("ROOM", Quantity(10), 60);

    EXPECT_THROW(zone.put(test::released_batch("B-1", *drug), Quantity(1)), errors::StorageConditionError);

    zone.record_temperature(20);
    zone.put(test::released_batch("B-1", *drug), Quantity(1));

    EXPECT_EQ(zone.used(), Quantity(1));
}

TEST(StorageZoneTest, RejectsDrugOfOtherKind)
{
    const auto cold_drug = test::make_cold();
    RoomZone   zone("ROOM", Quantity(10), 60);
    zone.record_temperature(20);

    EXPECT_THROW(zone.put(test::released_batch("B-1", *cold_drug), Quantity(1)), errors::StorageConditionError);
}

TEST(StorageZoneTest, RejectsCargoAboveCapacity)
{
    const auto drug = test::make_otc();
    RoomZone   zone("ROOM", Quantity(10), 60);
    zone.record_temperature(20);
    zone.put(test::released_batch("B-1", *drug), Quantity(7));

    EXPECT_TRUE(zone.can_fit(Quantity(3)));
    EXPECT_FALSE(zone.can_fit(Quantity(4)));
    EXPECT_THROW(zone.put(test::released_batch("B-2", *drug), Quantity(4)), errors::CapacityError);
}

TEST(StorageZoneTest, FindsItemByBatchNumber)
{
    const auto drug = test::make_otc();
    RoomZone   zone("ROOM", Quantity(10), 60);
    zone.record_temperature(20);
    zone.put(test::released_batch("B-1", *drug), Quantity(7));

    ASSERT_NE(zone.find_item("B-1"), nullptr);
    EXPECT_EQ(zone.find_item("B-1")->on_hand(), Quantity(7));
    EXPECT_EQ(zone.find_item("B-2"), nullptr);
}

TEST(StorageZoneTest, WritesOffOnlyUnsellable)
{
    const auto drug = test::make_otc();
    RoomZone   zone("ROOM", Quantity(10), 60);
    zone.record_temperature(20);
    zone.put(test::released_batch("FRESH", *drug), Quantity(3));
    zone.put(test::released_batch("EXPIRED", *drug, -1), Quantity(2));

    EXPECT_EQ(zone.write_off_unsellable(test::today()), Money::from_rubles(20));
    EXPECT_EQ(zone.used(), Quantity(3));
}

TEST(RoomZoneTest, HighHumidityMakesZoneUnfit)
{
    RoomZone zone("ROOM", Quantity(10), 60);
    zone.record_temperature(20);

    zone.record_humidity(60);
    EXPECT_TRUE(zone.is_ready());

    zone.record_humidity(61);
    EXPECT_FALSE(zone.is_ready());
    EXPECT_THROW(zone.ensure_ready(), errors::StorageConditionError);
    EXPECT_THROW(zone.record_humidity(101), errors::InvalidValueError);
    EXPECT_EQ(zone.kind(), StorageKind::room);
}

TEST(RoomZoneTest, RejectsWrongHumidityLimit)
{
    EXPECT_THROW(RoomZone("ROOM", Quantity(10), 101), errors::InvalidValueError);
}

TEST(ColdZoneTest, TooManyViolationsNeedService)
{
    ColdZone zone("COLD", Quantity(10), 1);

    zone.record_temperature(12);
    zone.record_temperature(5);
    EXPECT_TRUE(zone.is_ready());

    zone.record_temperature(12);
    zone.record_temperature(5);
    EXPECT_FALSE(zone.is_ready());

    zone.complete_service(4);
    EXPECT_TRUE(zone.is_ready());
    EXPECT_EQ(zone.kind(), StorageKind::cold);
    EXPECT_THROW(ColdZone("COLD", Quantity(10), -1), errors::InvalidValueError);
}

TEST(SafeZoneTest, OpensOnlyWithAccessAndKeepsJournal)
{
    SafeZone   zone("SAFE", Quantity(10));
    const auto storekeeper = test::make_storekeeper("K-1");

    EXPECT_THROW(zone.open_for(*storekeeper), errors::AccessDeniedError);
    EXPECT_TRUE(zone.access_journal().empty());

    storekeeper->grant_safe_access();
    zone.open_for(*storekeeper);

    ASSERT_EQ(zone.access_journal().size(), 1U);
    EXPECT_EQ(zone.access_journal().front(), "K-1");
    EXPECT_EQ(zone.kind(), StorageKind::safe);
}

TEST(StorageZoneTest, SummaryShowsLoadAndCondition)
{
    RoomZone zone("ROOM", Quantity(10), 60);
    EXPECT_EQ(zone.summary(), "ROOM (обычная зона): занято 0 из 10 уп., средняя температура: замеров нет, не пригодна");

    zone.record_temperature(20);
    EXPECT_EQ(zone.summary(), "ROOM (обычная зона): занято 0 из 10 уп., средняя температура: 20.0 °C, пригодна");
}
