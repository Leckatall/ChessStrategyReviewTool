//
// Created by Lecka on 22/09/2025.
//

#ifndef CHESSREPO_BOARD_TABLE_VIEWMODEL_H
#define CHESSREPO_BOARD_TABLE_VIEWMODEL_H
#include <QObject>

#include "chess/board.h"
#include "models/chessboard/board_proxytblmodel.h"
#include "models/chessboard/board_tblmodel.h"

namespace csrt::presentation {
    // TODO: Make this more than a shitty copy of the board_controller
    class BoardTableViewModel: public QObject {
        Q_OBJECT

    public:
        explicit BoardTableViewModel(domain::Board &board, QObject *parent = nullptr);

        BoardProxyTblModel *boardProxyModel() { return &m_boardProxyModel; }

    public slots:
        void makeUciMove(const domain::UCIMove &uci);

        void handleSquareClicked(const QModelIndex &proxy_index);

        void flipBoard();

        void undoMove();

        signals:
            void boardChanged(const domain::FEN &fen);

    private:
        void initConnections();

        domain::Board &m_board;
        //TODO: WHY IS ALL THE BOARD LOGIC IN THIS STUPID TABLE MODEL
        BoardTblModel m_boardTblModel;
        BoardProxyTblModel m_boardProxyModel;
    };
}



#endif //CHESSREPO_BOARD_TABLE_VIEWMODEL_H
