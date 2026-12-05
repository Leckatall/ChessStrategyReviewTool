//
// Created by Lecka on 04/12/2026.
//

#ifndef CHESSREPO_FAKE_OPENING_EXPLORER_H
#define CHESSREPO_FAKE_OPENING_EXPLORER_H
#include <optional>
#include <vector>
#include <QString>

#include "ports/opening_explorer.h"
#include "types/position/position_moves.h"

namespace csrt::test {
    // An in-memory opening explorer. It records each request and answers only when a test tells
    // it to, unless immediateReply is set.
    class FakeOpeningExplorer : public application::OpeningExplorer {
        Q_OBJECT

    public:
        explicit FakeOpeningExplorer(QObject *parent = nullptr)
            : OpeningExplorer(parent) {}

        void explore(const domain::FEN &fen) override {
            requests.push_back(fen);
            if (immediateReply) {
                emit explored(*immediateReply);
            }
        }

        void reply(const domain::PositionMoves &position) { emit explored(position); }

        void fail(const domain::FEN &fen, const QString &message) { emit failed(fen, message); }

        std::vector<domain::FEN> requests;
        // When set, explore() answers with it before returning,
        // the way an adapter answers from its cache.
        std::optional<domain::PositionMoves> immediateReply;
    };
} // namespace csrt::test

#endif //CHESSREPO_FAKE_OPENING_EXPLORER_H
