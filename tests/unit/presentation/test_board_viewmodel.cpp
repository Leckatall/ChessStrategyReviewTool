/**
 * @file
 * Tests for presentation::BoardViewModel, on a real session and use case.
 */

#include "test_board_viewmodel.h"

#include <algorithm>
#include <unordered_set>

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
    const Square E2(5, 2);
    const Square E3(5, 3);
    const Square E4(5, 4);
    const Square E5(5, 5);
    const Square E7(5, 7);
    const Square G1(7, 1);
    const Square F3(6, 3);
    const Square H3(8, 3);

    // A session, its use case and the view model under test.
    struct Fixture {
        Session session;
        PlayOnBoard playOnBoard{session};
        BoardViewModel viewModel{playOnBoard};
    };

    bool hasPiece(const PlayOnBoard &useCase, PieceType type, const Square &square) {
        const auto pieces = useCase.pieces();
        return std::ranges::any_of(pieces, [&](const PieceData &piece) {
            return piece.type == type && piece.square == square;
        });
    }
} // namespace

namespace csrt::test {
    void TestBoardViewModel::clickOwnPieceSelects() {
        Fixture f;
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E2);

        QVERIFY(f.viewModel.selectedSquare() == E2);
        QVERIFY(f.viewModel.targetSquares() == (std::unordered_set<Square>{E3, E4}));
        QCOMPARE(changedSpy.count(), 1);
    }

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

    void TestBoardViewModel::clickSelectedDeselects() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E2);

        QVERIFY(!f.viewModel.selectedSquare());
        QVERIFY(f.viewModel.targetSquares().empty());
        QCOMPARE(changedSpy.count(), 1);
    }

    void TestBoardViewModel::clickOtherOwnPieceReselects() {
        Fixture f;
        f.viewModel.handleSquareClicked(E2);

        f.viewModel.handleSquareClicked(G1);

        QVERIFY(f.viewModel.selectedSquare() == G1);
        QVERIFY(f.viewModel.targetSquares() == (std::unordered_set<Square>{F3, H3}));
    }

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

    void TestBoardViewModel::clickOpponentPieceDoesNotSelect() {
        Fixture f;
        const QSignalSpy changedSpy(&f.viewModel, &BoardViewModel::changed);

        f.viewModel.handleSquareClicked(E7);

        QVERIFY(!f.viewModel.selectedSquare());
        QCOMPARE(changedSpy.count(), 0);
    }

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
