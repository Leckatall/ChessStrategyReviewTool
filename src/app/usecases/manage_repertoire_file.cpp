#include "manage_repertoire_file.h"

#include <QString>

namespace csrt::application {
    namespace {
        /** The failure kind that reports a repository error of kind @p kind. */
        FileFailure::Kind failureKind(RepertoireError::Kind kind) {
            switch (kind) {
            case RepertoireError::Kind::Unreadable:
                return FileFailure::Kind::Unreadable;
            case RepertoireError::Kind::NotARepertoire:
                return FileFailure::Kind::NotARepertoire;
            case RepertoireError::Kind::UnsupportedVersion:
                return FileFailure::Kind::UnsupportedVersion;
            case RepertoireError::Kind::Invalid:
                return FileFailure::Kind::Invalid;
            case RepertoireError::Kind::Unwritable:
                return FileFailure::Kind::Unwritable;
            }
            return FileFailure::Kind::Unreadable;
        }
    } // namespace

    ManageRepertoireFile::ManageRepertoireFile(
        SessionRepertoire &owner,
        Session &session,
        RepertoireRepository &repository,
        QObject *parent)
        : QObject(parent),
          m_owner(owner),
          m_session(session),
          m_repository(repository) {
        connect(&m_owner, &SessionRepertoire::changed, this, &ManageRepertoireFile::stateChanged);
    }

    bool ManageRepertoireFile::isOpen() const {
        return m_owner.isOpen();
    }

    QString ManageRepertoireFile::activePath() const {
        return m_owner.activePath();
    }

    bool ManageRepertoireFile::isUnsaved() const {
        return m_owner.isUnsaved();
    }

    std::optional<domain::Colour> ManageRepertoireFile::colour() const {
        if (!m_owner.isOpen()) {
            return std::nullopt;
        }
        return m_owner.repertoire()->colour;
    }

    FileResult ManageRepertoireFile::newRepertoire(
        domain::Colour colour,
        const QString &path,
        std::optional<Revision> confirmed) {
        if (const auto ask = discardGuard(confirmed)) {
            return *ask;
        }
        const auto created = m_owner.create(domain::Repertoire{colour, {}}, path);
        if (!created) {
            return FileFailure{FileFailure::Kind::Unwritable, path, created.error().detail};
        }
        m_session.startFreshNavigation();
        emit repertoireOpened(colour);
        return FileDone{};
    }

    FileResult ManageRepertoireFile::open(const QString &path, std::optional<Revision> confirmed) {
        const auto loaded = m_repository.load(path);
        if (!loaded) {
            return FileFailure{failureKind(loaded.error().kind), path, loaded.error().detail};
        }
        if (loaded->newerFormat) {
            return FileFailure{FileFailure::Kind::NewerFormat, path, {}};
        }
        if (const auto ask = discardGuard(confirmed)) {
            return *ask;
        }
        m_owner.install(loaded->repertoire, path);
        m_session.startFreshNavigation();
        emit repertoireOpened(loaded->repertoire.colour);
        return FileDone{};
    }

    FileResult ManageRepertoireFile::saveAs(const QString &path) {
        const auto saved = m_owner.saveAs(path);
        if (!saved) {
            return FileFailure{FileFailure::Kind::Unwritable, path, saved.error().detail};
        }
        return FileDone{};
    }

    FileResult ManageRepertoireFile::close(std::optional<Revision> confirmed) {
        if (const auto ask = discardGuard(confirmed)) {
            return *ask;
        }
        m_owner.close();
        return FileDone{};
    }

    FileResult ManageRepertoireFile::quit(std::optional<Revision> confirmed) {
        if (const auto ask = discardGuard(confirmed)) {
            return *ask;
        }
        return FileDone{};
    }

    std::optional<NeedsConfirmation> ManageRepertoireFile::discardGuard(
        std::optional<Revision> confirmed) const {
        if (m_owner.isUnsaved() && confirmed != m_owner.revision()) {
            return NeedsConfirmation{m_owner.revision()};
        }
        return std::nullopt;
    }
} // namespace csrt::application
