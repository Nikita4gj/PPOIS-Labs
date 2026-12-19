#include <gtest/gtest.h>

import lab2.common.DocumentNumerator;
import lab2.errors.Errors;

using lab2::common::DocumentNumerator;

TEST(DocumentNumeratorTest, NumbersGoInOrder)
{
    DocumentNumerator numerator("ЗК");

    EXPECT_EQ(numerator.next(), "ЗК-1");
    EXPECT_EQ(numerator.next(), "ЗК-2");
}

TEST(DocumentNumeratorTest, RejectsEmptyPrefix)
{
    EXPECT_THROW(DocumentNumerator(""), lab2::errors::InvalidValueError);
}
