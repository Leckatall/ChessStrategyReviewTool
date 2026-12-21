/**
 * @file
 * The view model behind the opening explorer's table and position summary.
 */

#ifndef CHESSREPO_EXPLORER_VM_H
#define CHESSREPO_EXPLORER_VM_H
#include <QObject>
#include <QString>

#include "explorer/position_moves.h"
#include "explorer_table_model.h"
#include "usecases/explore_position.h"

namespace csrt::presentation {
    /**
     * Presents the opening explorer's statistics: a table of the moves played from a position and
     * a summary of its results. Both show the last statistics reported, which belong to an earlier
     * position while the current one's are pending or after they failed. Clicking a move's row
     * tries to play that move.
     */
    class ExplorerViewModel : public QObject {
        Q_OBJECT

        /** The table of moves from the last reported position, the same model throughout. */
        Q_PROPERTY(ExplorerTableModel *tableModel READ tableModel CONSTANT)
        /** The last reported position's game count and results, one per line. */
        Q_PROPERTY(QString positionSummary READ positionSummary NOTIFY positionSummaryChanged)

    public:
        /**
         * Shows the statistics @p explorePosition reports from now on, and at once the current
         * position's statistics if they are already stored.
         *
         * @param explorePosition The use case that reports statistics and plays moves. It must
         * outlive this object.
         * @param parent The Qt parent, or none.
         */
        explicit ExplorerViewModel(
            application::ExplorePosition &explorePosition,
            QObject *parent = nullptr);

        /** The table of moves from the last reported position. */
        ExplorerTableModel *tableModel() { return &m_tableModel; }

        /**
         * The last reported position's game count and results, one per line, or a placeholder
         * until the first statistics arrive.
         */
        [[nodiscard]] const QString &positionSummary() const { return m_positionSummary; }

    public slots:
        /** Tries to play the move in @p index's row, if the index names a move. */
        void indexClicked(const QModelIndex &index);

    signals:
        /** The position summary's text changed. */
        void positionSummaryChanged();

    private slots:
        // Connected to the explore-position use case
        void onExplored(const csrt::domain::PositionMoves &position);

    private:
        void initConnections();

        void updatePositionSummary(const domain::PositionStats &position);

        application::ExplorePosition &m_explorePosition;
        ExplorerTableModel m_tableModel;

        QString m_positionSummary = "Position summary will appear here.";
    };
}; // namespace csrt::presentation

#endif //CHESSREPO_EXPLORER_VM_H
