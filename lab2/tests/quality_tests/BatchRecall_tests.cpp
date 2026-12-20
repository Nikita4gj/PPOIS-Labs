#include <gtest/gtest.h>

import lab2.quality.BatchRecall;
import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::quality::RecallSeverity;
using lab2::quality::BatchRecall;

using lab2::common::Quantity;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(BatchRecallTest, DeadlineDependsOnSeverity)
{
    const BatchRecall critical("B-1", "брак", RecallSeverity::critical, test::today(), Quantity(5));
    const BatchRecall serious ("B-1", "брак", RecallSeverity::serious,  test::today(), Quantity(5));
    const BatchRecall minor   ("B-1", "брак", RecallSeverity::minor,    test::today(), Quantity(5));

    EXPECT_EQ(critical.deadline(), test::today().plus_days(1));
    EXPECT_EQ(serious.deadline(),  test::today().plus_days(3));
    EXPECT_EQ(minor.deadline(),    test::today().plus_days(10));

    EXPECT_TRUE(critical.requires_public_warning());
    EXPECT_FALSE(serious.requires_public_warning());
}

TEST(BatchRecallTest, CompletesWhenEverythingIsRecovered)
{
    BatchRecall recall("B-1", "брак", RecallSeverity::minor, test::today(), Quantity(5));

    recall.register_recovered(Quantity(3));
    EXPECT_EQ(recall.remaining(), Quantity(2));
    EXPECT_FALSE(recall.is_completed());

    recall.register_recovered(Quantity(2));
    EXPECT_TRUE(recall.is_completed());
}

TEST(BatchRecallTest, RejectsMoreThanSold)
{
    BatchRecall recall("B-1", "брак", RecallSeverity::minor, test::today(), Quantity(5));

    EXPECT_THROW(recall.register_recovered(Quantity(6)), errors::InvalidValueError);
}

TEST(BatchRecallTest, OverdueOnlyWhileNotCompleted)
{
    BatchRecall recall("B-1", "брак", RecallSeverity::critical, test::today(), Quantity(5));

    EXPECT_FALSE(recall.is_overdue(test::today().plus_days(1)));
    EXPECT_TRUE(recall.is_overdue(test::today().plus_days(2)));

    recall.register_recovered(Quantity(5));
    EXPECT_FALSE(recall.is_overdue(test::today().plus_days(2)));
}

TEST(BatchRecallTest, ReasonIsRequired)
{
    EXPECT_EQ(BatchRecall("B-1", "брак", RecallSeverity::minor, test::today(), Quantity(5)).reason(), "брак");
    EXPECT_THROW(BatchRecall("B-1", "", RecallSeverity::minor, test::today(), Quantity(5)), errors::InvalidValueError);
}
