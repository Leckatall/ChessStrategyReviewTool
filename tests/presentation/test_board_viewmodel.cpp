/**
 * @file
 * Tests for presentation::BoardViewModel, on a real session and use case.
 */

#include <algorithm>
#include <unordered_set>
#include <QtTest/QtTest>

#include "session/session.h"
#include "usecases/play_on_board.h"
#include "viewmodels/board_viewmodel.h"

using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::domain::ArrowKind;
using csrt::domain::PieceData;
using csrt::domain::PieceType;
using csrt::domain::Square;
using csrt::presentation::BoardViewModel;

namespace {
    /// The e2 square.
    const Square E2(5, 2);
    /// The e3 square.
    const Square E3(5, 3);
    /// The e4 square.
    const Square E4(5, 4);
    /// The e5 square.
    const Square E5(5, 5);
    /// The e7 square.
    const Square E7(5, 7);
    /// The g1 square.
    const Square G1(7, 1);
    /// The f3 square.
    const Square F3(6, 3);
    /// The h3 square.
    const Square H3(8, 3);

    /** A session at the starting position, its use case and the view model under test. */
    struct Fixture {
        Session session;                       ///< Owns the position the view model shows.
        PlayOnBoard playOnBoard{session};      ///< The use case the view model plays through.
        BoardViewModel viewModel{playOnBoard}; ///< The view model under test.
    };

    /** Returns whether @p useCase shows a piece of @p type on @p square. */
    bool hasPiece(const PlayOnBoard &useCase, PieceType type, const Square &square) {
        const auto pieces = useCase.pieces();
        return std::ranges::any_of(pieces, [&](const PieceData &piece) {
            return piece.type == type && piece.square == square;
        });
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of the click and arrow rules of presentation::BoardViewModel. Each case builds the
     * view model on a real application::Session and application::PlayOnBoard.
     */
    class TestBoardViewModel : public QObject {
        Q_OBJECT
    private slots:
        void clickOwnPieceSelects();
        void clickTargetPlaysMove();
        void clickSelectedDeselects();
        void clickOtherOwnPieceReselects();
        void clickEmptySquareClears();
        void clickOpponentPieceDoesNotSelect();
        void arrowDrawnIsStored();
        void undoClearsSelection();
    };

    /**
     * Clicking a piece that can move selects it with its targets and emits
     * BoardViewModel::changed() once.
     */
    void TestBoardViewModel::clickOwnPieceSelects() {
        Fixture f;
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E2);

        QVERIFY(f.viewModel.selectedSquare() == E2);
        QVERIFY(f.viewModel.targetSquares() == (std::unordered_set<Square>{E3, E4}));
        QCOMPARE(changedSpy.count(), 1);
    }

    /** Clicking a target of the selected piece plays the move and clears the selection. */
    void TestBoardViewModel::clickTargetPlaysMove() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E4);

        QVERIFY(!f.viewModel.selectedSquare());
        QVERIFY(f.viewModel.targetSquares().empty());
        QVERIFY(hasPiece(f.playOnBoard, PieceType::WhitePawn, E4));
        QVERIFY(changedSpy.count() >= 1);
    }

    /** Clicking the selected square deselects it and emits BoardViewModel::changed() once. */
    void TestBoardViewModel::clickSelectedDeselects() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E2);

        QVERIFY(!f.viewModel.selectedSquare());
        QVERIFY(f.viewModel.targetSquares().empty());
        QCOMPARE(changedSpy.count(), 1);
    }

    /** Clicking another piece that can move selects that piece and its targets instead. */
    void TestBoardViewModel::clickOtherOwnPieceReselects() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);

        f.viewModel.handleSquareClicked(G1);

        QVERIFY(f.viewModel.selectedSquare() == G1);
        QVERIFY(f.viewModel.targetSquares() == (std::unordered_set<Square>{F3, H3}));
    }

    /** Clicking a square that isn't a target clears the selection and plays nothing. */
    void TestBoardViewModel::clickEmptySquareClears() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);
        const QSignalSpy positionSpy(&f.playOnBoard, &PlayOnBoard::positionChanged);

        f.viewModel.handleSquareClicked(E5);

        QVERIFY(!f.viewModel.selectedSquare());
        QVERIFY(f.viewModel.targetSquares().empty());
        QCOMPARE(positionSpy.count(), 0);
        QVERIFY(hasPiece(f.playOnBoard, PieceType::WhitePawn, E2));
    }

    /** Clicking a piece of the side not to move selects nothing and emits nothing. */
    void TestBoardViewModel::clickOpponentPieceDoesNotSelect() {
        Fixture f;
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E7);

        QVERIFY(!f.viewModel.selectedSquare());
        QCOMPARE(changedSpy.count(), 0);
    }

    /**
     * A drawn arrow is stored as a domain::ArrowKind::Default arrow and emits
     * BoardViewModel::changed() once.
     */
    void TestBoardViewModel::arrowDrawnIsStored() {
        Fixture f;
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleArrowDrawn(E2, E4);

        QCOMPARE(f.viewModel.arrows().size(), 1u);
        const auto &arrow = f.viewModel.arrows().front();
        QVERIFY(arrow.from == E2);
        QVERIFY(arrow.to == E4);
        QVERIFY(arrow.kind == ArrowKind::Default);
        QCOMPARE(changedSpy.count(), 1);
    }

    /** Undo clears the selection, here a black piece selected after 1. e4. */
    void TestBoardViewModel::undoClearsSelection() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);
        f.viewModel.handleSquareClicked(E4);
        // Black to move: select a black piece.
        f.viewModel.handleSquareClicked(E7);
        QVERIFY(f.viewModel.selectedSquare() == E7);

        f.viewModel.undoMove();

        QVERIFY(!f.viewModel.selectedSquare());
        QVERIFY(f.viewModel.targetSquares().empty());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestBoardViewModel)
#include "test_board_viewmodel.moc"
