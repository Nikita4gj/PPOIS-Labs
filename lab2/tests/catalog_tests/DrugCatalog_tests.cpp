#include <gtest/gtest.h>

#include <vector>

import lab2.catalog.DrugCatalog;
import lab2.errors.Errors;
import lab2.catalog.Drug;
import lab2.test_data;

using lab2::catalog::DrugCatalog;
using lab2::catalog::Drug;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(DrugCatalogTest, FindsAddedDrug)
{
    DrugCatalog catalog;
    catalog.add(test::make_otc("A"));

    EXPECT_TRUE(catalog.contains("A"));
    EXPECT_EQ(catalog.find("A").sku(), "A");
    EXPECT_EQ(catalog.drugs().size(), 1U);
}

TEST(DrugCatalogTest, RejectsUnknownSku)
{
    const DrugCatalog catalog;

    EXPECT_FALSE(catalog.contains("A"));
    EXPECT_THROW(static_cast<void>(catalog.find("A")), errors::NotFoundError);
}

TEST(DrugCatalogTest, RejectsDuplicateAndEmpty)
{
    DrugCatalog catalog;
    catalog.add(test::make_otc("A"));

    EXPECT_THROW(catalog.add(test::make_otc("A")), errors::DuplicateError);
    EXPECT_THROW(catalog.add(nullptr),             errors::InvalidValueError);
}

TEST(DrugCatalogTest, FindsAnalogsWithoutTheDrugItself)
{
    DrugCatalog catalog;
    catalog.add(test::make_otc("A", "Paracetamol"));
    catalog.add(test::make_otc("B", "Paracetamol"));
    catalog.add(test::make_otc("C", "Ibuprofen"));

    const std::vector<const Drug*> analogs = catalog.find_analogs(catalog.find("A"));

    ASSERT_EQ(analogs.size(), 1U);
    EXPECT_EQ(analogs.front()->sku(), "B");
}

TEST(DrugCatalogTest, SearchesByPartOfName)
{
    DrugCatalog catalog;
    catalog.add(test::make_otc("A"));
    catalog.add(test::make_cold("B"));

    EXPECT_EQ(catalog.search_by_name("нсул").size(), 1U);
    EXPECT_TRUE(catalog.search_by_name("нет такого").empty());
}
