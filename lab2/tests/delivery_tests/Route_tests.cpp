#include <gtest/gtest.h>

import lab2.delivery.Route;
import lab2.errors.Errors;
import lab2.test_data;

using lab2::delivery::Route;

namespace errors = lab2::errors;
namespace test   = lab2::test;

TEST(RouteTest, TravelHoursRoundUp)
{
    EXPECT_EQ(Route(test::address(), test::address("Брест"), 60).travel_hours(), 1);
    EXPECT_EQ(Route(test::address(), test::address("Брест"), 61).travel_hours(), 2);
}

TEST(RouteTest, StopsMakeRouteLonger)
{
    Route route(test::address(), test::address("Брест"), 300);

    route.add_stop(test::address("Барановичи"), 40);

    EXPECT_EQ(route.distance_km(), 340);
    EXPECT_EQ(route.to_string(), "Минск - Брест, 340 км, остановок: 1, междугородний");
    EXPECT_THROW(route.add_stop(test::address("Кобрин"), -1), errors::InvalidValueError);
}

TEST(RouteTest, LocalWithinOneCity)
{
    const Route route(test::address(), test::address(), 10);

    EXPECT_TRUE(route.is_local());
    EXPECT_EQ(route.to_string(), "Минск - Минск, 10 км, остановок: 0, по городу");
    EXPECT_THROW(Route(test::address(), test::address(), 0), errors::InvalidValueError);
}
