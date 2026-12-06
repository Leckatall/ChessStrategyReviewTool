//
// Created by Lecka on 02/12/2026.
//

#ifndef CHESSREPO_MAIN_COMPOSITION_ROOT_H
#define CHESSREPO_MAIN_COMPOSITION_ROOT_H

#include "explorer/lichess_explorer_service.h"
#include "mainwindow/main_window.h"
#include "persistence/repertoire_persistence.h"
#include "repertoire/repertoire.h"
#include "session/session.h"
#include "usecases/explore_position.h"
#include "usecases/play_on_board.h"
#include "viewmodels/board_viewmodel.h"
#include "viewmodels/explorer_viewmodel.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace csrt::root {
    // Registers the metatypes that cross queued connections. Call once per process, before
    // constructing a CompositionRoot.
    void registerMetatypes();

    // Constructs CSRT's object graph and hands each object its collaborators (ADR-0002).
    // It defines no behaviour.
    class CompositionRoot {
    public:
        CompositionRoot();
        CompositionRoot(const CompositionRoot &) = delete;
        CompositionRoot &operator=(const CompositionRoot &) = delete;

        [[nodiscard]] ui::MainWindow &mainWindow() { return m_mainWindow; }

    private:
        // Declared from the outside of the system inwards. Members are destroyed in reverse order,
        // so every object outlives everything that refers to it. None is given a Qt parent.
        data::LichessExplorerService m_lichessApi;
        data::RepertoirePersistence m_repertoirePersistence;
        // DEPRECATED: the open repertoire is a bare value,
        // with no owning class to change and announce it (ADR-0003).
        domain::RepertoireData m_repertoire;

        application::Session m_session;
        application::ExplorePosition m_explorePosition;
        application::PlayOnBoard m_playOnBoard;

        presentation::ExplorerViewModel m_explorerVM;
        presentation::RepertoireViewModel m_repertoireVM;
        presentation::BoardViewModel m_boardVM;

        ui::MainWindow m_mainWindow;
    };
} // namespace csrt::root

#endif //CHESSREPO_MAIN_COMPOSITION_ROOT_H
