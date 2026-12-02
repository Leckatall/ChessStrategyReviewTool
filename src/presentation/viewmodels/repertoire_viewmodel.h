//
// Created by Lecka on 21/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_VIEWMODEL_H
#define CHESSREPO_REPERTOIRE_VIEWMODEL_H
#include <QObject>
#include <QString>

#include "repertoire/repertoire.h"
#include "session/session.h"
#include "types/collections.h"

namespace csrt::data {
    class RepertoirePersistence;
}

namespace csrt::presentation {
    class RepertoireViewModel : public QObject {
        Q_OBJECT

    public:
        explicit RepertoireViewModel(domain::RepertoireData& repertoire, application::Session &session,
                                     QObject *parent = nullptr);

        [[nodiscard]] domain::RepertoireData getRepertoire() const { return m_repertoire; }

        [[nodiscard]] QString repertoireName() const {
            return QString::fromStdString(m_repertoire.header.name);
        }

    public slots:
        bool addNextMove(const domain::MoveData &move);

        bool removeMove(const domain::MoveData &move);

        void setRepertoire(const domain::RepertoireData &repertoire);

    signals:
        void moveListChanged(QList<domain::MoveData> moves);

        void repertoireChanged();

        void saveRepertoire(domain::RepertoireData repertoire);

    private slots:
        // Connected to the session; lists the repertoire's moves from the session's current position.
        void refreshMoveList();

    private:
        domain::RepertoireData& m_repertoire;
        application::Session &m_session;
    };
}

#endif //CHESSREPO_REPERTOIRE_VIEWMODEL_H
