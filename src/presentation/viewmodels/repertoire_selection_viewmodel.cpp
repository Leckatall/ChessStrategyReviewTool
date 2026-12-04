//
// Created by Lecka on 24/09/2025.
//

#include "repertoire_selection_viewmodel.h"
#include <QDebug>

namespace csrt::presentation {
    RepertoireSelectionViewmodel::RepertoireSelectionViewmodel(
        data::RepertoireService &persistence,
        QObject *parent)
        : QObject(parent),
          m_service(persistence) {
        initConnections();
    }

    void RepertoireSelectionViewmodel::initConnections() {}

    QStringList RepertoireSelectionViewmodel::repertoireList() const {
        return m_service.repertoireList();
    }

    domain::RepertoireData RepertoireSelectionViewmodel::repertoireData() {
        auto *rep = m_service.repertoire();
        if (rep == nullptr) {
            qDebug() << "No repertoire loaded";
            return {};
        }
        return *m_service.repertoire();
    }

    bool RepertoireSelectionViewmodel::deleteRepertoire(const QString &repName) const {
        qDebug() << "Not implemented: RepertoireSelectionViewmodel::deleteRepertoire";
        return false;
    }

    void RepertoireSelectionViewmodel::saveRepertoire() const {
        m_service.saveLoadedRepertoire();
    }

    void RepertoireSelectionViewmodel::editRepertoireHeader(const domain::Header &newHeader) const {
        m_service.editHeader(newHeader);
    }

    void RepertoireSelectionViewmodel::createNewRepertoire(const domain::Header &newHeader) const {
        m_service.createRepertoire(newHeader);
    }
} // namespace csrt::presentation
