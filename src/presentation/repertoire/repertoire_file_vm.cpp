#include "repertoire_file_vm.h"

#include <utility>
#include <variant>
#include <QFileInfo>

namespace csrt::presentation {
    RepertoireFileViewModel::RepertoireFileViewModel(
        application::ManageRepertoireFile &files,
        QObject *parent)
        : QObject(parent),
          m_files(files) {
        connect(
            &m_files,
            &application::ManageRepertoireFile::stateChanged,
            this,
            &RepertoireFileViewModel::stateChanged);
        connect(
            &m_files,
            &application::ManageRepertoireFile::repertoireOpened,
            this,
            &RepertoireFileViewModel::repertoireOpened);
    }

    QString RepertoireFileViewModel::windowTitle() const {
        const QString appName = QStringLiteral("Chess Strategy Review Tool");
        if (!m_files.isOpen()) {
            return appName;
        }
        const QString fileName = QFileInfo(m_files.activePath()).fileName();
        return QStringLiteral("%1[*] — %2").arg(fileName, appName);
    }

    bool RepertoireFileViewModel::isModified() const {
        return m_files.isUnsaved();
    }

    bool RepertoireFileViewModel::canSaveAs() const {
        return m_files.isOpen();
    }

    bool RepertoireFileViewModel::canClose() const {
        return m_files.isOpen();
    }

    CommandOutcome RepertoireFileViewModel::newRepertoire(
        domain::Colour colour,
        const QString &path) {
        return run(
            [this, colour, path](std::optional<application::Revision> confirmed) {
                return m_files.newRepertoire(colour, path, confirmed);
            },
            std::nullopt);
    }

    CommandOutcome RepertoireFileViewModel::open(const QString &path) {
        return run(
            [this, path](std::optional<application::Revision> confirmed) {
                return m_files.open(path, confirmed);
            },
            std::nullopt);
    }

    CommandOutcome RepertoireFileViewModel::saveAs(const QString &path) {
        // Save As discards nothing, so it never asks and ignores the confirmed revision.
        return run(
            [this, path](std::optional<application::Revision> /*confirmed*/) {
                return m_files.saveAs(path);
            },
            std::nullopt);
    }

    CommandOutcome RepertoireFileViewModel::close() {
        return run(
            [this](std::optional<application::Revision> confirmed) {
                return m_files.close(confirmed);
            },
            std::nullopt);
    }

    CommandOutcome RepertoireFileViewModel::quit() {
        return run(
            [this](std::optional<application::Revision> confirmed) {
                return m_files.quit(confirmed);
            },
            std::nullopt);
    }

    CommandOutcome RepertoireFileViewModel::confirmPending() {
        if (!m_pending) {
            return CommandOutcome{CommandOutcome::Kind::Done, {}};
        }
        // Taken out before it runs: a listener to the command's signals may call this again,
        // and must then find nothing pending.
        PendingCommand pending = std::move(*m_pending);
        m_pending.reset();
        return run(std::move(pending.command), pending.revision);
    }

    void RepertoireFileViewModel::cancelPending() {
        m_pending.reset();
    }

    CommandOutcome RepertoireFileViewModel::run(
        Command command,
        std::optional<application::Revision> confirmed) {
        const application::FileResult result = command(confirmed);
        if (const auto *needs = std::get_if<application::NeedsConfirmation>(&result)) {
            m_pending = PendingCommand{std::move(command), needs->revision};
        } else {
            m_pending.reset();
        }
        return outcomeOf(result);
    }

    CommandOutcome RepertoireFileViewModel::outcomeOf(const application::FileResult &result) {
        using Kind = application::FileFailure::Kind;
        if (std::holds_alternative<application::FileDone>(result)) {
            return CommandOutcome{CommandOutcome::Kind::Done, {}};
        }
        if (std::holds_alternative<application::NeedsConfirmation>(result)) {
            return CommandOutcome{CommandOutcome::Kind::NeedsConfirmation, {}};
        }
        const auto &failure = std::get<application::FileFailure>(result);
        QString message;
        switch (failure.kind) {
        case Kind::NewerFormat:
            message = QStringLiteral(
                          "Could not open %1: it was written by a newer version of Chess "
                          "Strategy Review Tool.")
                          .arg(failure.path);
            break;
        case Kind::Unwritable:
            message = QStringLiteral("Could not save %1: %2").arg(failure.path, failure.detail);
            break;
        case Kind::Unreadable:
        case Kind::NotARepertoire:
        case Kind::UnsupportedVersion:
        case Kind::Invalid:
            message = QStringLiteral("Could not open %1: %2").arg(failure.path, failure.detail);
            break;
        }
        return CommandOutcome{CommandOutcome::Kind::Failed, message};
    }
} // namespace csrt::presentation
