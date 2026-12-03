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
        m_persistence.save_repertoire(m_current_repertoire, true);
    }

    void RepertoireService::loadRepertoire(const QString &name) {
        m_current_repertoire = m_persistence.get_repertoire(name.toStdString());
        emit repertoireLoaded();
    }

    // DEPRECATED: changes the open repertoire without announcing it (ADR-0003).
    void RepertoireService::editHeader(domain::Header new_header) {
        if (m_current_repertoire.header.name != new_header.name) {
            qDebug() << "Cannot change header name";
            return;
        }
        m_current_repertoire.header = new_header;
        saveLoadedRepertoire();
    }

    void RepertoireService::createRepertoire(domain::Header new_rep_header) const {
        m_persistence.save_repertoire({
                                          new_rep_header,
                                          domain::PositionGraph(
                                              domain::PositionKey(domain::FEN::startingPosition()),
                                              {})
                                      },
                                      false);
    }

    void RepertoireService::onRepertoireListChanged() {
        m_repertoire_title_list.clear();
        for (const auto &rep_name: m_persistence.get_repertoire_list()) {
            m_repertoire_title_list.append(QString::fromStdString(rep_name));
        }
        emit repertoireListChanged();
    }
}
