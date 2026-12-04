//
// Created by Lecka on 02/12/2026.
//

#include "session.h"

namespace csrt::application {
    Session::Session(QObject *parent)
        : QObject(parent) {}

    bool Session::playMove(const domain::UCIMove &move) {
        if (!m_board.playMove(move)) {
            return false;
        }
        emit positionChanged();
        return true;
    }

    bool Session::undoMove() {
        if (!m_board.undoLastMove()) {
            return false;
        }
        emit positionChanged();
        return true;
    }
} // namespace csrt::application
