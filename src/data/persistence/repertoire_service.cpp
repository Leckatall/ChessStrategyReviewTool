//
// Created by Lecka on 06/04/2025.
//

#include "repertoire_service.h"
#include <QDebug>


namespace csrt::data {
    void RepertoireService::initConnections() {
        connect(&m_persistence, &RepertoirePersistence::repertoireListChanged,
                this, &RepertoireService::onRepertoireListChanged);
    }

    void RepertoireService::saveLoadedRepertoire() const {
        m_persistence.saveRepertoire(m_currentRepertoire, true);
    }

    void RepertoireService::loadRepertoire(const QString &name) {
        m_currentRepertoire = m_persistence.getRepertoire(name.toStdString());
        emit repertoireLoaded();
    }

    // DEPRECATED: changes the open repertoire without announcing it (ADR-0003).
    void RepertoireService::editHeader(domain::Header newHeader) {
        if (m_currentRepertoire.header.name != newHeader.name) {
            qDebug() << "Cannot change header name";
            return;
        }
        m_currentRepertoire.header = newHeader;
        saveLoadedRepertoire();
    }

    void RepertoireService::createRepertoire(domain::Header newRepHeader) const {
        m_persistence.saveRepertoire({
                                          newRepHeader,
                                          domain::PositionGraph(
                                              domain::PositionKey(domain::FEN::startingPosition()),
                                              {})
                                      },
                                      false);
    }

    void RepertoireService::onRepertoireListChanged() {
        m_repertoireTitleList.clear();
        for (const auto &repName: m_persistence.getRepertoireList()) {
            m_repertoireTitleList.append(QString::fromStdString(repName));
        }
        emit repertoireListChanged();
    }
}
