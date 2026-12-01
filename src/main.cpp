//
// Created by Lecka on 28/02/2025.
//

#include <QApplication>

#include "app/app.h"
#include "types/collections.h"


void declare_metatypes() {
    qRegisterMetaType<Domain::Types::FEN>("FEN");
    qRegisterMetaType<Domain::Types::UCIMove>("UCIMove");
    qRegisterMetaType<Domain::Types::PositionStats>("Domain::Types::PositionStats");
    qRegisterMetaType<Domain::Types::PositionKey>("Domain::Types::PositionKey");
    qRegisterMetaType<Domain::Types::PositionGraph>("Domain::Types::PositionGraph");
    qRegisterMetaType<Domain::Types::MoveData>("Domain::Types::MoveData");
}

int main(int argc, char *argv[]) {
    declare_metatypes();
    QApplication app(argc, argv);

    Application::App mainApp;
    mainApp.start();

    return app.exec();
}
