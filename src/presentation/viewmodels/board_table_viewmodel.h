//
// Created by Lecka on 22/09/2025.
//

#ifndef CHESSREPO_BOARD_TABLE_VIEWMODEL_H
#define CHESSREPO_BOARD_TABLE_VIEWMODEL_H
#include <QObject>

#include "models/chessboard/board_proxytblmodel.h"
#include "models/chessboard/board_tblmodel.h"
#include "session/session.h"

namespace csrt::presentation {
    // TODO: Make this more than a shitty copy of the board_controller
    class BoardTableViewModel : public QObject {
        Q_OBJECT

    public:
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases
        // (ADR-0005).
        explicit BoardTableViewModel(application::Session &session, QObject *parent = nullptr);

        BoardProxyTblModel *boardProxyModel() { return &m_boardProxyModel; }

    public slots:
        void makeUciMove(const domain::UCIMove &uci);

        void handleSquareClicked(const QModelIndex &proxyIndex);

        void flipBoard();

        void undoMove();

    private slots:
        void onPositionChanged();

    private:
        void initConnections();

        // DEPRECATED: uses Session directly; presentation must reach app only through use cases
        // (ADR-0005).
        application::Session &m_session;
        //TODO: WHY IS ALL THE BOARD LOGIC IN THIS STUPID TABLE MODEL
        BoardTblModel m_boardTblModel;
        BoardProxyTblModel m_boardProxyModel;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_BOARD_TABLE_VIEWMODEL_H
