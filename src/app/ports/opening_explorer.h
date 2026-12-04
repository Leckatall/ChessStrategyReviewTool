//
// Created by Lecka on 04/12/2026.
//

#ifndef CHESSREPO_OPENING_EXPLORER_H
#define CHESSREPO_OPENING_EXPLORER_H
#include <QObject>
#include <QString>

#include "types/fen.h"
#include "types/position/position_moves.h"

namespace csrt::application {
    // Driven port: move statistics for a position. The data layer implements it, and the app layer knows only this
    // interface.
    class OpeningExplorer : public QObject
    {
        Q_OBJECT

    public:
        explicit OpeningExplorer(QObject *parent = nullptr)
            : QObject(parent) {}

        // Asks for the statistics of fen. The answer is an explored() or failed() signal for that FEN, which may be
        // emitted before this call returns.
        virtual void explore(const domain::FEN &fen) = 0;

    signals:
        void explored(const csrt::domain::PositionMoves &position);

        void failed(const csrt::domain::FEN &fen, const QString &message);
    };
} // namespace csrt::application

#endif //CHESSREPO_OPENING_EXPLORER_H
