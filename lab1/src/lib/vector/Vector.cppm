module;

#include <cstdint>
#include <iosfwd>

export module lab1.vector;

export namespace lab1::vector {
    //* Точка в трёхмерном пространстве
    struct Point
    {
        double x;
        double y;
        double z;

        bool operator==(const Point&) const = default;
    };

    //* Какую из двух точек вектора вернуть. Сам не создаётся: передают StartPoint или EndPoint
    class PointSelector
    {
        protected:
            enum class Which : std::uint8_t
            { start, end };

            explicit constexpr PointSelector(Which which) noexcept : which_(which) {}

        private:
            Which which_;

            friend class Vector;
    };

    //* Выбирает начало вектора
    class StartPoint final : public PointSelector
    {
        public:
            constexpr StartPoint() noexcept : PointSelector(Which::start) {}
    };

    //* Выбирает конец вектора
    class EndPoint final : public PointSelector
    {
        public:
            constexpr EndPoint() noexcept : PointSelector(Which::end) {}
    };

    //* Связанный вектор: направленный отрезок с началом и концом, заданными координатами.
    //* Все координаты конечны, арифметика не меняет начало. Операции над двумя векторами
    //* требуют общего начала, иначе std::invalid_argument. Если результат не помещается
    //* в double, бросается std::overflow_error, а операнды остаются прежними
    class Vector
    {
        private:
            //* Методы

            static bool has_finite_coordinates_   (double x, double y, double z) noexcept;
            static bool is_finite_scalar_         (double scalar) noexcept;

            bool        has_same_origin_          (const Vector& other) const noexcept;
            bool        is_zero_                  () const noexcept;

            double      dx_() const noexcept { return x_end_ - x_beg_; }
            double      dy_() const noexcept { return y_end_ - y_beg_; }
            double      dz_() const noexcept { return z_end_ - z_beg_; }

        public:
            //* Создание и копирование

            //* Нулевой вектор в начале координат
            Vector            () noexcept;

            //* Вектор из начала координат. Неконечная координата: std::invalid_argument
            explicit Vector   (double x_end, double y_end, double z_end);

            //* Вектор с заданными началом и концом. Неконечная координата: std::invalid_argument
            explicit Vector   (double x_beg, double y_beg, double z_beg,
                                double x_end, double y_end, double z_end);

            //* То же от точки конца
            explicit Vector   (const Point& end);

            //* То же от точек начала и конца
            explicit Vector   (const Point& start, const Point& end);

            Vector            (const Vector&) = default;
            Vector& operator= (const Vector&) = default;
            Vector            (Vector&&)      = default;
            Vector& operator= (Vector&&)      = default;

            ~Vector()                         = default;

            //* Доступ

            //* Координаты начала или конца: point(StartPoint()), point(EndPoint())
            Point   point     (const PointSelector& which) const noexcept;

            //* Методы

            //* Евклидова длина
            double  length    () const;

            //* Противоположный вектор с тем же началом
            Vector  operator- () const;

            //* Сумма векторов с общим началом
            Vector& operator+=(const Vector& other);

            //* Разность векторов с общим началом
            Vector& operator-=(const Vector& other);

            //* Векторное произведение векторов с общим началом
            Vector& operator*=(const Vector& other);

            //* Произведение на число. Неконечное число: std::invalid_argument
            Vector& operator*=(double scalar);

            //* Деление на число. Ноль или неконечное число: std::invalid_argument
            Vector& operator/=(double scalar);

            //* Косинус угла между векторами, от -1 до 1. Нулевой вектор: std::invalid_argument
            double  cos       (const Vector& other) const;

            //* Равны, когда точно совпадают все шесть координат
            bool    operator==(const Vector& other) const noexcept = default;

            //* Порядок по длине. Равная длина не означает равенства векторов

            bool    operator< (const Vector& other) const;
            bool    operator> (const Vector& other) const;
            bool    operator<=(const Vector& other) const;
            bool    operator>=(const Vector& other) const;

        private:
            //* Поля

            double x_beg_, y_beg_, z_beg_;
            double x_end_, y_end_, z_end_;
    };

    Vector operator+(const Vector& first, const Vector& second);
    Vector operator-(const Vector& first, const Vector& second);
    Vector operator*(const Vector& first, const Vector& second);

    Vector operator*(const Vector& vector, double scalar);
    Vector operator*(double scalar, const Vector& vector);
    Vector operator/(const Vector& vector, double scalar);

    //* Читает одну точку (x, y, z) как конец или две как начало и конец. При ошибке failbit, вектор прежний
    std::istream& operator>>(std::istream& in,        Vector& vector);
    //* Пишет обе точки: (x1, y1, z1) (x2, y2, z2)
    std::ostream& operator<<(std::ostream& out, const Vector& vector);
}
