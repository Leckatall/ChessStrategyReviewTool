//
// Created by Lecka on 28/02/2025.
//

#include <QApplication>

#include "app/app.h"
#include "types/collections.h"


void declare_metatypes() {
    qRegisterMetaType<csrt::domain::FEN>("FEN");
    qRegisterMetaType<csrt::domain::UCIMove>("UCIMove");
    qRegisterMetaType<csrt::domain::PositionStats>("csrt::domain::PositionStats");
    qRegisterMetaType<csrt::domain::PositionKey>("csrt::domain::PositionKey");
    qRegisterMetaType<csrt::domain::PositionGraph>("csrt::domain::PositionGraph");
    qRegisterMetaType<csrt::domain::MoveData>("csrt::domain::MoveData");
}

int main(int argc, char *argv[]) {
    declare_metatypes();
    QApplication app(argc, argv);

    csrt::application::App mainApp;
    mainApp.start();

    return app.exec();
}
