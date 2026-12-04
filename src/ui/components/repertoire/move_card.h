//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_MOVE_CARD_H
#define CHESSREPO_MOVE_CARD_H
#include <qboxlayout.h>
#include <QFrame>
#include <QLabel>
#include <QMouseEvent>

#include "types/collections.h"
#include "components/common/stats_painter.h"


namespace csrt::ui {
    class MoveCard : public QFrame {
        Q_OBJECT

    public:
        explicit MoveCard(domain::MoveData moveData, QWidget *parent = nullptr);

        signals:
            void clicked(domain::MoveData moveData);

    private:
        // void initLayout();
        void mousePressEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton)
                emit clicked(m_moveData);
        }
        domain::MoveData m_moveData;
        bool m_recommended;

        QLabel* m_moveLbl;
        StatsWidget* m_moveStats;
        QHBoxLayout* m_layout;
    };
}



#endif //CHESSREPO_MOVE_CARD_H