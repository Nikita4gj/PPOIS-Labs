#include <gtest/gtest.h>

import lab2.catalog.DosageForm;
import lab2.errors.Errors;
import lab2.catalog.Drug;

using lab2::catalog::DosageForm;
using lab2::catalog::FormKind;

namespace catalog = lab2::catalog;
namespace errors  = lab2::errors;

TEST(DosageFormTest, RejectsEmptyPackAndWrongTemperatures)
{
    EXPECT_THROW(DosageForm(FormKind::tablets, 0, 15, 25),  errors::InvalidValueError);
    EXPECT_THROW(DosageForm(FormKind::tablets, 20, 25, 15), errors::InvalidValueError);
}

TEST(DosageFormTest, NeedsColdWhenUpperLimitIsLow)
{
    EXPECT_TRUE(DosageForm(FormKind::vaccine, 1, 2, 8).needs_cold());
    EXPECT_FALSE(DosageForm(FormKind::tablets, 20, 15, 25).needs_cold());
}

TEST(DosageFormTest, AcceptsTemperatureIncludesLimits)
{
    const DosageForm form(FormKind::solution, 5, 2, 8);

    EXPECT_TRUE(form.accepts_temperature(2));
    EXPECT_TRUE(form.accepts_temperature(8));
    EXPECT_FALSE(form.accepts_temperature(1.9));
    EXPECT_FALSE(form.accepts_temperature(8.1));
}

TEST(DosageFormTest, PrintsKindAndPackSize)
{
    EXPECT_EQ(DosageForm(FormKind::tablets,  20, 15, 25).to_string(), "таблетки №20");
    EXPECT_EQ(DosageForm(FormKind::solution, 5,  15, 25).to_string(), "раствор №5");
    EXPECT_EQ(DosageForm(FormKind::ointment, 1,  15, 25).to_string(), "мазь №1");
    EXPECT_EQ(DosageForm(FormKind::vaccine,  1,  2,  8).to_string(),  "вакцина №1");
}

TEST(CatalogToStringTest, NamesEveryKind)
{
    EXPECT_EQ(catalog::to_string(catalog::StorageKind::room), "обычная зона");
    EXPECT_EQ(catalog::to_string(catalog::StorageKind::cold), "холодильник");
    EXPECT_EQ(catalog::to_string(catalog::StorageKind::safe), "сейф");
    EXPECT_NE(catalog::to_string(catalog::LicenseKind::pharmacy), catalog::to_string(catalog::LicenseKind::controlled));
}
