/**
 * @file
 * How the chessboard looks: its colours, piece set, coordinate labels and marker sizes.
 */

#ifndef CHESSREPO_BOARD_STYLE_H
#define CHESSREPO_BOARD_STYLE_H
#include <array>
#include <utility>
#include <QColor>
#include <QLatin1String>
#include <QString>

#include "chess/piece.h"
#include "notation/arrow.h"

namespace csrt::ui {
    /**
     * How a BoardGraphicsView draws the board. A default-constructed style is the standard look.
     *
     * Sizes named `…InSquares` are fractions of a square's width. Sizes named `…Scene…` are in the
     * view's scene units, in which a square is BoardGraphicsView::SQUARE_SCENE_SIZE wide.
     */
    struct BoardStyle {
        QColor lightSquareColour{100, 100, 100, 100}; ///< The light squares' fill.
        QColor darkSquareColour{0, 0, 0, 100};        ///< The dark squares' fill.
        QColor selectionColour{124, 192, 203, 180};   ///< The fill over the selected square.
        QColor targetColour{173, 216, 230, 128};      ///< The dots on the move targets.
        QColor drawnArrowColour{21, 120, 27, 170};    ///< Arrows the user drew.

        /// The coordinate labels on light squares: the dark squares' colour, so they show.
        QColor labelOnLightSquareColour = darkSquareColour;
        /// The coordinate labels on dark squares: the light squares' colour, so they show.
        QColor labelOnDarkSquareColour = lightSquareColour;

        qreal targetRadiusInSquares = 0.25;   ///< A target dot's radius.
        qreal arrowShaftWidthInSquares = 0.2; ///< The width of an arrow's shaft.
        qreal arrowHeadWidthInSquares = 0.45; ///< The width of an arrow's head at its base.
        qreal arrowHeadLengthInSquares = 0.4; ///< The length of an arrow's head, base to tip.

        QString labelFontFamily = QStringLiteral("Arial"); ///< The coordinate labels' font.
        bool labelBold = true;                             ///< Whether the labels are bold.
        int labelSceneFontSize = 20; ///< The labels' font size, in scene units.
        /// The gap between a label and its square's edges, in scene units.
        qreal labelScenePadding = 2;

        /// The resource folder of the piece set. It holds one `<w|b>_<piece>.svg` per piece.
        QString pieceSetFolder = QStringLiteral(":/chess");

        /** The colour of an arrow of @p kind. */
        [[nodiscard]] QColor arrowColour(domain::Arrow::Kind kind) const;

        /** The SVG resource for @p type, which must not be PieceType::None. */
        [[nodiscard]] QString pieceResource(domain::PieceType type) const;
    };

    inline QColor BoardStyle::arrowColour(const domain::Arrow::Kind kind) const {
        switch (kind) {
        case domain::Arrow::Kind::Default:
            return drawnArrowColour;
        }
        return drawnArrowColour;
    }

    inline QString BoardStyle::pieceResource(const domain::PieceType type) const {
        // PieceType lists the six white pieces, then the six black ones, in this order.
        static const std::array<const char *, 6> NAMES =
            {"pawn", "knight", "bishop", "rook", "queen", "king"};
        const int index = std::to_underlying(type);
        const char *colour = index < 6 ? "w" : "b";
        return QStringLiteral("%1/%2_%3.svg")
            .arg(pieceSetFolder, QLatin1String(colour), QLatin1String(NAMES.at(index % 6)));
    }
} // namespace csrt::ui

#endif //CHESSREPO_BOARD_STYLE_H
