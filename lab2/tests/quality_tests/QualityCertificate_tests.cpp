#include <gtest/gtest.h>

import lab2.quality.QualityCertificate;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::quality::QualityCertificate;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(QualityCertificateTest, ConfirmsOnlyItsBatchWhileValid)
{
    const QualityCertificate certificate("К-1", "Лаборатория", "B-1", test::today());

    EXPECT_EQ(certificate.number(),     "К-1");
    EXPECT_EQ(certificate.laboratory(), "Лаборатория");
    EXPECT_TRUE(certificate.confirms("B-1", test::today()));
    EXPECT_FALSE(certificate.confirms("B-2", test::today()));
    EXPECT_FALSE(certificate.confirms("B-1", test::today().plus_days(1)));
}

TEST(QualityCertificateTest, RejectsMissingData)
{
    EXPECT_THROW(QualityCertificate("", "Лаборатория", "B-1", test::today()),  errors::InvalidValueError);
    EXPECT_THROW(QualityCertificate("К-1", "", "B-1", test::today()),          errors::InvalidValueError);
    EXPECT_THROW(QualityCertificate("К-1", "Лаборатория", "", test::today()),  errors::InvalidValueError);
}
