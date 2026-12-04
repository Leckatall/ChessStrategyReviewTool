//
// Created by Lecka on 19/09/2025.
//

#include "move_card.h"

#include <qboxlayout.h>

namespace csrt::ui {
    MoveCard::MoveCard(domain::MoveData moveData, QWidget *parent)
        : QFrame(parent),
          m_moveData(moveData),
          m_moveLbl(new QLabel(QString::fromStdString(moveData.uci), this)),
          m_moveStats(new StatsWidget(moveData.stats, this)),
          m_layout(new QHBoxLayout(this)) {
        setFrameStyle(StyledPanel);
        m_layout->addWidget(m_moveLbl);
        m_layout->addWidget(m_moveStats);
        setLayout(m_layout);
    }
} // namespace csrt::ui
