#include "position_key.h"

namespace csrt::domain {
    namespace {
        /// The number of FEN fields a key keeps: placement, side to move, castling, en passant.
        constexpr int KEPT_FIELDS = 4;
    } // namespace

    PositionKey::PositionKey(const FEN &fen) {
        // A valid FEN separates its fields with single spaces, so the key ends at the fourth.
        const std::string &text = fen.value();
        std::size_t end = 0;
        for (int field = 0; field < KEPT_FIELDS; ++field) {
            end = text.find(' ', end + (field == 0 ? 0 : 1));
        }
        m_value = text.substr(0, end);
    }
} // namespace csrt::domain
