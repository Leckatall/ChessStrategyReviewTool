//
// Created by Lecka on 22/09/2025.
//

#include "board_table_viewmodel.h"

namespace csrt::presentation {
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    BoardTableViewModel::BoardTableViewModel(application::Session &session, QObject *parent)
        : QObject(parent),
          m_session(session),
          m_boardTblModel(m_session.board(), this),
          m_boardProxyModel(this) {
        m_boardProxyModel.setSourceModel(&m_boardTblModel);
        initConnections();
    }

    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    void BoardTableViewModel::makeUciMove(const domain::UCIMove &uci) {
        m_session.playMove(uci);
    }

    void BoardTableViewModel::handleSquareClicked(const QModelIndex &proxyIndex) {
        const auto index = m_boardProxyModel.mapToSource(proxyIndex);
        m_boardTblModel.beginUpdate();
        // Has a piece already been selected?
        if (m_boardTblModel.squareSelected()) {
            const chess::Square source = m_boardTblModel.indexToSquare(
                m_boardTblModel.selectedSquare());
            const chess::Square target = m_boardTblModel.indexToSquare(index);
            makeUciMove(chess::uci::moveToUci(chess::Move::make(source, target)));
        }
        m_boardTblModel.trySelect(index);
        m_boardTblModel.endUpdate();
    }

    void BoardTableViewModel::flipBoard() {
        m_boardProxyModel.flip();
    }

    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    void BoardTableViewModel::undoMove() {
        m_session.undoMove();
    }

    // The table model keeps a copy of the board for display;
    // replace it whenever the session's board changes.
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    void BoardTableViewModel::onPositionChanged() {
        m_boardTblModel.clearSelection();
        m_boardTblModel.setState(m_session.board());
    }

    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    void BoardTableViewModel::initConnections() {
        connect(
            &m_session,
            &application::Session::positionChanged,
            this,
            &BoardTableViewModel::onPositionChanged);
    }
} // namespace csrt::presentation
