//
// Created by Lecka on 07/03/2025.
//

#include "square_delegate.h"

#include <QPainter>

#include "models/chessboard/board_tblmodel.h"

namespace csrt::ui {
    void SquareDelegate::paint(
        QPainter *painter,
        const QStyleOptionViewItem &option,
        const QModelIndex &index) const {
        const QRect rect = option.rect;
        const auto data = index.data().value<SquareData>();
        // TODO: This should really be like 5 methods lol

        const auto squareColor = data.isLight ? m_lightSquareColor : m_darkSquareColor;
        painter->fillRect(rect, squareColor);

        if (data.isSelected) {
            painter->fillRect(rect, QColor(124, 192, 203, 180));
        }

        // Draw highlight
        if (data.isHighlighted) {
            painter->setPen(Qt::NoPen);
            painter->setBrush(QColor(173, 216, 230, 128));
            painter->drawEllipse(rect.center(), rect.width() / 4, rect.height() / 4);
        }

        // Draw piece
        int piece = static_cast<int>(data.piece);
        painter->setPen(Qt::white);
        if (piece > 5) {
            // If piece is not white
            painter->setPen(Qt::black);
            piece -= 6;
        }

        const QString unicodePiece = data.piece == domain::PieceType::None ? "" :
                                                                             UNICODE_PIECE[piece];

        painter->setFont(QFont(m_pieceFont, 24));
        painter->drawText(rect, Qt::AlignCenter, unicodePiece);

        // Draw coords
        // MAYBE: put drawing of coords in seperate  method
        const auto coordsColor = data.isLight ? m_darkSquareColor : m_lightSquareColor;
        int padding = 2;
        painter->setPen(coordsColor);
        painter->setFont(QFont("Arial", 16, QFont::Weight::Bold));
        // Draw coords if appropriate
        if (index.row() == 7) {
            // Draw file headings
            auto bottomRightRect = QRect(
                rect.right() - rect.width() / 4 - padding,
                rect.bottom() - rect.height() / 4 - padding,
                rect.width() / 4,
                rect.height() / 4);
            QString file = index.model()
                               ->headerData(index.column(), Qt::Horizontal, Qt::DisplayRole)
                               .toString();
            painter->drawText(bottomRightRect, Qt::AlignCenter, file);
        }
        if (index.column() == 0) {
            // Draw rank headings
            auto topLeftRect = QRect(
                rect.left() + padding,
                rect.top() + padding,
                rect.width() / 4,
                rect.height() / 4);
            QString rank =
                index.model()->headerData(index.row(), Qt::Vertical, Qt::DisplayRole).toString();
            painter->drawText(topLeftRect, Qt::AlignCenter, rank);
        }
    }
} // namespace csrt::ui
