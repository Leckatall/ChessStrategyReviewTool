//
// Created by Lecka on 09/03/2025.
//

#ifndef EXPLORERTBLVIEW_H
#define EXPLORERTBLVIEW_H
#include <QTableView>
#include <qtmetamacros.h>

// DEPRECATED: includes the legacy csrt::models header, which sits outside the layers (ADR-0001 debt).
#include "models/datatypes.h"

namespace csrt::ui {
    class ExplorerTblView : public QTableView
    {
        Q_OBJECT
    public:
        explicit ExplorerTblView(QWidget *parent = nullptr);

        void initUI();
        //
        // protected:
        //     void mousePressEvent(QMouseEvent *event) override;
        //
        //     void mouseDoubleClickEvent(QMouseEvent *event) override {}
        //
        //     void mouseReleaseEvent(QMouseEvent *event) override {}
        //
        //     // void paintEvent(QPaintEvent *event) override;
    };
} // namespace csrt::ui

#endif //EXPLORERTBLVIEW_H
