#include <gtest/gtest.h>

import lab2.quality.License;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.test_data;

using lab2::catalog::LicenseKind;
using lab2::quality::License;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(LicenseTest, CoversOnlyItsKindAndPeriod)
{
    const License license("Л-1", LicenseKind::pharmacy, test::period_ending_in(10));

    EXPECT_EQ(license.number(), "Л-1");
    EXPECT_EQ(license.kind(), LicenseKind::pharmacy);
    EXPECT_TRUE(license.covers(LicenseKind::pharmacy, test::today()));
    EXPECT_FALSE(license.covers(LicenseKind::controlled, test::today()));
    EXPECT_FALSE(license.covers(LicenseKind::pharmacy, test::today().plus_days(11)));
}

TEST(LicenseTest, SuspendedLicenseCoversNothingUntilRestored)
{
    License license("Л-1", LicenseKind::pharmacy, test::period_ending_in(10));

    license.suspend();
    EXPECT_FALSE(license.covers(LicenseKind::pharmacy, test::today()));
    EXPECT_THROW(license.suspend(), errors::InvalidStateError);

    license.restore();
    EXPECT_TRUE(license.covers(LicenseKind::pharmacy, test::today()));
    EXPECT_THROW(license.restore(), errors::InvalidStateError);
}

TEST(LicenseTest, ProlongExtendsPeriod)
{
    License license("Л-1", LicenseKind::pharmacy, test::period_ending_in(10));

    license.prolong(5);

    EXPECT_TRUE(license.covers(LicenseKind::pharmacy, test::today().plus_days(15)));
}

TEST(LicenseTest, RejectsEmptyNumber)
{
    EXPECT_THROW(License("", LicenseKind::pharmacy, test::period_ending_in(10)), errors::InvalidValueError);
}
