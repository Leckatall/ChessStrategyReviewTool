//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_PRIMITIVES_H
#define CHESSREPO_PRIMITIVES_H
#include <qmetatype.h>

#include "chess.hpp"

namespace csrt::domain {
    struct Square {
        int m_id = 64; // NULL SQUARE

        int rank() const {return (m_id / 8) + 1;}

        int file() const {return (m_id % 8) + 1;}

        Square() = default;

        Square(const int file, const int rank): m_id(((rank - 1) * 8) + (file - 1)) {
        }

        Square(const chess::Square square) { m_id = square.index();}

        explicit Square(const int id): m_id(id) {
        }
        bool operator==(const Square &other) const {
            return m_id == other.m_id;
        }
        bool operator<(const Square &other) const {
            return m_id < other.m_id;
        }

        operator bool() const {
            return m_id != 0;
        }
        operator std::string() const { return static_cast<char>('a' + (file() - 1)) + std::to_string(rank());}

        chess::Square toChessLib() const {return chess::Square(chess::File(file() - 1), chess::Rank(rank() - 1));}
    };
    struct Move {
        Square from;
        Square to;
        Move() = default;
        Move(const Square &from, const Square &to): from(from), to(to) {
        }
        chess::Move toChessLib() const { return chess::Move::make(from.toChessLib(), to.toChessLib());}
        // UCIMove toUCI() const {
        //     // Warning doesn't handle promotions just using for testing
        //     return UCIMove(std::string(from) + std::string(to));
        // }
    };
}
namespace std {
    template<> struct hash<csrt::domain::Square> {
        size_t operator()(const csrt::domain::Square &k) const noexcept {
            return hash<int>{}(k.file()) ^ hash<int>{}(k.rank());
        }
    };
    template<> struct hash<csrt::domain::Move> {
        size_t operator()(const csrt::domain::Move &k) const noexcept {
            return hash<csrt::domain::Square>{}(k.from) ^ hash<csrt::domain::Square>{}(k.to);
        }
    };

}
Q_DECLARE_METATYPE(csrt::domain::Square)
Q_DECLARE_METATYPE(csrt::domain::Move)

#endif //CHESSREPO_PRIMITIVES_H