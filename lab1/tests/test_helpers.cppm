module;

#include <gtest/gtest.h>

#include <ostream>
#include <string>
#include <limits>

export module test_helpers;

import lab1.vector;

export namespace lab1::vector
{
    inline void PrintTo(const Point& point, std::ostream* out)
    {
        *out << '(' << point.x << ", " << point.y << ", " << point.z << ')';
    }
}

export lab1::vector::Point free_part(const lab1::vector::Vector& vector)
{
    const lab1::vector::Point start = vector.point(lab1::vector::StartPoint{});
    const lab1::vector::Point end   = vector.point(lab1::vector::EndPoint{}  );

    return lab1::vector::Point{end.x - start.x, end.y - start.y, end.z - start.z};
}

export double dot(const lab1::vector::Point& first, const lab1::vector::Point& second)
{
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

export constexpr double infinity     = std::numeric_limits<double>::infinity();
export constexpr double not_a_number = std::numeric_limits<double>::quiet_NaN();

export template <typename Param>
std::string case_name(const ::testing::TestParamInfo<Param>& info)
{
    return std::string(info.param.test_name);
}
