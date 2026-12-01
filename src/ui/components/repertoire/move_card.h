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
#include "ui/components/common/stats_painter.h"


namespace csrt::ui {
    class MoveCard : public QFrame {
        Q_OBJECT

    public:
        explicit MoveCard(domain::MoveData move_data, QWidget *parent = nullptr);

        signals:
            void clicked(domain::MoveData move_data);

    private:
        // void initLayout();
        void mousePressEvent(QMouseEvent* event) override {
            if (event->button() == Qt::LeftButton)
                emit clicked(m_move_data);
        }
        domain::MoveData m_move_data;
        bool m_recommended;

        QLabel* m_move_lbl;
        StatsWidget* m_move_stats;
        QHBoxLayout* m_layout;
    };
}



#endif //CHESSREPO_MOVE_CARD_H