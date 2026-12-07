/**
 * @file
 * Tests for the Qt resources compiled into the ui layer.
 */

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

    /** Prints the path of every resource to the debug output. Checks nothing. */
    void TestResources::listResources() {
        const QString &path = ":/";
        QDirIterator it(path, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            qDebug() << it.next();
        }
    }
    /** The white king's SVG exists at `:/chess/w_king.svg`. */
    void TestResources::testResourceExists() {
        QFile file(":/chess/w_king.svg");
        QVERIFY2(file.exists(), "resource file does not exist");
    }
} // namespace csrt::test

QTEST_GUILESS_MAIN(csrt::test::TestResources)
#include "test_resources.moc"
