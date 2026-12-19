#include <gtest/gtest.h>

#include <string>

import lab2.errors.Errors;

namespace errors = lab2::errors;

TEST(RequireTest, AcceptsTrueCondition)
{
    EXPECT_NO_THROW(errors::require(true, "не важно"));
}

TEST(RequireTest, RejectsFalseConditionWithMessage)
{
    try
    {
        errors::require(false, "причина");
        FAIL() << "ожидалось исключение";
    }
    catch(const errors::InvalidValueError& error)
    {
        EXPECT_EQ(std::string(error.what()), "причина");
    }
}

TEST(InsufficientStockErrorTest, KeepsNumbersAndMentionsThemInMessage)
{
    const errors::InsufficientStockError error("Аспирин", 10, 3);
    const std::string                    message = error.what();

    EXPECT_EQ(error.requested(), 10);
    EXPECT_EQ(error.available(), 3);
    EXPECT_NE(message.find("Аспирин"), std::string::npos);
}

//* Меню ловит всё одним catch, поэтому каждое исключение обязано наследовать PharmaError
TEST(PharmaErrorTest, CatchesDerivedError)
{
    EXPECT_THROW(throw errors::ExpiredBatchError("просрочено"), errors::PharmaError);
    EXPECT_THROW(throw errors::ContractError("нет договора"),   errors::PharmaError);
}
