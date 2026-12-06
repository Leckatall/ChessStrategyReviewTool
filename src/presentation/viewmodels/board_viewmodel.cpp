/**
 * @file
 * The chessboard view model's click handling.
 */

#include "board_viewmodel.h"

#include <utility>

namespace csrt::presentation {
    BoardViewModel::BoardViewModel(application::PlayOnBoard &playOnBoard, QObject *parent)
        : QObject(parent),
          m_playOnBoard(playOnBoard) {
        connect(
            &m_playOnBoard,
            &application::PlayOnBoard::positionChanged,
            this,
            &BoardViewModel::onPositionChanged);
        connect(
            &m_playOnBoard,
            &application::PlayOnBoard::arrowsChanged,
            this,
            &BoardViewModel::changed);
    }

    std::vector<domain::PieceData> BoardViewModel::pieces() const {
        return m_playOnBoard.pieces();
    }

    const std::vector<domain::Arrow> &BoardViewModel::arrows() const {
        return m_playOnBoard.arrows();
    }

    // [docs: handle-square-click]
    void BoardViewModel::handleSquareClicked(const csrt::domain::Square &square) {
        if (m_selectedSquare && m_targetSquares.contains(square)) {
            const domain::Square from = *m_selectedSquare;
            clearSelection();
            // The resulting positionChanged() emits changed().
            m_playOnBoard.playMove(from, square);
            return;
        }
        if (m_selectedSquare == square) {
            clearSelection();
            emit changed();
            return;
        }
        if (trySelect(square)) {
            emit changed();
            return;
        }
        if (m_selectedSquare) {
            clearSelection();
            emit changed();
        }
    }
    // [/docs: handle-square-click]

    void BoardViewModel::handleArrowDrawn(
        const csrt::domain::Square &from,
        const csrt::domain::Square &to) {
        m_playOnBoard.drawArrow({from, to});
    }

    void BoardViewModel::undoMove() {
        m_playOnBoard.undoMove();
    }

    bool BoardViewModel::trySelect(const domain::Square &square) {
        auto targets = m_playOnBoard.legalTargetsFrom(square);
        if (targets.empty()) {
            return false;
        }
        m_selectedSquare = square;
        m_targetSquares = std::move(targets);
        return true;
    }

    void BoardViewModel::clearSelection() {
        m_selectedSquare.reset();
        m_targetSquares.clear();
    }

    void BoardViewModel::onPositionChanged() {
        clearSelection();
        emit changed();
    }
} // namespace csrt::presentation
