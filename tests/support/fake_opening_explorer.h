/**
 * @file
 * An in-memory application::OpeningExplorer for tests, answering when the test says.
 */

#ifndef CHESSREPO_FAKE_OPENING_EXPLORER_H
#define CHESSREPO_FAKE_OPENING_EXPLORER_H
#include <optional>
#include <vector>
#include <QString>

#include "ports/opening_explorer.h"
#include "types/position/position_moves.h"

namespace csrt::test {
    /**
     * An in-memory opening explorer. It records each request and answers only when a test tells
     * it to, unless immediateReply is set.
     */
    class FakeOpeningExplorer : public application::OpeningExplorer {
        Q_OBJECT

    public:
        /** Creates the fake with no requests and no immediate reply, owned by @p parent if any. */
        explicit FakeOpeningExplorer(QObject *parent = nullptr)
            : OpeningExplorer(parent) {}

        /**
         * Appends @p fen to requests. If immediateReply is set, emits explored() with it before
         * returning, whatever @p fen is; otherwise emits nothing.
         */
        void explore(const domain::FEN &fen) override {
            requests.push_back(fen);
            if (immediateReply) {
                emit explored(*immediateReply);
            }
        }

        /** Emits explored() with @p position, whether or not it was requested. */
        void reply(const domain::PositionMoves &position) { emit explored(position); }

        /**
         * Emits failed(), whether or not @p fen was requested.
         *
         * @param fen The position whose request fails.
         * @param message The error message the signal carries.
         */
        void fail(const domain::FEN &fen, const QString &message) { emit failed(fen, message); }

        /// Every FEN passed to explore(), oldest first. Tests may read and clear it.
        std::vector<domain::FEN> requests;
        /// When set, explore() answers with it before returning, the way an adapter answers from
        /// its cache.
        std::optional<domain::PositionMoves> immediateReply;
    };
} // namespace csrt::test

#endif //CHESSREPO_FAKE_OPENING_EXPLORER_H
