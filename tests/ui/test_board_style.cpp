/**
 * @file
 * Tests for ui::BoardStyle.
 */

#include <QFile>
#include <QtTest/QtTest>

#include "board/board_style.h"

using csrt::domain::ArrowKind;
using csrt::domain::PieceType;
using csrt::ui::BoardStyle;

namespace csrt::test {
    /** Tests of the defaults of ui::BoardStyle: piece resources and colours. */
    class TestBoardStyle : public QObject {
        Q_OBJECT
    private slots:
        void everyPieceHasAResource();
        void pieceResourcesKeepTheirPaths();
        void defaultArrowUsesDrawnColour();
        void labelsTakeTheOtherSquareColour();
    };

    /** Every piece type, white pawn to black king, has an SVG resource that exists. */
    void TestBoardStyle::everyPieceHasAResource() {
        const BoardStyle style;
        for (int i = static_cast<int>(PieceType::WhitePawn);
             i <= static_cast<int>(PieceType::BlackKing);
             ++i) {
            const QString resource = style.pieceResource(static_cast<PieceType>(i));
            QVERIFY2(QFile::exists(resource), qPrintable(resource));
        }
    }

    /** Piece resources keep their paths, such as `:/chess/w_pawn.svg`. */
    void TestBoardStyle::pieceResourcesKeepTheirPaths() {
        const BoardStyle style;

        QCOMPARE(style.pieceResource(PieceType::WhitePawn), QStringLiteral(":/chess/w_pawn.svg"));
        QCOMPARE(style.pieceResource(PieceType::BlackKing), QStringLiteral(":/chess/b_king.svg"));
    }

    /** A domain::ArrowKind::Default arrow takes the drawn-arrow colour. */
    void TestBoardStyle::defaultArrowUsesDrawnColour() {
        const BoardStyle style;

        QCOMPARE(style.arrowColour(ArrowKind::Default), style.drawnArrowColour);
    }

    /** A label on a light square takes the dark-square colour, and the reverse. */
    void TestBoardStyle::labelsTakeTheOtherSquareColour() {
        const BoardStyle style;

        QCOMPARE(style.labelOnLightSquareColour, style.darkSquareColour);
        QCOMPARE(style.labelOnDarkSquareColour, style.lightSquareColour);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestBoardStyle)
#include "test_board_style.moc"
