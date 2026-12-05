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

// DEPRECATED: unused declaration of a data-layer class in presentation (ADR-0001).
namespace csrt::data {
    class RepertoirePersistence;
}

namespace csrt::presentation {
    class RepertoireViewModel : public QObject {
        Q_OBJECT

    public:
        // DEPRECATED: changes the open repertoire through a reference instead of through an owner
        // that announces it (ADR-0003).
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases
        // (ADR-0005).
        explicit RepertoireViewModel(
            domain::RepertoireData &repertoire,
            application::Session &session,
            QObject *parent = nullptr);

        [[nodiscard]] domain::RepertoireData repertoire() const { return m_repertoire; }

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
        // Connected to the session;
        // lists the repertoire's moves from the session's current position.
        void refreshMoveList();

    private:
        // DEPRECATED: changes the open repertoire through a reference instead of through an owner
        // that announces it (ADR-0003).
        domain::RepertoireData &m_repertoire;
        // DEPRECATED: uses Session directly; presentation must reach app only through use cases
        // (ADR-0005).
        application::Session &m_session;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_REPERTOIRE_VIEWMODEL_H
