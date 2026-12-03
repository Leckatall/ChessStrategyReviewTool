//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_EXPLORER_VIEWMODEL_H
#define CHESSREPO_EXPLORER_VIEWMODEL_H
#include <QList>
#include <QObject>
#include <QString>
#include <qtypes.h>

// DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
#include "explorer/lichess_explorer_service.h"
// DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
#include "persistence/repertoire_persistence.h"
#include "models/explorer_tblmodel.h"
#include "session/session.h"

namespace csrt::presentation {
    class ExplorerViewModel : public QObject {
        Q_OBJECT

        Q_PROPERTY(TableModel* tableModel READ tableModel CONSTANT)
        Q_PROPERTY(bool loading READ loading NOTIFY loadingChanged)
        Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)
        Q_PROPERTY(QString positionSummary READ positionSummary NOTIFY positionSummaryChanged)
        //Q_PROPERTY(QString fen READ fen WRITE setFen NOTIFY fenChanged)

    public:
        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
        explicit ExplorerViewModel(data::LichessExplorerService &service,
                                   data::RepertoirePersistence &persistence,
                                   application::Session &session,
                                   QObject *parent = nullptr);

        TableModel *tableModel() { return &m_tableModel; }

        [[nodiscard]] bool loading() const { return m_loading; }
        [[nodiscard]] const QString &errorMessage() const { return m_errorMessage; }
        [[nodiscard]] const QString &positionSummary() const { return m_positionSummary; }

        // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
        [[nodiscard]] domain::FEN fen() const { return m_session.board().fen(); }

    public slots:
        // Commands the view can trigger
        void exploreCurrentFen();

        void refresh();

        void indexClicked(const QModelIndex &index);

    signals:
        // Property change signals
        void loadingChanged();

        void errorMessageChanged();

        void positionSummaryChanged();

        void fenChanged(domain::FEN fen);

    private slots:
        // Connected to the session
        void onPositionChanged();

        // Connected to the service
        void onGotPositionData(const domain::PositionGraph &position);

        void onNetworkError(const QString &message);

    private:
        void initConnections();

        void setLoading(bool v);

        void setErrorMessage(const QString &m);

        void updatePositionSummary(const domain::PositionStats &position);

        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
        data::LichessExplorerService &m_service;
        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
        data::RepertoirePersistence &m_persistence;
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
        application::Session &m_session;
        TableModel m_tableModel;

        // Not the current position (that is the session's): the last position a fetch was requested for,
        // so the same position is not fetched twice.
        domain::FEN m_lastRequestedFen;
        bool m_loading{false};
        QString m_errorMessage;
        QString m_positionSummary = "Position summary will appear here.";
    };
};


#endif //CHESSREPO_EXPLORER_VIEWMODEL_H
