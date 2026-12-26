module;

#include <utility>
#include <string>

module lab2.quality.BatchRecall;

import lab2.common.Quantity;
import lab2.errors.Errors;
import lab2.common.Date;

namespace lab2::quality {
    namespace {
        //* Чем опаснее дефект, тем быстрее нужно собрать проданное
        constexpr int CRITICAL_RECALL_DAYS = 1;
        constexpr int SERIOUS_RECALL_DAYS  = 3;
        constexpr int MINOR_RECALL_DAYS    = 10;

        int days_to_respond(RecallSeverity severity) noexcept
        {
            switch(severity)
            {
                case RecallSeverity::critical: return CRITICAL_RECALL_DAYS;
                case RecallSeverity::serious:  return SERIOUS_RECALL_DAYS;
                default:                       return MINOR_RECALL_DAYS;
            }
        }
    }

    BatchRecall::BatchRecall(std::string batch_number, std::string reason, RecallSeverity severity,
                             common::Date announced, common::Quantity sold)
        : batch_number_(std::move(batch_number)),
          reason_(std::move(reason)),
          severity_(severity),
          announced_(announced),
          sold_(sold)
    {
        errors::require(!batch_number_.empty() && !reason_.empty(), "Для отзыва нужны номер партии и причина");
    }

    common::Date BatchRecall::deadline() const
    {
        return announced_.plus_days(days_to_respond(severity_));
    }

    common::Quantity BatchRecall::remaining() const
    {
        return sold_ - recovered_;
    }

    void BatchRecall::register_recovered(common::Quantity quantity)
    {
        errors::require(quantity <= remaining(), "Вернули больше упаковок, чем было продано");

        recovered_ += quantity;
    }

    bool BatchRecall::is_completed() const
    {
        return remaining().is_zero();
    }

    bool BatchRecall::is_overdue(common::Date today) const
    {
        return !is_completed() && today > deadline();
    }

    bool BatchRecall::requires_public_warning() const noexcept
    {
        return severity_ == RecallSeverity::critical;
    }
}
