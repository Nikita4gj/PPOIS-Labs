#include <gtest/gtest.h>

#include <memory>
#include <string>

import lab2.catalog.ActiveSubstance;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.test_data;

using lab2::catalog::OverTheCounterDrug;
using lab2::catalog::PrescriptionDrug;
using lab2::catalog::ActiveSubstance;
using lab2::catalog::ControlledDrug;
using lab2::catalog::LicenseKind;
using lab2::catalog::StorageKind;
using lab2::catalog::Drug;

using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

namespace {
    OverTheCounterDrug otc_from_age(int min_age)
    {
        return OverTheCounterDrug("OTC", "Аспирин", ActiveSubstance("Aspirin", 100), test::tablets(), test::manufacturer(), min_age);
    }

    PrescriptionDrug prescription(int recipe_days, int packs_per_recipe)
    {
        return PrescriptionDrug("RX", "Амоксициллин", ActiveSubstance("Amoxicillin", 500), test::tablets(), test::manufacturer(),
                                recipe_days, packs_per_recipe);
    }

    ControlledDrug controlled(const std::string& control_list, Quantity limit)
    {
        return ControlledDrug("CTRL", "Трамадол", ActiveSubstance("Tramadol", 50), test::tablets(), test::manufacturer(), control_list, limit);
    }
}

TEST(DrugTest, RejectsEmptySkuOrName)
{
    EXPECT_THROW(static_cast<void>(test::make_otc("")), errors::InvalidValueError);
    EXPECT_THROW(OverTheCounterDrug("OTC", "", ActiveSubstance("Aspirin", 100), test::tablets(), test::manufacturer(), 6),
                 errors::InvalidValueError);
}

TEST(DrugTest, StorageKindFollowsDosageForm)
{
    EXPECT_EQ(test::make_otc()->storage_kind(),  StorageKind::room);
    EXPECT_EQ(test::make_cold()->storage_kind(), StorageKind::cold);
}

//* Правила вызываются через базовый класс: проверяется именно виртуальный вызов
TEST(DrugTest, RulesDependOnActualKind)
{
    const std::unique_ptr<Drug> otc        = test::make_otc();
    const std::unique_ptr<Drug> rx         = test::make_cold();
    const std::unique_ptr<Drug> controlled = test::make_controlled();

    EXPECT_FALSE(otc->required_license().has_value());
    EXPECT_EQ(rx->required_license(),         LicenseKind::pharmacy);
    EXPECT_EQ(controlled->required_license(), LicenseKind::controlled);

    EXPECT_GT(otc->max_markup_percent(), rx->max_markup_percent());
    EXPECT_GT(rx->max_markup_percent(),  controlled->max_markup_percent());
}

TEST(DrugTest, OnlyControlledHasLimitAndNoReturn)
{
    EXPECT_FALSE(test::make_otc()->order_limit().has_value());
    EXPECT_TRUE(test::make_otc()->is_returnable());

    EXPECT_EQ(test::make_controlled()->order_limit(), Quantity(50));
    EXPECT_FALSE(test::make_controlled()->is_returnable());
    EXPECT_EQ(test::make_controlled()->storage_kind(), StorageKind::safe);
}

TEST(DrugTest, AnalogHasSameSubstanceButOtherSku)
{
    const auto first  = test::make_otc("A", "Paracetamol");
    const auto second = test::make_otc("B", "Paracetamol");
    const auto other  = test::make_otc("C", "Ibuprofen");

    EXPECT_TRUE(first->is_analog_of(*second));
    EXPECT_FALSE(first->is_analog_of(*first));
    EXPECT_FALSE(first->is_analog_of(*other));
}

TEST(DrugTest, LabelCombinesNameSubstanceAndForm)
{
    EXPECT_EQ(otc_from_age(12).label(), "Аспирин (Aspirin 100 мг, таблетки №20)");
}

TEST(OverTheCounterDrugTest, ChecksAge)
{
    const OverTheCounterDrug drug = otc_from_age(12);

    EXPECT_TRUE(drug.is_allowed_for_age(12));
    EXPECT_FALSE(drug.is_allowed_for_age(11));
    EXPECT_EQ(drug.sale_note(), "без рецепта, с 12 лет");
    EXPECT_THROW(otc_from_age(-1), errors::InvalidValueError);
}

TEST(PrescriptionDrugTest, RecipeIsValidForGivenDays)
{
    const PrescriptionDrug drug = prescription(30, 2);

    EXPECT_TRUE(drug.is_recipe_valid(test::today(), test::today().plus_days(30)));
    EXPECT_FALSE(drug.is_recipe_valid(test::today(), test::today().plus_days(31)));
}

TEST(PrescriptionDrugTest, RecipesNeededRoundsUp)
{
    EXPECT_EQ(prescription(30, 2).recipes_needed(Quantity(5)), 3);
    EXPECT_EQ(prescription(30, 2).sale_note(), "по рецепту, до 2 уп., рецепт действует 30 дн.");
}

TEST(PrescriptionDrugTest, RejectsZeroLimits)
{
    EXPECT_THROW(prescription(0, 2),  errors::InvalidValueError);
    EXPECT_THROW(prescription(30, 0), errors::InvalidValueError);
}

TEST(ControlledDrugTest, RejectsMissingListZeroLimitAndColdForm)
{
    EXPECT_THROW(controlled("", Quantity(5)),       errors::InvalidValueError);
    EXPECT_THROW(controlled("список А", Quantity()), errors::InvalidValueError);
    EXPECT_THROW(ControlledDrug("CTRL", "Трамадол", ActiveSubstance("Tramadol", 50), test::cold_solution(), test::manufacturer(),
                                "список А", Quantity(5)), errors::InvalidValueError);
}

TEST(ControlledDrugTest, SaleNoteMentionsListAndLimit)
{
    EXPECT_EQ(controlled("список А", Quantity(5)).sale_note(), "строгий учёт, список А, до 5 уп. в заказе");
}
