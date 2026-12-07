//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_UCI_MOVE_H
#define CHESSREPO_UCI_MOVE_H
#include <stdexcept>
#include <string>

namespace csrt::domain {
    class UCIMove : public std::string {
    public:
        UCIMove() = default;
        UCIMove(const std::string &move)
            : std::string(move) {
            if (!isValid(move)) {
                throw std::invalid_argument("Invalid UCI move: " + move);
            }
        }

        [[nodiscard]] static bool isValid(const std::string &move);

        [[nodiscard]] std::string from() const;

        [[nodiscard]] std::string to() const;

        [[nodiscard]] char promotion() const;
    };
} // namespace csrt::domain

namespace std {
    template<>
    struct hash<csrt::domain::UCIMove> {
        size_t operator()(const csrt::domain::UCIMove &uci) const noexcept;
    };
} // namespace std

#endif //CHESSREPO_UCI_MOVE_H