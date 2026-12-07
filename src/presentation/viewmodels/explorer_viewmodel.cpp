//
// Created by Lecka on 18/09/2025.
//

#include "explorer_viewmodel.h"

namespace csrt::presentation {
    ExplorerViewModel::ExplorerViewModel(
        application::ExplorePosition &explorePosition,
        application::Session &session,
        QObject *parent)
        : QObject(parent),
          m_explorePosition(explorePosition),
          m_session(session),
          m_tableModel(this),
          m_lastRequestedFen(fen()) {
        initConnections();
        // No positionChanged() announces the position the session starts in, so ask for it here.
        m_explorePosition.explore(m_lastRequestedFen);
    }

    void ExplorerViewModel::initConnections() {
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases
        // (ADR-0005).
        connect(
            &m_tableModel,
            &ExplorerTableModel::moveClicked,
            this,
            [this](const domain::UCIMove &uci) { m_session.playMove(uci); });
        connect(
            &m_session,
            &application::Session::positionChanged,
            this,
            &ExplorerViewModel::onPositionChanged);

        connect(
            &m_explorePosition,
            &application::ExplorePosition::explored,
            this,
            &ExplorerViewModel::onExplored);
        connect(
            &m_explorePosition,
            &application::ExplorePosition::failed,
            this,
            &ExplorerViewModel::onNetworkError);
    }

    // [docs: request-position-statistics]
    void ExplorerViewModel::onPositionChanged() {
        const domain::FEN current = fen();
        if (m_lastRequestedFen == current) {
            return;
        }
        m_lastRequestedFen = current;
        m_explorePosition.explore(current);
    }
    // [/docs: request-position-statistics]

    void ExplorerViewModel::exploreCurrentFen() {
        const domain::FEN current = fen();
        if (!current.data()) {
            setErrorMessage(QStringLiteral("FEN is empty"));
            return;
        }
        setErrorMessage({});
        setLoading(true);

        m_explorePosition.explore(current);
    }

    void ExplorerViewModel::refresh() {
        exploreCurrentFen();
    }

    void ExplorerViewModel::indexClicked(const QModelIndex &index) {
        m_tableModel.handleClick(index);
    }

    // [docs: update-explorer-table]
    void ExplorerViewModel::onExplored(const domain::PositionMoves &position) {
        m_tableModel.setPosition(position);
        updatePositionSummary(position.stats);
        setLoading(false);
    }
    // [/docs: update-explorer-table]

    void ExplorerViewModel::onNetworkError(const QString &message) {
        setLoading(false);
        setErrorMessage(message);
    }

    void ExplorerViewModel::setLoading(bool v) {
        if (m_loading == v)
            return;
        m_loading = v;
        emit loadingChanged();
    }

    void ExplorerViewModel::setErrorMessage(const QString &m) {
        if (m_errorMessage == m)
            return;
        m_errorMessage = m;
        emit errorMessageChanged();
    }

    void ExplorerViewModel::updatePositionSummary(const domain::PositionStats &position) {
        QString text = QString("Games: %1\nWhite Wins: %2\nDraws: %3\nBlack Wins: %4")
                           .arg(position.games)
                           .arg(position.whiteWins)
                           .arg(position.draws)
                           .arg(position.blackWins);
        // if (position.opening) {
        //     text += QString("\nOpening(name: \"%1\" eco: \"%2\")")
        //             .arg(position.opening.name, position.opening.eco);
        // }
        if (m_positionSummary == text)
            return;
        m_positionSummary = text;
        emit positionSummaryChanged();
    }
} // namespace csrt::presentation
