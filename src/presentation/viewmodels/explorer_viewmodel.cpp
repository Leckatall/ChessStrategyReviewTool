//
// Created by Lecka on 18/09/2025.
//

#include "explorer_viewmodel.h"

// DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
using namespace csrt::data;

namespace csrt::presentation {
    ExplorerViewModel::ExplorerViewModel(LichessExplorerService &service,
                                         data::RepertoirePersistence &persistence,
                                         application::Session &session,
                                         QObject *parent)
        : QObject(parent),
          m_service(service),
          m_persistence(persistence),
          m_session(session),
          m_tableModel(this),
          m_lastRequestedFen(domain::FEN::startingPosition()) {
        initConnections();
    }

    void ExplorerViewModel::initConnections() {
        // Might cause an issue because of the using namespace if the signal don't put the redundant namespace before the class
        // Connect to service outputs

        // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
        connect(&m_tableModel, &TableModel::moveClicked,
                this, [this](const domain::UCIMove &uci) {
                    m_session.playMove(uci);
                });
        connect(&m_session, &application::Session::positionChanged,
                this, &ExplorerViewModel::onPositionChanged);

        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
        connect(this, &ExplorerViewModel::fenChanged, &m_service, &LichessExplorerService::fetch_opening_data);
        connect(&m_service, &LichessExplorerService::gotOpeningGraph,
                this, &ExplorerViewModel::onGotPositionData);
        connect(&m_service, &LichessExplorerService::errorOccurred,
                this, &ExplorerViewModel::onNetworkError);
    }

    void ExplorerViewModel::onPositionChanged() {
        const domain::FEN current = fen();
        if (m_lastRequestedFen == current) {
            return;
        }
        m_lastRequestedFen = current;
        emit fenChanged(current);
    }

    void ExplorerViewModel::exploreCurrentFen() {
        const domain::FEN current = fen();
        if (!current.data()) {
            setErrorMessage(QStringLiteral("FEN is empty"));
            return;
        }
        setErrorMessage({});
        setLoading(true);

        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
        m_service.fetch_opening_data(current);
    }

    void ExplorerViewModel::refresh() {
        exploreCurrentFen();
    }

    void ExplorerViewModel::indexClicked(const QModelIndex &index) {
        m_tableModel.handleClick(index);
    }

    void ExplorerViewModel::onGotPositionData(const domain::PositionGraph &position) {
        m_tableModel.setGraph(position);
    }

    void ExplorerViewModel::onNetworkError(const QString &message) {
        setLoading(false);
        setErrorMessage(message);
    }

    void ExplorerViewModel::setLoading(bool v) {
        if (m_loading == v) return;
        m_loading = v;
        emit loadingChanged();
    }

    void ExplorerViewModel::setErrorMessage(const QString &m) {
        if (m_errorMessage == m) return;
        m_errorMessage = m;
        emit errorMessageChanged();
    }

    void ExplorerViewModel::updatePositionSummary(const domain::PositionStats &position) {
        QString text = QString("Games: %1\nWhite Wins: %2\nDraws: %3\nBlack Wins: %4")
                .arg(position.games)
                .arg(position.white_wins)
                .arg(position.draws)
                .arg(position.black_wins);
        // if (position.opening) {
        //     text += QString("\nOpening(name: \"%1\" eco: \"%2\")")
        //             .arg(position.opening.name, position.opening.eco);
        // }
        if (m_positionSummary == text) return;
        m_positionSummary = text;
        emit positionSummaryChanged();
    }
}
