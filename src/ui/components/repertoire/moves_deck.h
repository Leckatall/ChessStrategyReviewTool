//
// Created by Lecka on 13/06/2025.
//

#ifndef MOVES_DECK_H
#define MOVES_DECK_H
#include <qboxlayout.h>
#include <QScrollArea>

#include "move_card.h"

namespace csrt::domain {
    struct MoveData;
}

namespace csrt::ui {
    class MovesDeck : public QFrame {
        Q_OBJECT

    public:
        explicit MovesDeck(QWidget *parent = nullptr);

        MoveCard *getMoveCard() {return m_move_cards.first();}

    public slots:
        void setMoves(QList<domain::MoveData> moves);

    signals:
        void moveClicked(domain::MoveData move);

    private:
        QScrollArea *m_scrollArea;
        QWidget *m_scroll_widget;
        QVBoxLayout *m_scroll_layout;
        QList<MoveCard *> m_move_cards;
    };
}


#endif //MOVES_DECK_H
