/**
 * @file
 * Tests for the Qt resources compiled into the ui layer.
 */

#ifndef CHESSREPO_TEST_RESOURCES_H
#define CHESSREPO_TEST_RESOURCES_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of the Qt resources the ui layer compiles in, such as the chess piece SVGs. */
    class TestResources : public QObject {
        Q_OBJECT
    private slots:
        void listResources();
        void testResourceExists();

    private:
        // QMainWindow m_window;
        // QSvgRenderer m_renderer;
        // QGraphicsWidget *m_graphicsWidget;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_RESOURCES_H
