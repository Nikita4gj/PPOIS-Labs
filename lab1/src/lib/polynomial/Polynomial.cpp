module;

#include <initializer_list>
#include <functional>
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <utility>
#include <limits>
#include <ranges>
#include <vector>

module lab1.polynomial;

namespace lab1::polynomial {
    void Polynomial::normalize_() noexcept
    {
        auto first_non_zero = std::ranges::find_if(coefficients_ | std::views::reverse,
            [](coeff_t coeff){ return coeff != coeff_t{0}; });

        //* base() обратного итератора указывает на элемент сразу за найденным, то есть на первый лишний ноль.
        //* Если ненулевых нет, это begin(), и удаляется всё
        coefficients_.erase(first_non_zero.base(), coefficients_.end());
    }

    template <CoeffBinaryOp<Polynomial::coeff_t> Op>
    Polynomial& Polynomial::combine_with_(const Polynomial& other, Op&& operation)
    {
        //* Считаем в копии: если коэффициент не поместится в double, *this останется прежним
        std::vector<coeff_t> result = coefficients_;
        result.resize(std::max(result.size(), other.coefficients_.size()));

        std::ranges::transform(result, other.coefficients_, result.begin(), std::forward<Op>(operation));

        if(!std::ranges::all_of(result, is_finite_))
            throw std::overflow_error("Polynomial coefficient is not representable: arithmetic overflowed");

        coefficients_ = std::move(result);
        normalize_();

        return *this;
    }

    std::pair<Polynomial, Polynomial> Polynomial::divide_(const Polynomial& divider) const
    {
        if(divider.coefficients_.empty())
            throw std::invalid_argument("Polynomial divisor must not be zero");

        Polynomial quotient, remainder = *this;

        while(remainder.degree() >= divider.degree())
        {
            const auto shift = remainder.coefficients_.size() - divider.coefficients_.size();

            const auto ratio = remainder.coefficients_.back() / divider.coefficients_.back();

            if(!is_finite_(ratio))
                throw std::overflow_error("Polynomial coefficient is not representable: arithmetic overflowed");

            quotient[shift] = ratio;

            for(std::size_t i = 0; i < divider.coefficients_.size(); ++i)
                remainder.coefficients_[shift + i] -= ratio * divider[i];

            //* После вычитания старший равен нулю математически, но в double там может остаться 1e-17.
            //* Поэтому он убирается явно, иначе степень не уменьшится и цикл не закончится
            remainder.coefficients_.pop_back();
            remainder.normalize_();
        }

        if(!std::ranges::all_of(remainder.coefficients_, is_finite_))
            throw std::overflow_error("Polynomial coefficient is not representable: arithmetic overflowed");

        return { std::move(quotient), std::move(remainder) };
    }

    Polynomial::CoeffProxy::CoeffProxy(Polynomial& poly, const std::size_t indx)
        : poly_(poly), indx_(indx)
    {}

    Polynomial::CoeffProxy::operator coeff_t() const noexcept
    {
        if(indx_ >= poly_.coefficients_.size())
            return coeff_t{0};

        return poly_.coefficients_[indx_];
    }

    Polynomial::CoeffProxy& Polynomial::CoeffProxy::operator=(coeff_t new_coeff)
    {
        //* Проверка до resize: при ошибке многочлен остаётся прежним
        if(!is_finite_(new_coeff))
            throw std::invalid_argument("Polynomial coefficient must be a finite number");

        if(indx_ >= poly_.coefficients_.size())
        {
            //* За концом и так ноль, расширять хранилище незачем
            if(new_coeff == coeff_t{0})
                return *this;

            poly_.coefficients_.resize(indx_ + 1, coeff_t{0});
        }

        poly_.coefficients_[indx_] = new_coeff;

        poly_.normalize_();

        return *this;
    }

    Polynomial::CoeffProxy& Polynomial::CoeffProxy::operator=(const CoeffProxy& other)
    {
        //* Копируется значение коэффициента, а не сам прокси: p[0] = p[1]
        return *this = static_cast<coeff_t>(other);
    }

    Polynomial::CoeffProxy& Polynomial::CoeffProxy::operator+=(coeff_t value)
    {
        return *this = static_cast<coeff_t>(*this) + value;
    }

    Polynomial::CoeffProxy& Polynomial::CoeffProxy::operator-=(coeff_t value)
    {
        return *this = static_cast<coeff_t>(*this) - value;
    }

    Polynomial::Polynomial(const std::span<const coeff_t> coefficients)
    {
        //* Нули отрезаются до разворота, пока старшие стоят в начале. NaN == 0 ложно,
        //* поэтому NaN не отрезается и доходит до проверки
        auto filered = coefficients | std::views::drop_while(is_zero_) | std::views::reverse;

        if(!std::ranges::all_of(filered, is_finite_))
            throw std::invalid_argument("Polynomial coefficients must be finite numbers");

        coefficients_ = decltype(coefficients_)(filered.begin(), filered.end());
    }

    Polynomial::Polynomial(std::initializer_list<coeff_t> coefficients) : Polynomial(std::span(coefficients))
    {}

    Polynomial::CoeffProxy Polynomial::operator[](std::size_t indx) noexcept
    {
        return CoeffProxy(*this, indx);
    }

    Polynomial::coeff_t Polynomial::operator[](std::size_t indx) const noexcept
    {
        return indx >= coefficients_.size() ? coeff_t{0} : coefficients_[indx];
    }

    Polynomial::coeff_t Polynomial::degree() const noexcept
    {
        if(coefficients_.empty())
            return -std::numeric_limits<coeff_t>::infinity();

        return static_cast<coeff_t>(coefficients_.size() - 1);
    }

    Polynomial::coeff_t Polynomial::operator()(Polynomial::coeff_t x) const
    {
        if(!is_finite_(x))
            throw std::invalid_argument("Polynomial argument must be a finite number");

        //* От старшего коэффициента к младшему: (...((a_n * x + a_n-1) * x + a_n-2)...) * x + a_0
        const auto value = std::accumulate(coefficients_.rbegin(), coefficients_.rend(), coeff_t{0},
            [x](coeff_t acc, coeff_t coeff)
            {
                return acc * x + coeff;
            }
        );

        if(!is_finite_(value))
            throw std::overflow_error("Polynomial value is not representable: arithmetic overflowed");

        return value;
    }

    Polynomial& Polynomial::operator+=(const Polynomial& other)
    {
        return combine_with_(other, std::plus<coeff_t>{});
    }

    Polynomial& Polynomial::operator-=(const Polynomial& other)
    {
        return combine_with_(other, std::minus<coeff_t>{});
    }

    Polynomial& Polynomial::operator*=(const Polynomial& other)
    {
        if(coefficients_.empty() || other.coefficients_.empty())
        {
            coefficients_.clear();
            return *this;
        }

        const auto result_size = coefficients_.size() + other.coefficients_.size() - 1;

        std::vector<coeff_t> result(static_cast<std::size_t>(result_size));

        for(std::size_t i = 0; i < coefficients_.size(); ++i)
        {
            for(std::size_t j = 0; j < other.coefficients_.size(); ++j)
            {
                result[i + j] += coefficients_[i] * other.coefficients_[j];

                if(!is_finite_(result[i + j]))
                    throw std::overflow_error("Polynomial coefficient is not representable: arithmetic overflowed");
            }
        }

        coefficients_ = std::move(result);

        normalize_();

        return *this;
    }

    Polynomial& Polynomial::operator/=(const Polynomial& other)
    {
        return *this = divide_(other).first;
    }

    Polynomial& Polynomial::operator%=(const Polynomial& other)
    {
        return *this = divide_(other).second;
    }

    Polynomial operator+(const Polynomial& first, const Polynomial& second)
    {
        Polynomial result = first;
        result += second;
        return result;
    }

    Polynomial operator-(const Polynomial& first, const Polynomial& second)
    {
        Polynomial result = first;
        result -= second;
        return result;
    }

    Polynomial operator*(const Polynomial& first, const Polynomial& second)
    {
        Polynomial result = first;
        result *= second;
        return result;
    }

    Polynomial operator/(const Polynomial& first, const Polynomial& second)
    {
        Polynomial result = first;
        result /= second;
        return result;
    }

    Polynomial operator%(const Polynomial& first, const Polynomial& second)
    {
        Polynomial result = first;
        result %= second;
        return result;
    }
}
