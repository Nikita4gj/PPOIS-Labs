#include <gtest/gtest.h>

import lab2.common.DatePeriod;
import lab2.errors.Errors;
import lab2.quality.Batch;
import lab2.common.Money;
import lab2.test_data;

using lab2::quality::BatchStatus;
using lab2::quality::Batch;

using lab2::common::DatePeriod;
using lab2::common::Money;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(BatchTest, NewBatchIsOnQuarantine)
{
    const auto  drug  = test::make_otc();
    const Batch batch = test::new_batch("B-1", *drug);

    EXPECT_EQ(batch.status(), BatchStatus::quarantine);
    EXPECT_FALSE(batch.is_sellable(test::today()));
    EXPECT_THROW(batch.ensure_sellable(test::today()), errors::BatchBlockedError);
}

TEST(BatchTest, CertificateReleasesBatch)
{
    const auto drug  = test::make_otc();
    Batch      batch = test::new_batch("B-1", *drug);

    batch.release(test::certificate("B-1"), test::today());

    EXPECT_TRUE(batch.is_sellable(test::today()));
    EXPECT_NO_THROW(batch.ensure_sellable(test::today()));
}

TEST(BatchTest, RejectsForeignCertificate)
{
    const auto drug  = test::make_otc();
    Batch      batch = test::new_batch("B-1", *drug);

    EXPECT_THROW(batch.release(test::certificate("B-2"), test::today()), errors::BatchBlockedError);
    EXPECT_EQ(batch.status(), BatchStatus::quarantine);
}

TEST(BatchTest, RejectsSecondRelease)
{
    const auto drug  = test::make_otc();
    Batch      batch = test::released_batch("B-1", *drug);

    EXPECT_THROW(batch.release(test::certificate("B-1"), test::today()), errors::InvalidStateError);
}

TEST(BatchTest, IsSellableThroughLastDay)
{
    const auto  drug  = test::make_otc();
    const Batch batch = test::released_batch("B-1", *drug, 10);

    EXPECT_TRUE(batch.is_sellable(test::today().plus_days(10)));
    EXPECT_FALSE(batch.is_sellable(test::today().plus_days(11)));
    EXPECT_THROW(batch.ensure_sellable(test::today().plus_days(11)), errors::ExpiredBatchError);
}

TEST(BatchTest, RecalledBatchIsBlockedForever)
{
    const auto drug  = test::make_otc();
    Batch      batch = test::released_batch("B-1", *drug);

    batch.recall();

    EXPECT_FALSE(batch.is_sellable(test::today()));
    EXPECT_THROW(batch.recall(), errors::InvalidStateError);
}

TEST(BatchTest, RejectsEmptyNumberAndZeroPrice)
{
    const auto drug = test::make_otc();

    EXPECT_THROW(Batch("", *drug, test::period_ending_in(10), Money(1)), errors::InvalidValueError);
    EXPECT_THROW(Batch("B-1", *drug, test::period_ending_in(10), Money()), errors::InvalidValueError);
}

TEST(BatchTest, RejectsProductionWithoutGmp)
{
    const auto       drug = test::make_otc();
    const DatePeriod made_after_gmp_expired(test::today().plus_days(400), test::today().plus_days(500));

    EXPECT_THROW(Batch("B-1", *drug, made_after_gmp_expired, Money(1)), errors::InvalidValueError);
}
