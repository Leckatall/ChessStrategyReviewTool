#include "session_repertoire.h"

namespace csrt::application {
    SessionRepertoire::SessionRepertoire(RepertoireRepository &repository, QObject *parent)
        : QObject(parent),
          m_repository(repository) {}

    void SessionRepertoire::install(const domain::Repertoire &repertoire, const QString &path) {
        m_repertoire = repertoire;
        m_activePath = path;
        m_unsaved = false;
        ++m_revision;
        emit changed();
    }

    void SessionRepertoire::close() {
        if (!isOpen()) {
            return;
        }
        m_repertoire.reset();
        m_activePath.clear();
        m_unsaved = false;
        ++m_revision;
        emit changed();
    }

    std::expected<void, RepertoireError> SessionRepertoire::submit(
        const domain::Repertoire &candidate) {
        Q_ASSERT(isOpen());
        if (m_repertoire == candidate) {
            return {};
        }
        auto saved = m_repository.save(m_activePath, candidate);
        m_repertoire = candidate;
        m_unsaved = !saved.has_value();
        ++m_revision;
        emit changed();
        return saved;
    }

    std::expected<void, RepertoireError> SessionRepertoire::create(
        const domain::Repertoire &repertoire,
        const QString &path) {
        auto saved = m_repository.save(path, repertoire);
        if (saved) {
            install(repertoire, path);
        }
        return saved;
    }

    std::expected<void, RepertoireError> SessionRepertoire::saveAs(const QString &path) {
        Q_ASSERT(isOpen());
        auto saved = m_repository.save(path, *m_repertoire);
        if (saved) {
            m_activePath = path;
            m_unsaved = false;
            ++m_revision;
            emit changed();
        }
        return saved;
    }
} // namespace csrt::application
