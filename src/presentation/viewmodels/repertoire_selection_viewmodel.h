//
// Created by Lecka on 24/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_SELECTION_VIEWMODEL_H
#define CHESSREPO_REPERTOIRE_SELECTION_VIEWMODEL_H
#include <QObject>

// DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
#include "persistence/repertoire_persistence.h"
// DEPRECATED: uses a concrete data-layer class; presentation must not depend on data (ADR-0001).
#include "persistence/repertoire_service.h"

namespace csrt::presentation {
    class RepertoireSelectionViewmodel : public QObject {
        Q_OBJECT

    public:
        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data
        // (ADR-0001).
        explicit RepertoireSelectionViewmodel(
            data::RepertoireService &persistence,
            QObject *parent = nullptr);

    public slots:
        [[nodiscard]] QStringList repertoireList() const;

        [[nodiscard]] domain::RepertoireData repertoireData();

        void selectRepertoire(const QString &repName) const {
            m_service.saveLoadedRepertoire();
            m_service.loadRepertoire(repName);
        }

        [[nodiscard]] QString selectedRepertoireName() const {
            return m_service.repertoire()->header.name.data();
        }

        [[nodiscard]] bool deleteRepertoire(const QString &repName) const;

        void saveRepertoire() const;
        void editRepertoireHeader(const domain::Header &newHeader) const;
        void createNewRepertoire(const domain::Header &newHeader) const;

    private:
        void initConnections();

        // DEPRECATED: uses a concrete data-layer class; presentation must not depend on data
        // (ADR-0001).
        data::RepertoireService &m_service;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_REPERTOIRE_SELECTION_VIEWMODEL_H
