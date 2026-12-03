//
// Created by Lecka on 06/04/2025.
//

#ifndef OPENINGSERVICE_H
#define OPENINGSERVICE_H

#include <QObject>
#include <qtmetamacros.h>

#include "repertoire_persistence.h"

namespace csrt::data {
    // DEPRECATED: a use case that lives in data; it belongs in app (ADR-0001 debt).
    class RepertoireService : public QObject {
        Q_OBJECT

    public:
        explicit RepertoireService(RepertoirePersistence &persistence, QObject *parent = nullptr)
            : QObject(parent),
              m_persistence(persistence) {
            initConnections();
        }

        [[nodiscard]] QStringList getRepertoireList() { return m_repertoire_title_list; }

        // DEPRECATED: lets callers change the open repertoire without the owner announcing it (ADR-0003).
        domain::RepertoireData *getRepertoire() { return &m_current_repertoire; }

    public slots:
        void saveLoadedRepertoire() const;

        void loadRepertoire(const QString &name);

        void editHeader(domain::Header new_header);

        void createRepertoire(domain::Header new_rep_header) const;


        void onRepertoireListChanged();

    signals:
        void repertoireListChanged();

        void repertoireLoaded();

    private:
        void initConnections();

        RepertoirePersistence &m_persistence;
        // DEPRECATED: a second holder of the open repertoire, beside CompositionRoot::m_repertoire (ADR-0003).
        domain::RepertoireData m_current_repertoire;

        QStringList m_repertoire_title_list;
    };
}


#endif //OPENINGSERVICE_H
