//
// Created by Lecka on 17/09/2025.
//

#include "position_key.h"

namespace csrt::domain {
    bool PositionKey::operator==(const PositionKey &other) const noexcept {
        if (m_policy != other.m_policy)
            return false;
        if (m_policy == PositionIdentityPolicy::RulesAccurate)
            return m_fen == other.m_fen;
        return m_fen.aggregatedKey() == other.m_fen.aggregatedKey();
    }
} // namespace csrt::domain

std::size_t std::hash<csrt::domain::PositionKey>::operator()(
    const csrt::domain::PositionKey &k) const noexcept {
    const size_t policyHash = hash<int>{}(static_cast<int>(k.policy()));
    size_t fenHash;

    switch (k.policy()) {
    case csrt::domain::PositionIdentityPolicy::RulesAccurate:
        fenHash = hash<string>{}(k.fen());
        break;

    case csrt::domain::PositionIdentityPolicy::Aggregated:
        fenHash = hash<string>{}(k.fen().aggregatedKey());
        break;
    }

    // Combine hashes
    return policyHash ^ (fenHash << 1);
}
