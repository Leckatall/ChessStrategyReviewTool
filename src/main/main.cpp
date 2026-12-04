//
// Created by Lecka on 28/02/2025.
//

#include <QApplication>

#include "composition_root.h"

int main(int argc, char *argv[])
{
    csrt::root::registerMetatypes();
    QApplication app(argc, argv);

    csrt::root::CompositionRoot root;
    root.mainWindow().show();

    return app.exec();
}
