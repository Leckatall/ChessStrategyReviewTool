/**
 * @file
 * FEN validation and field access.
 */

#include "fen.h"
#include <regex>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace csrt::domain {
    FEN::FEN(std::string fen) {
        if (!isValid(fen)) {
            throw std::invalid_argument("Invalid FEN string");
        }
        m_value = std::move(fen);
    }

    bool FEN::isValid(const std::string &fen) {
        // Piece placement, then side to move, castling rights, en passant square and the clocks.
        static const std::regex FEN_REGEX(
            R"(^([rnbqkpRNBQKP1-8]{1,8}/){7}[rnbqkpRNBQKP1-8]{1,8})"
            R"( [wb] (K?Q?k?q?|-) ([a-h][36]|-) \d+ \d+$)");
        return std::regex_match(fen, FEN_REGEX);
    }

    FEN FEN::startingPosition() {
        return FEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    }

    FEN FEN::emptyBoard() {
        return FEN("8/8/8/8/8/8/8/8 w - - 0 1");
    }

    std::vector<std::string> FEN::components() const {
        std::vector<std::string> parts;
        std::istringstream iss(m_value);
        std::string part;
        while (iss >> part) {
            parts.push_back(part);
        }
        return parts;
    }

    std::string FEN::boardState() const {
        return components()[0];
    }

    std::string FEN::activeColor() const {
        return components()[1];
    }

    std::string FEN::castlingRights() const {
        return components()[2];
    }

    std::string FEN::enPassantTarget() const {
        return components()[3];
    }

    int FEN::halfmoveClock() const {
        return std::stoi(components()[4]);
    }

    int FEN::fullmoveNumber() const {
        return std::stoi(components()[5]);
    }
} // namespace csrt::domain
