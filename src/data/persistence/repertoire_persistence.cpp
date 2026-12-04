//
// Created by Lecka on 19/09/2025.
//

#include "repertoire_persistence.h"

#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <qfilesystemwatcher.h>

#include "qjson_parser.h"

namespace csrt::data {
    RepertoirePersistence::RepertoirePersistence(const std::string &repoDir, QObject *parent)
        : QObject(parent),
          m_directory(repoDir) {
        updateRepertoireList();

        // Monitors the repertoire directory for any changes
        m_watcher.addPath(m_directory.data());
        connect(
            &m_watcher,
            &QFileSystemWatcher::directoryChanged,
            this,
            &RepertoirePersistence::onDirectoryChanged);
    }

    // DEPRECATED: changes a stored repertoire without announcing it (ADR-0003).
    bool RepertoirePersistence::saveRepertoire(
        const domain::RepertoireData &repertoire,
        const bool overwrite) {
        QFile file(m_directory.data() + QString::fromStdString(repertoire.header.name) + ".rep");
        if (overwrite && file.exists()) {
            qDebug() << "Repertoire already exists";
            return false;
        }
        if (!file.open(QIODevice::WriteOnly)) {
            qDebug() << "Could not open file for writing: " << file.errorString();
            //emit error(QString("Could not open file for writing: %1").arg(file.errorString()));
            return false;
        }
        QDataStream stream(&file);
        stream << repertoire;
        // if ( file.write(doc.toJson()) == -1) {
        //     qDebug() << "Failed to write data: " << file.errorString();
        //     //emit error(QString("Failed to write data: %1").arg(file.errorString()));
        //     return false;
        // }

        m_cachedRepertoires[repertoire.header.name] = repertoire;
        //emit repertoireChanged(repertoire.name);
        return true;
    }

    domain::RepertoireData RepertoirePersistence::repertoire(const std::string &name) {
        QFile file(
            m_directory.data() + QString::fromStdString(name) + m_repertoireFileExtension.data());
        if (m_cachedRepertoires.contains(name)) {
            return m_cachedRepertoires[name];
        }
        if (!file.open(QIODevice::ReadOnly)) {
            qDebug() << "Could not open file for writing: " << file.errorString();
            //emit error(QString("Could not open file for writing: %1").arg(file.errorString()));
            return {};
        }
        QDataStream stream(&file);
        domain::RepertoireData repertoire;
        stream >> repertoire;
        return repertoire;
    }

    void RepertoirePersistence::updateRepertoireList() {
        m_repertoireList.clear();
        QStringList repertoireList = QDir(m_directory.data())
                                         .entryList({"*" + m_repertoireFileExtension}, QDir::Files)
                                         .replaceInStrings(m_repertoireFileExtension.data(), "");
        m_repertoireList.reserve(repertoireList.size());
        for (const auto repertoire : repertoireList) {
            m_repertoireList.push_back(repertoire.toStdString());
        }
    }
    void RepertoirePersistence::onDirectoryChanged() {
        updateRepertoireList();
        m_cachedRepertoires.clear();
        qDebug() << "Repertoire directory modified. repertoire cache cleared";
        emit repertoireListChanged();
    }

} // namespace csrt::data
