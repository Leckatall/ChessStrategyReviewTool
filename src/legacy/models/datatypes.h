//
// Created by Lecka on 04/04/2025.
//

#ifndef DATATYPES_H
#define DATATYPES_H
#include "chess.hpp"
#include <utility>
#include <QRegularExpression>
#include <QString>
#include <qdatetime.h>
#include <qmetatype.h>

// DEPRECATED: these types sit outside the layers (ADR-0001). Use csrt::domain types instead.
namespace csrt::models {
    // Move to presentation

    // DEPRECATED: use domain::UCIMove
    class UCIMove : public QString {
    public:
        explicit UCIMove(const QString &move = QString())
            : QString(move) {
            if (!isValid(move)) {
                throw std::invalid_argument("Invalid UCI move");
            }
        }

        [[nodiscard]] static bool isValid(const QString &move) {
            if (move.isEmpty())
                return false;
            static const QRegularExpression UCI_FORMAT("^[a-h][1-8][a-h][1-8][nbrq]?$");
            return UCI_FORMAT.match(move).hasMatch();
        }

        [[nodiscard]] QString from() const { return left(2); }
        [[nodiscard]] QString to() const { return mid(2, 2); }
        [[nodiscard]] QString promotion() const { return right(1); }
    };

    // DEPRECATED: use domain::FEN
    class FEN : public QString {
    public:
        explicit FEN(const QString &fen = QString())
            : QString(fen) {
            if (!isValid(fen)) {
                throw std::invalid_argument("Invalid FEN string");
            }
        }

        static FEN startingPosition() {
            return FEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
        }

        static FEN emptyBoard() { return FEN("8/8/8/8/8/8/8/8 w - - 0 1"); }

        [[nodiscard]] static bool isValid(const QString &fen) {
            // Basic FEN validation
            if (fen.isEmpty())
                return false;

            // Count fields
            QStringList fields = fen.split(' ');
            if (fields.size() != 6)
                return false;

            // Check piece placement field
            if (const QStringList ranks = fields[0].split('/'); ranks.size() != 8)
                return false;

            // More validation could be added...
            return true;
        }
    };

    struct OpeningPosition {
        FEN position;
        UCIMove recommendedMove; // The move we want to play from this FEN
        QMap<UCIMove, FEN> responses;
        // A mapping of the UCIMoves our opponent could make
        // (after we play the recommended move) to the resulting FEN
        int wins{0};
        int draws{0};
        int losses{0};
        int timesPlayed{0};
        QString comment;
        QDateTime lastPlayed;
        QDateTime createdAt{QDateTime::currentDateTime()};

        explicit OpeningPosition(FEN pos = FEN::startingPosition())
            : position(std::move(pos)) {}

        bool operator==(const OpeningPosition &other) const {
            if (this->position != other.position) {
                return false;
            }
            if (this->recommendedMove != other.recommendedMove) {
                return false;
            }
            if (this->responses != other.responses) {
                return false;
            }
            return true;
        }
    };

    struct Repertoire {
        QString name;
        bool forWhite{true};
        QString description;
        QString author;
        QDateTime createdAt;

        QMap<FEN, OpeningPosition> positions{};

        Repertoire(QString name, const bool forWhite, QString description = "", QString author = "")
            : name(std::move(name)),
              forWhite(forWhite),
              description(std::move(description)),
              author(std::move(author)),
              createdAt(QDateTime::currentDateTime()) {}

        Repertoire()
            : name("") {}

        [[nodiscard]] bool isEmpty() const { return name == ""; }

        void addMove(
            const FEN &fromPosition,
            const UCIMove &move,
            const FEN &toPosition,
            const QString &comment = QString()) {
            // Update or create the 'from' position
            auto &pos = positions[fromPosition];
            pos.position = fromPosition;
            pos.recommendedMove = move;
            pos.responses[move] = toPosition;
            if (!comment.isEmpty()) {
                pos.comment = comment;
            }

            // Ensure the 'to' position exists in our repertoire
            if (!positions.contains(toPosition)) {
                positions[toPosition] = OpeningPosition(toPosition);
            }
        }

        [[nodiscard]] bool hasPosition(const FEN &fen) const { return positions.contains(fen); }

        [[nodiscard]] QString recommendedMove(const FEN &position) const {
            auto it = positions.find(position);
            if (it != positions.end()) {
                return it->recommendedMove;
            }
            return {};
        }
        [[nodiscard]] bool operator==(const Repertoire &other) const {
            if (this->name != other.name) {
                return false;
            }
            if (this->forWhite != other.forWhite) {
                return false;
            }
            if (this->description != other.description) {
                return false;
            }
            if (this->author != other.author) {
                return false;
            }
            if (this->createdAt != other.createdAt) {
                return false;
            }
            if (this->positions != other.positions) {
                return false;
            }
            return true;
        }
    };

    struct Opening {
        QString eco;
        QString name;

        Opening(QString ecoStr, QString nameStr)
            : eco(std::move(ecoStr)),
              name(std::move(nameStr)) {}

        Opening() = default;

        explicit operator bool() const { return !(eco.isEmpty() and name.isEmpty()); }
    };
    // DEPRECATED: use domain::PositionStats
    struct PositionData {
        std::int64_t games{};
        std::int64_t whiteWins{};
        std::int64_t draws{};
        std::int64_t blackWins{};
        Opening opening;

        PositionData(
            const std::int64_t g,
            const std::int64_t w,
            const std::int64_t d,
            const std::int64_t b,
            Opening o = {})
            : games(g),
              whiteWins(w),
              draws(d),
              blackWins(b),
              opening(std::move(o)) {}

        PositionData() = default;

        // helper methods
        [[nodiscard]] double whiteWr() const {
            return games > 0 ? static_cast<double>(whiteWins) / static_cast<double>(games) : 0.0;
        }

        [[nodiscard]] double blackWr() const {
            return games > 0 ? static_cast<double>(blackWins) / static_cast<double>(games) : 0.0;
        }

        [[nodiscard]] double drawRate() const {
            return games > 0 ? static_cast<double>(draws) / static_cast<double>(games) : 0.0;
        }

        // [[nodiscard]] QString toToolTip() const {
        //     return QString("Total games: %1\nWhite wins: %2 (%3)\n"
        //                    "Draws: %4 (%5)\nBlack wins: %6 (%7)")
        //             .arg(games)
        //
        //             .arg(white_wins)
        //             .arg(formatPercentage(white_wr()))
        //
        //             .arg(draws)
        //             .arg(formatPercentage(draw_rate()))
        //
        //             .arg(black_wins)
        //             .arg(formatPercentage(black_wr()));
        // }
    };
    // DEPRECATED: Just use domain::UCIMove and generate san in presenter
    struct Move {
        UCIMove uci;
        QString san;

        Move(const QString &uciStr, const QString &sanStr)
            : uci(uciStr),
              san(sanStr) {}
    };
    // DEPRECATED: Use domain::PositionStats of resulting position
    struct MoveData {
        Move move;
        PositionData positionData;

        MoveData(Move moveStruct, PositionData position)
            : move(std::move(moveStruct)),
              positionData(std::move(position)) {}
    };
} // namespace csrt::models

Q_DECLARE_METATYPE(csrt::models::UCIMove);

Q_DECLARE_METATYPE(csrt::models::Move);

Q_DECLARE_METATYPE(csrt::models::MoveData);

Q_DECLARE_METATYPE(csrt::models::PositionData);

#endif //DATATYPES_H
