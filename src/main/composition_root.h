//
// Created by Lecka on 02/12/2026.
//

#ifndef CHESSREPO_MAIN_COMPOSITION_ROOT_H
#define CHESSREPO_MAIN_COMPOSITION_ROOT_H

#include "board/board_vm.h"
#include "explorer/explorer_vm.h"
#include "explorer/lichess_explorer_service.h"
#include "mainwindow/file_dialogs.h"
#include "mainwindow/main_window.h"
#include "repertoire/file_repertoire_repository.h"
#include "repertoire/repertoire_file_vm.h"
#include "session/explorer_session.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "usecases/explore_position.h"
#include "usecases/manage_repertoire_file.h"
#include "usecases/play_on_board.h"

namespace csrt::root {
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
        data::FileRepertoireRepository m_repertoireFiles;

        application::Session m_session;
        application::ExplorerSession m_explorerSession;
        application::SessionRepertoire m_sessionRepertoire;
        application::ExplorePosition m_explorePosition;
        application::PlayOnBoard m_playOnBoard;
        application::ManageRepertoireFile m_manageRepertoireFile;

        presentation::ExplorerViewModel m_explorerVM;
        presentation::BoardViewModel m_boardVM;
        presentation::RepertoireFileViewModel m_repertoireFileVM;

        ui::QtFileDialogs m_fileDialogs;
        ui::MainWindow m_mainWindow;
    };
} // namespace csrt::root

#endif //CHESSREPO_MAIN_COMPOSITION_ROOT_H
