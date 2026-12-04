//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_MOVE_CARD_H
#define CHESSREPO_MOVE_CARD_H
#include <QFrame>
#include <QLabel>
#include <QMouseEvent>
#include <qboxlayout.h>

#include "components/common/stats_painter.h"
#include "types/collections.h"

namespace csrt::ui {
    class MoveCard : public QFrame
    {
        Q_OBJECT

    public:
        explicit MoveCard(domain::MoveData moveData, QWidget *parent = nullptr);

    signals:
        void clicked(domain::MoveData moveData);

    private:
        // void initLayout();
        void mousePressEvent(QMouseEvent *event) override {
            if (event->button() == Qt::LeftButton)
                emit clicked(m_moveData);
        }
        domain::MoveData m_moveData;
        bool m_recommended;

        QLabel *m_moveLbl;
        StatsWidget *m_moveStats;
        QHBoxLayout *m_layout;
    };
} // namespace csrt::ui

#endif //CHESSREPO_MOVE_CARD_H