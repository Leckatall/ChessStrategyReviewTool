//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_UITLS_H
#define CHESSREPO_UITLS_H
#include "types/fen.h"
#include "types/uci_move.h"
#include <chess.hpp>
#include <QString>

namespace csrt::presentation {
    inline QString formatPercentage(double value, int precision = 2) {
        return QString::number(value * 100, 'f', precision) + "%";
    }
    inline QString toPercentage(const int numerator, int denominator, const int precision = 2) {
        return formatPercentage(numerator / static_cast<double>(denominator), precision);
    }
    inline QString toPercentage(
        const std::int64_t numerator,
        const std::int64_t denominator,
        const int precision = 2) {
        return formatPercentage(numerator / static_cast<double>(denominator), precision);
    }

    inline QString toPercentage(const double numerator, const double denominator) {
        return formatPercentage(numerator / denominator);
    }
    inline QString uciToSan(const domain::FEN &fen, const domain::UCIMove &move) {
        const chess::Board board(fen.value());
        return QString::fromStdString(
            chess::uci::moveToSan(board, chess::uci::uciToMove(board, move.value())));
    }
} // namespace csrt::presentation
#endif //CHESSREPO_UITLS_H