//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_PERSISTENCE_H
#define CHESSREPO_REPERTOIRE_PERSISTENCE_H
#include <qfilesystemwatcher.h>
#include <QIODevice>
#include <QObject>

#include "qt_serialization.h"
#include "repertoire/repertoire.h"
#include "types/position/position_graph.h"

class QFile;

namespace csrt::data {
    // DEPRECATED: implements no app-layer port, so presentation depends on this class (ADR-0001 debt).
    class RepertoirePersistence : public QObject {
        Q_OBJECT

    public:

        explicit RepertoirePersistence(const std::string &repo_dir, QObject *parent = nullptr);

        explicit RepertoirePersistence(QObject *parent = nullptr): RepertoirePersistence("../../../persistence/", parent) {}

        // DEPRECATED: changes the repertoire list without announcing it (ADR-0003).
        void updateRepertoireList();

        [[nodiscard]] std::vector<std::string> get_repertoire_list() const { return m_repertoire_list; }

        bool save_repertoire(const domain::RepertoireData &repertoire, bool overwrite = false);

        domain::RepertoireData get_repertoire(const std::string &name);

        // DEPRECATED: replaces the repertoire list without announcing it (ADR-0003).
        void setRepertoireDir(const std::string &dir) { m_directory = dir; updateRepertoireList(); }

    public slots:
        void onDirectoryChanged();

    signals:
        void repertoireListChanged();

    private:
        std::string m_directory;
        std::string_view REPERTOIRE_FILE_EXTENSION = ".rep";

        QFileSystemWatcher m_watcher;

        std::unordered_map<std::string, domain::RepertoireData> m_cached_repertoires;
        std::vector<std::string> m_repertoire_list;
    };
}


#endif //CHESSREPO_REPERTOIRE_PERSISTENCE_H
