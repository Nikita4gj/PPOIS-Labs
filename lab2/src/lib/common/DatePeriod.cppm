export module lab2.common.DatePeriod;

import lab2.common.Date;

export namespace lab2::common {
    //* Период дат, оба конца входят
    class DatePeriod
    {
        public:
            //* Создание и копирование

            DatePeriod(Date from, Date to);

            //* Доступ

            [[nodiscard]] Date from () const noexcept { return from_; }
            [[nodiscard]] Date to   () const noexcept { return to_; }

            //* Методы

            [[nodiscard]] bool contains  (Date date)  const noexcept;

            //* После конца периода результат отрицательный
            [[nodiscard]] int  days_left (Date today) const noexcept;

            void               prolong   (int days);

            bool operator==(const DatePeriod&) const = default;

        private:
            //* Поля

            Date from_;
            Date to_;
    };
}
