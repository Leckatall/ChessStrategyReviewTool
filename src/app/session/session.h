//
// Created by Lecka on 02/12/2026.
//

#ifndef CHESSREPO_SESSION_H
#define CHESSREPO_SESSION_H
#include <QObject>

#include "chess/board.h"
#include "types/uci_move.h"

namespace csrt::application {
    // Only the session changes the board, and it announces every change.
    class Session : public QObject
    {
        Q_OBJECT

    public:
        explicit Session(QObject *parent = nullptr);

        [[nodiscard]] const domain::Board &board() const { return m_board; }

        bool playMove(const domain::UCIMove &move);

        bool undoMove();

    signals:
        void positionChanged();

    private:
        domain::Board m_board;
    };
} // namespace csrt::application

#endif //CHESSREPO_SESSION_H
