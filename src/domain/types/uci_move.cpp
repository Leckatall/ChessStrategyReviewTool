/**
 * @file
 * UCI move validation and field access.
 */

#include "uci_move.h"

#include <regex>
#include <stdexcept>
#include <utility>

namespace csrt::domain {
    UCIMove::UCIMove(std::string move) {
        if (!isValid(move)) {
            throw std::invalid_argument("Invalid UCI move: " + move);
        }
        m_value = std::move(move);
    }

    bool UCIMove::isValid(const std::string &move) {
        static const std::regex UCI_REGEX(R"(^[a-h][1-8][a-h][1-8][qrbn]?$)");
        return std::regex_match(move, UCI_REGEX);
    }

    std::string UCIMove::from() const {
        return m_value.substr(0, 2);
    }

    std::string UCIMove::to() const {
        return m_value.substr(2, 2);
    }

    char UCIMove::promotion() const {
        return m_value.length() > 4 ? m_value[4] : '\0';
    }
} // namespace csrt::domain

std::size_t std::hash<csrt::domain::UCIMove>::operator()(
    const csrt::domain::UCIMove &uci) const noexcept {
    return hash<std::string>{}(uci.value());
}
