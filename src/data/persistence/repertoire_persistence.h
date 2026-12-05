//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_PERSISTENCE_H
#define CHESSREPO_REPERTOIRE_PERSISTENCE_H
#include <QIODevice>
#include <QObject>
#include <qfilesystemwatcher.h>

#include "qt_serialization.h"
#include "repertoire/repertoire.h"
#include "types/position/position_graph.h"

class QFile;

namespace csrt::data {
    // DEPRECATED: implements no app-layer port, so presentation depends on this class
    // (ADR-0001 debt).
    class RepertoirePersistence : public QObject {
        Q_OBJECT

    public:
        explicit RepertoirePersistence(const std::string &repoDir, QObject *parent = nullptr);

        explicit RepertoirePersistence(QObject *parent = nullptr)
            : RepertoirePersistence("../../../persistence/", parent) {}

        // DEPRECATED: changes the repertoire list without announcing it (ADR-0003).
        void updateRepertoireList();

        [[nodiscard]] std::vector<std::string> repertoireList() const { return m_repertoireList; }

        bool saveRepertoire(const domain::RepertoireData &repertoire, bool overwrite = false);

        domain::RepertoireData repertoire(const std::string &name);

        // DEPRECATED: replaces the repertoire list without announcing it (ADR-0003).
        void setRepertoireDir(const std::string &dir) {
            m_directory = dir;
            updateRepertoireList();
        }

    public slots:
        void onDirectoryChanged();

    signals:
        void repertoireListChanged();

    private:
        std::string m_directory;
        std::string_view m_repertoireFileExtension = ".rep";

        QFileSystemWatcher m_watcher;

        std::unordered_map<std::string, domain::RepertoireData> m_cachedRepertoires;
        std::vector<std::string> m_repertoireList;
    };
} // namespace csrt::data

#endif //CHESSREPO_REPERTOIRE_PERSISTENCE_H
