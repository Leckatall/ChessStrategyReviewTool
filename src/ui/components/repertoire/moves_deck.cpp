//
// Created by Lecka on 13/06/2025.
//

#include "moves_deck.h"

#include "types/collections.h"
#include "types/uci_move.h"

namespace csrt::ui {
    MovesDeck::MovesDeck(QWidget *parent)
        : QFrame(parent),
          m_scrollArea(new QScrollArea(this)),
          m_scrollWidget(new QWidget(m_scrollArea)),
          m_scrollLayout(new QVBoxLayout(m_scrollWidget)) {
        m_scrollArea->setWidgetResizable(true);
        m_scrollArea->setWidget(m_scrollWidget);

        m_scrollLayout->setAlignment(Qt::AlignTop);
        m_scrollLayout->setSpacing(8);

        auto layout = new QVBoxLayout(this);
        //layout->setContentsMargins(0, 0, 0, 0);
        m_scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        layout->addWidget(m_scrollArea);
        setLayout(layout);
    }

    void MovesDeck::setMoves(QList<domain::MoveData> moves) {
        while (QLayoutItem *item = m_scrollLayout->takeAt(0)) {
            delete item->widget();
            delete item;
        }
        m_moveCards.clear();
        m_moveCards.reserve(moves.size());
        for (const auto &move : moves) {
            auto *card = new MoveCard(move, this);
            m_moveCards.append(card);
            card->setFixedHeight(50);
            m_scrollLayout->addWidget(card);
            connect(card, &MoveCard::clicked, this, [this](const domain::MoveData &moveData) {
                emit moveClicked(moveData);
            });
        }
    }
} // namespace csrt::ui
