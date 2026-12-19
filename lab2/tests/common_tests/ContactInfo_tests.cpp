#include <gtest/gtest.h>

import lab2.common.ContactInfo;
import lab2.errors.Errors;

using lab2::common::ContactInfo;

namespace errors = lab2::errors;

TEST(ContactInfoTest, KeepsValidData)
{
    const ContactInfo contacts("Анна", "+375291112233", "anna@mail.by");

    EXPECT_EQ(contacts.person(), "Анна");
    EXPECT_EQ(contacts.phone(),  "+375291112233");
    EXPECT_EQ(contacts.email(),  "anna@mail.by");
}

TEST(ContactInfoTest, RejectsWrongPhone)
{
    EXPECT_THROW(ContactInfo("Анна", "375291112233",      "a@b.by"), errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+123",              "a@b.by"), errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+1234567890123456", "a@b.by"), errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+37529abc2233",     "a@b.by"), errors::InvalidValueError);
}

TEST(ContactInfoTest, RejectsWrongEmail)
{
    EXPECT_THROW(ContactInfo("Анна", "+375291112233", "mail.by"),  errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+375291112233", "@mail.by"), errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+375291112233", "a@mail"),   errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+375291112233", "a@.by"),    errors::InvalidValueError);
    EXPECT_THROW(ContactInfo("Анна", "+375291112233", "a@mail."),  errors::InvalidValueError);
}

TEST(ContactInfoTest, RejectsEmptyPerson)
{
    EXPECT_THROW(ContactInfo("", "+375291112233", "a@b.by"), errors::InvalidValueError);
}

TEST(ContactInfoTest, ChangePhoneKeepsOldOnError)
{
    ContactInfo contacts("Анна", "+375291112233", "a@b.by");

    EXPECT_THROW(contacts.change_phone("123"), errors::InvalidValueError);
    EXPECT_EQ(contacts.phone(), "+375291112233");

    contacts.change_phone("+375447778899");
    EXPECT_EQ(contacts.phone(), "+375447778899");
}

TEST(ContactInfoTest, MaskedPhoneShowsLastFourDigits)
{
    EXPECT_EQ(ContactInfo("Анна", "+375291112233", "a@b.by").masked_phone(), "*********2233");
}
