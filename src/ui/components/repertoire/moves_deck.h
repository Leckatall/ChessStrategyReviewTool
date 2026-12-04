//
// Created by Lecka on 13/06/2025.
//

#ifndef MOVES_DECK_H
#define MOVES_DECK_H
#include <QScrollArea>
#include <qboxlayout.h>

#include "move_card.h"

namespace csrt::domain {
    struct MoveData;
}

namespace csrt::ui {
    class MovesDeck : public QFrame
    {
        Q_OBJECT

    public:
        explicit MovesDeck(QWidget *parent = nullptr);

        MoveCard *moveCard() { return m_moveCards.first(); }

    public slots:
        void setMoves(QList<domain::MoveData> moves);

    signals:
        void moveClicked(domain::MoveData move);

    private:
        QScrollArea *m_scrollArea;
        QWidget *m_scrollWidget;
        QVBoxLayout *m_scrollLayout;
        QList<MoveCard *> m_moveCards;
    };
} // namespace csrt::ui

#endif //MOVES_DECK_H
