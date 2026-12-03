//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_IEXPLORER_SERVICE_H
#define CHESSREPO_IEXPLORER_SERVICE_H
#include <functional>
#include <optional>
#include <string>

namespace csrt::domain {
    class UCIMove;
    struct PositionStats;
    class FEN;
}

namespace csrt::domain {
    // DEPRECATED: unused. View models call data::LichessExplorerService directly instead of going through a port
    // (ADR-0001 debt).
    struct IExplorerService {
        virtual ~IExplorerService() = default;

        virtual void fetchOpeningData(const FEN& fen,
                                      std::optional<UCIMove> play,
                                      std::function<void(const PositionStats&,
                                                         const std::vector<PositionStats>&)> onSuccess,
                                      std::function<void(std::string)> onError) = 0;

    };

}

#endif //CHESSREPO_IEXPLORER_SERVICE_H