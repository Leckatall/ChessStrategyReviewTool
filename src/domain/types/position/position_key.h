//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_POSITION_KEY_H
#define CHESSREPO_POSITION_KEY_H
#include "types/fen.h"

namespace csrt::domain {
    enum class PositionIdentityPolicy { RulesAccurate, Aggregated };

    class PositionKey
    {
    public:
        PositionKey() = default;
        PositionKey(
            const FEN &fen,
            const PositionIdentityPolicy policy = PositionIdentityPolicy::Aggregated)
            : m_fen(fen),
              m_policy(policy) {}

        [[nodiscard]] const FEN &fen() const noexcept { return m_fen; }
        [[nodiscard]] PositionIdentityPolicy policy() const noexcept { return m_policy; }

        // Equality/hash reflect the chosen policy (e.g., ignore halfmove/fullmove for Aggregated)
        bool operator==(const PositionKey &other) const noexcept;

    private:
        FEN m_fen{FEN::emptyBoard()};
        PositionIdentityPolicy m_policy{};
    };
} // namespace csrt::domain
Q_DECLARE_METATYPE(csrt::domain::PositionKey);

namespace std {
    template<>
    struct hash<csrt::domain::PositionKey>
    {
        size_t operator()(const csrt::domain::PositionKey &k) const noexcept;
    };
} // namespace std

#endif //CHESSREPO_POSITION_KEY_H
