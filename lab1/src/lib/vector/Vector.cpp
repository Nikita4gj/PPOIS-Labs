module;

#include <string_view>
#include <algorithm>
#include <stdexcept>
#include <istream>
#include <ostream>
#include <format>
#include <cmath>

module lab1.vector;

namespace lab1::vector {
    bool Vector::has_finite_coordinates_(double x, double y, double z) noexcept
    {
        return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
    }

    bool Vector::is_finite_scalar_(double scalar) noexcept
    {
        return std::isfinite(scalar);
    }

    bool Vector::has_same_origin_(const Vector& other) const noexcept
    {
        return
            x_beg_ == other.x_beg_ &&
            y_beg_ == other.y_beg_ &&
            z_beg_ == other.z_beg_;
    }

    bool Vector::is_zero_() const noexcept
    {
        return
            x_beg_ == x_end_ &&
            y_beg_ == y_end_ &&
            z_beg_ == z_end_;
    }

    Vector::Vector() noexcept
        : x_beg_(0.0), y_beg_(0.0), z_beg_(0.0)
        , x_end_(0.0), y_end_(0.0), z_end_(0.0)
    {}

    Vector::Vector(double x_end, double y_end, double z_end) : Vector()
    {
        if(!has_finite_coordinates_(x_end, y_end, z_end))
            throw std::invalid_argument("Vector end coordinates must be finite numbers");

        x_end_ = x_end;
        y_end_ = y_end;
        z_end_ = z_end;
    }

    Vector::Vector(double x_beg, double y_beg, double z_beg,
                    double x_end, double y_end, double z_end) : Vector(x_end, y_end, z_end)
    {
        if(!has_finite_coordinates_(x_beg, y_beg, z_beg))
            throw std::invalid_argument("Vector origin coordinates must be finite numbers");

        x_beg_ = x_beg;
        y_beg_ = y_beg;
        z_beg_ = z_beg;
    }

    Vector::Vector(const Point& end) : Vector(end.x, end.y, end.z)
    {}

    Vector::Vector(const Point& start, const Point& end)
        : Vector(start.x, start.y, start.z, end.x, end.y, end.z)
    {}

    Point Vector::point(const PointSelector& which) const noexcept
    {
        if(which.which_ == PointSelector::Which::start)
            return Point{x_beg_, y_beg_, z_beg_};

        return Point{x_end_, y_end_, z_end_};
    }

    double Vector::length() const
    {
        const double dx = dx_();
        const double dy = dy_();
        const double dz = dz_();

        if(!has_finite_coordinates_(dx, dy, dz))
            throw std::overflow_error("Vector length is not representable: coordinate difference overflowed");

        const double result = std::hypot(dx, dy, dz);

        if(!std::isfinite(result))
            throw std::overflow_error("Vector length is not representable: length overflowed");

        return result;
    }

    Vector Vector::operator-() const
    {
        return Vector(*this)*=(-1);
    }

    Vector& Vector::operator+=(const Vector& other)
    {
        if(!has_same_origin_(other))
            throw std::invalid_argument("Vectors must share the same origin");

        //* Считаем в половинах: сумма двух половин не больше максимума double,
        //* поэтому inf получится, только если не помещается сам результат
        const double new_x_end = (x_end_ / 2 + other.x_end_ / 2 - other.x_beg_ / 2) * 2;
        const double new_y_end = (y_end_ / 2 + other.y_end_ / 2 - other.y_beg_ / 2) * 2;
        const double new_z_end = (z_end_ / 2 + other.z_end_ / 2 - other.z_beg_ / 2) * 2;

        if(!has_finite_coordinates_(new_x_end, new_y_end, new_z_end))
            throw std::overflow_error("Vector coordinate is not representable: arithmetic overflowed");

        x_end_ = new_x_end;
        y_end_ = new_y_end;
        z_end_ = new_z_end;
        return *this;
    }

    Vector& Vector::operator-=(const Vector& other)
    {
        if(!has_same_origin_(other))
            throw std::invalid_argument("Vectors must share the same origin");

        //* Считаем в половинах: сумма двух половин не больше максимума double,
        //* поэтому inf получится, только если не помещается сам результат
        const double new_x_end = (x_end_ / 2 - other.x_end_ / 2 + other.x_beg_ / 2) * 2;
        const double new_y_end = (y_end_ / 2 - other.y_end_ / 2 + other.y_beg_ / 2) * 2;
        const double new_z_end = (z_end_ / 2 - other.z_end_ / 2 + other.z_beg_ / 2) * 2;

        if(!has_finite_coordinates_(new_x_end, new_y_end, new_z_end))
            throw std::overflow_error("Vector coordinate is not representable: arithmetic overflowed");

        x_end_ = new_x_end;
        y_end_ = new_y_end;
        z_end_ = new_z_end;
        return *this;
    }

    Vector& Vector::operator*=(const Vector& other)
    {
        if(!has_same_origin_(other))
            throw std::invalid_argument("Vectors must share the same origin");

        const double new_x_end = x_beg_ + (dy_() * other.dz_() - other.dy_() * dz_());
        const double new_y_end = y_beg_ - (dx_() * other.dz_() - other.dx_() * dz_());
        const double new_z_end = z_beg_ + (dx_() * other.dy_() - other.dx_() * dy_());

        if(!has_finite_coordinates_(new_x_end, new_y_end, new_z_end))
            throw std::overflow_error("Vector coordinate is not representable: arithmetic overflowed");

        x_end_ = new_x_end;
        y_end_ = new_y_end;
        z_end_ = new_z_end;
        return *this;
    }

    Vector& Vector::operator*=(double scalar)
    {
        if(!is_finite_scalar_(scalar))
            throw std::invalid_argument("Scalar must be a finite number");

        const double new_x_end = std::lerp(x_beg_, x_end_, scalar);
        const double new_y_end = std::lerp(y_beg_, y_end_, scalar);
        const double new_z_end = std::lerp(z_beg_, z_end_, scalar);

        if(!has_finite_coordinates_(new_x_end, new_y_end, new_z_end))
            throw std::overflow_error("Vector coordinate is not representable: arithmetic overflowed");

        x_end_ = new_x_end;
        y_end_ = new_y_end;
        z_end_ = new_z_end;
        return *this;
    }

    Vector& Vector::operator/=(double scalar)
    {
        if(!is_finite_scalar_(scalar))
            throw std::invalid_argument("Scalar must be a finite number");

        if(scalar == 0.0)
            throw std::invalid_argument("Divisor must not be zero");

        const double new_x_end = x_beg_ + dx_() / scalar;
        const double new_y_end = y_beg_ + dy_() / scalar;
        const double new_z_end = z_beg_ + dz_() / scalar;

        if(!has_finite_coordinates_(new_x_end, new_y_end, new_z_end))
            throw std::overflow_error("Vector coordinate is not representable: arithmetic overflowed");

        x_end_ = new_x_end;
        y_end_ = new_y_end;
        z_end_ = new_z_end;
        return *this;
    }

    double Vector::cos(const Vector& other) const
    {
        if(is_zero_() || other.is_zero_())
            throw std::invalid_argument("Cosine is undefined for a zero vector");

        const double length_a = length();
        const double length_b = other.length();

        const double ax = dx_() / length_a;
        const double ay = dy_() / length_a;
        const double az = dz_() / length_a;

        const double bx = other.dx_() / length_b;
        const double by = other.dy_() / length_b;
        const double bz = other.dz_() / length_b;

        const double dot = ax * bx + ay * by + az * bz;

        return std::clamp(dot, -1.0, 1.0);
    }

    bool Vector::operator<(const Vector& other) const
    {
        return length() < other.length();
    }

    bool Vector::operator<=(const Vector& other) const
    {
        return length() <= other.length();
    }

    bool Vector::operator>(const Vector& other) const
    {
        return length() > other.length();
    }

    bool Vector::operator>=(const Vector& other) const
    {
        return length() >= other.length();
    }

    namespace {
        void expect_char(std::istream& in, char expected)
        {
            if(in.fail())
                return;

            char actual{};

            if(in >> actual && actual != expected)
                in.setstate(std::ios::failbit);
        }

        std::istream& read_point(std::istream& in, Point& point)
        {
            expect_char(in, '(');
            in >> point.x;
            expect_char(in, ',');
            in >> point.y;
            expect_char(in, ',');
            in >> point.z;
            expect_char(in, ')');
            return in;
        }

        constexpr std::string_view delimiters = " \t\r\f\v";
    }

    Vector operator+(const Vector& first, const Vector& second)
    {
        return Vector(first) += second;
    }

    Vector operator-(const Vector& first, const Vector& second)
    {
        return Vector(first) -= second;
    }

    Vector operator*(const Vector& first, const Vector& second)
    {
        return Vector(first) *= second;
    }

    Vector operator*(const Vector& vector, double scalar)
    {
        return Vector(vector) *= scalar;
    }

    Vector operator*(double scalar, const Vector& vector)
    {
        return Vector(vector) *= scalar;
    }

    Vector operator/(const Vector& vector, double scalar)
    {
        return Vector(vector) /= scalar;
    }

    std::ostream& operator<<(std::ostream& out, const Vector& vector)
    {
        const Point start = vector.point(StartPoint{});
        const Point end   = vector.point(EndPoint{});

        return out << std::format("({}, {}, {}) ({}, {}, {})",
                                start.x, start.y, start.z,
                                end.x,   end.y,   end.z);
    }

    std::istream& operator>>(std::istream& in, Vector& vector)
    {
        Point start{};
        Point end  {};

        if(!read_point(in, start))
            return in;

        while(delimiters.find(static_cast<char>(in.peek())) != std::string_view::npos)
            in.get();

        if(in.peek() == '(' && read_point(in, end))
            vector = Vector(start, end);
        else
        {
            vector = Vector(start);
            in.clear(in.rdstate() & ~std::ios::failbit);
        }

        return in;
    }
}
