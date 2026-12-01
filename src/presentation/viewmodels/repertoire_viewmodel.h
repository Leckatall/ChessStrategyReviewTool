//
// Created by Lecka on 21/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_VIEWMODEL_H
#define CHESSREPO_REPERTOIRE_VIEWMODEL_H
#include <QObject>
#include <QString>

#include "repertoire/repertoire.h"
#include "types/collections.h"

namespace csrt::data {
    class RepertoirePersistence;
}

namespace csrt::presentation {
    class RepertoireViewModel : public QObject {
        Q_OBJECT

    public:
        explicit RepertoireViewModel(domain::RepertoireData& repertoire, QObject *parent = nullptr);

        [[nodiscard]] domain::RepertoireData getRepertoire() const { return m_repertoire; }

        [[nodiscard]] QString repertoireName() const {
            return QString::fromStdString(m_repertoire.header.name);
        }

    public slots:
        bool addNextMove(const domain::MoveData &move);

        bool removeMove(const domain::MoveData &move);

        void onPositionChanged(const domain::FEN &fen);

        void setRepertoire(const domain::RepertoireData &repertoire);

        void setFen(const domain::FEN &fen) { onPositionChanged(fen); }

    signals:
        void moveListChanged(QList<domain::MoveData> moves);

        void repertoireChanged();

        void saveRepertoire(domain::RepertoireData repertoire);

        void moveClicked(domain::UCIMove move);

    private:
        domain::RepertoireData& m_repertoire;
        domain::FEN m_currentFEN{domain::FEN::startingPosition()};
    };
}

#endif //CHESSREPO_REPERTOIRE_VIEWMODEL_H
