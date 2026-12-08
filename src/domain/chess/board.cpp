/**
 * @file
 * The chess board's moves, legal-move lookup and position loading, on top of the chess library.
 */

#include "board.h"

#include <algorithm>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "chess.hpp"

namespace csrt::domain {
    namespace {
        /** The library's square for @p square. */
        chess::Square toLibrary(const Square &square) {
            return chess::Square(square.index());
        }

        /** The domain's square for the library's @p square. */
        Square fromLibrary(const chess::Square square) {
            return Square::fromIndex(square.index());
        }

        /**
         * The domain's piece type for the library's @p piece; PieceType::None for an empty square.
         */
        PieceType fromLibrary(const chess::Piece piece) {
            const std::unordered_map<std::string, PieceType> libraryLetters{
                {"P", PieceType::WhitePawn},
                {"N", PieceType::WhiteKnight},
                {"B", PieceType::WhiteBishop},
                {"R", PieceType::WhiteRook},
                {"Q", PieceType::WhiteQueen},
                {"K", PieceType::WhiteKing},
                {"p", PieceType::BlackPawn},
                {"n", PieceType::BlackKnight},
                {"b", PieceType::BlackBishop},
                {"r", PieceType::BlackRook},
                {"q", PieceType::BlackQueen},
                {"k", PieceType::BlackKing},
                {".", PieceType::None}};
            return libraryLetters.at(std::string(piece));
        }
    } // namespace

    /** The library's board and everything Board keeps alongside it. */
    struct Board::Impl {
        /**
         * A move played on the board, kept both ways it is needed.
         *
         * The library's unmakeMove() needs the move as the library encoded it in the position
         * before the move: castling as the king moving onto its own rook, the promotion piece and
         * the en passant flag. That encoding can't be rebuilt from UCI once the move is played,
         * and the library keeps its own record private, so the board keeps the library's move.
         */
        struct PlayedMove {
            UCIMove uci;             ///< The move in UCI notation, as history() gives it.
            chess::Move libraryMove; ///< The move as the library played it, to undo it with.
        };

        /**
         * Plays @p move and records it; false, changing nothing, if it isn't legal or the
         * position doesn't change.
         */
        bool playMove(const chess::Move &move);

        /**
         * Undoes @p m, which must be the last move played; false if the position doesn't change.
         */
        bool undoMove(const chess::Move &m);

        /** Rebuilds the legal-move list and the map of targets from the current position. */
        void updateLegalMoves();

        chess::Board board; ///< The position, as the library holds it.
        /// The moves played since the starting position or the last setFen(), oldest first.
        std::vector<PlayedMove> history{};
        /// The squares each movable piece's square can move to, in the current position.
        std::unordered_map<Square, std::unordered_set<Square>> legalMoves{};
        /// Every legal move in the current position, as the chess library generates them.
        chess::Movelist legalMoveList{};
    };

    Board::Board()
        : m_impl(std::make_unique<Impl>()) {
        m_impl->updateLegalMoves();
    }

    Board::~Board() = default;
    Board::Board(Board &&other) noexcept = default;
    Board &Board::operator=(Board &&other) noexcept = default;

    bool Board::playMove(const UCIMove &move) {
        return m_impl->playMove(chess::uci::uciToMove(m_impl->board, move.value()));
    }

    FEN Board::fen() const {
        return FEN(m_impl->board.getFen());
    }

    bool Board::Impl::playMove(const chess::Move &move) {
        // The library plays whatever it is given, so check the move against the legal ones.
        if (std::ranges::find(legalMoveList, move) == legalMoveList.end()) {
            return false;
        }
        const auto prevState = board.getFen();
        // Keep an en passant target only when the other side can legally capture there.
        board.makeMove<true>(move);
        if (board.getFen() != prevState) {
            history.push_back({UCIMove(chess::uci::moveToUci(move)), move});
            updateLegalMoves();
            return true;
        }
        return false;
    }

    // [docs: load-fen]
    bool Board::setFen(const FEN &fen) {
        // The library may change the board part-way through a FEN it rejects, and it clears its
        // own undo history on every call, so keep a whole copy to restore on failure.
        const chess::Board saved = m_impl->board;
        if (!m_impl->board.setFen(fen.value())) {
            m_impl->board = saved;
            return false;
        }
        m_impl->history.clear();
        m_impl->updateLegalMoves();
        return true;
    }
    // [/docs: load-fen]

    std::unordered_set<Square> Board::legalTargetsFrom(const Square &square) const {
        if (!isEnabledSquare(square))
            return {};
        return m_impl->legalMoves.at(square);
    }

    std::vector<UCIMove> Board::legalMovesBetween(const Square &from, const Square &to) const {
        std::vector<UCIMove> moves;
        for (const auto &move : m_impl->legalMoveList) {
            if (move.from() == toLibrary(from) && move.to() == toLibrary(to)) {
                moves.emplace_back(chess::uci::moveToUci(move));
            }
        }
        return moves;
    }

    PieceType Board::pieceAt(const Square &square) const {
        return fromLibrary(m_impl->board.at(toLibrary(square)));
    }

    std::vector<UCIMove> Board::history() const {
        std::vector<UCIMove> moves;
        moves.reserve(m_impl->history.size());
        for (const auto &played : m_impl->history) {
            moves.push_back(played.uci);
        }
        return moves;
    }

    bool Board::undoLastMove() {
        if (m_impl->history.empty()) {
            return false;
        }
        if (!m_impl->undoMove(m_impl->history.back().libraryMove)) {
            return false;
        }
        m_impl->history.pop_back();
        return true;
    }

    bool Board::isEnabledSquare(const Square &square) const {
        return m_impl->legalMoves.contains(square);
    }

    std::vector<PieceData> Board::allPieces() const {
        std::vector<PieceData> pieces = {};
        for (int i = 0; i < SQUARE_COUNT; i++) {
            const auto square = chess::Square(i);
            const auto piece = m_impl->board.at(square);
            if (piece != chess::Piece::NONE) {
                pieces.push_back({fromLibrary(piece), fromLibrary(square)});
            }
        }
        return pieces;
    }

    bool Board::Impl::undoMove(const chess::Move &m) {
        const auto prevState = board.getFen();
        board.unmakeMove(m);
        if (board.getFen() != prevState) {
            updateLegalMoves();
            return true;
        }
        return false;
    }

    void Board::Impl::updateLegalMoves() {
        legalMoves.clear();
        legalMoveList.clear();
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(legalMoveList, board);
        for (const auto &move : legalMoveList) {
            legalMoves[fromLibrary(move.from())].insert(fromLibrary(move.to()));
        }
    }
} // namespace csrt::domain
