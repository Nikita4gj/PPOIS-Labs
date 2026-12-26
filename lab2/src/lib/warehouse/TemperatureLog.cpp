module;

#include <optional>

module lab2.warehouse.TemperatureLog;

import lab2.errors.Errors;

namespace lab2::warehouse {
    TemperatureLog::TemperatureLog(double min_celsius, double max_celsius)
        : min_celsius_(min_celsius),
          max_celsius_(max_celsius)
    {
        errors::require(min_celsius < max_celsius, "Нижняя граница температуры должна быть меньше верхней");
    }

    bool TemperatureLog::is_allowed(double celsius) const noexcept
    {
        return min_celsius_ <= celsius && celsius <= max_celsius_;
    }

    void TemperatureLog::record(double celsius)
    {
        readings_.push_back(celsius);
    }

    bool TemperatureLog::is_in_range() const noexcept
    {
        return !readings_.empty() && is_allowed(readings_.back());
    }

    int TemperatureLog::violations_count() const noexcept
    {
        int count = 0;

        for(const double celsius : readings_)
        {
            if(!is_allowed(celsius))
                ++count;
        }

        return count;
    }

    std::optional<double> TemperatureLog::average() const
    {
        if(readings_.empty())
            return std::nullopt;

        double sum = 0.0;

        for(const double celsius : readings_)
            sum += celsius;

        return sum / static_cast<double>(readings_.size());
    }

    void TemperatureLog::clear() noexcept
    {
        readings_.clear();
    }
}
