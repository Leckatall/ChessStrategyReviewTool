/**
 * @file
 * Formats fractions as percentages for display.
 */

#ifndef CHESSREPO_UITLS_H
#define CHESSREPO_UITLS_H
#include <cstdint>
#include <QString>

namespace csrt::presentation {
    /**
     * Formats @p value, a fraction where 1 is the whole, as a percentage with @p precision decimal
     * places and a percent sign, for example `0.5` as `50.00%`.
     */
    inline QString formatPercentage(double value, int precision = 2) {
        return QString::number(value * 100, 'f', precision) + "%";
    }
    /**
     * Formats @p numerator out of @p denominator as a percentage with @p precision decimal places.
     */
    inline QString toPercentage(const int numerator, int denominator, const int precision = 2) {
        return formatPercentage(numerator / static_cast<double>(denominator), precision);
    }
    /** Formats @p numerator out of @p denominator as toPercentage(int, int, int) does. */
    inline QString toPercentage(
        const std::int64_t numerator,
        const std::int64_t denominator,
        const int precision = 2) {
        return formatPercentage(numerator / static_cast<double>(denominator), precision);
    }

    /** Formats @p numerator out of @p denominator as a percentage with two decimal places. */
    inline QString toPercentage(const double numerator, const double denominator) {
        return formatPercentage(numerator / denominator);
    }
} // namespace csrt::presentation
#endif //CHESSREPO_UITLS_H