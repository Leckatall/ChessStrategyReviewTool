#include "file_repertoire_repository.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonParseError>
#include <QSaveFile>

#include "repertoire_json.h"

namespace csrt::data {
    namespace {
        /** Returns an error of @p kind explained by @p detail. */
        std::unexpected<application::RepertoireError> failure(
            application::RepertoireError::Kind kind,
            const QString &detail) {
            return std::unexpected(application::RepertoireError{kind, detail});
        }
    } // namespace

    std::expected<application::LoadedRepertoire, application::RepertoireError>
    FileRepertoireRepository::load(const QString &path) const {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
            return failure(application::RepertoireError::Kind::Unreadable, file.errorString());
        const auto bytes = file.readAll();
        if (file.error() != QFileDevice::NoError)
            return failure(application::RepertoireError::Kind::Unreadable, file.errorString());

        QJsonParseError parseError;
        const auto document = QJsonDocument::fromJson(bytes, &parseError);
        if (parseError.error != QJsonParseError::NoError)
            return failure(
                application::RepertoireError::Kind::NotARepertoire,
                parseError.errorString());
        if (!document.isObject())
            return failure(
                application::RepertoireError::Kind::NotARepertoire,
                "The file holds JSON, but not a repertoire.");
        return RepertoireJson::fromJson(document.object());
    }

    std::expected<void, application::RepertoireError> FileRepertoireRepository::save(
        const QString &path,
        const domain::Repertoire &repertoire) {
        // directWriteFallback stays off, although Qt suggests it for user documents: with it on,
        // a file in a folder that refuses new files would be overwritten in place, and a failure
        // partway would lose the last good copy (REP-SAVE-002).
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly))
            return failure(application::RepertoireError::Kind::Unwritable, file.errorString());
        file.write(
            QJsonDocument(RepertoireJson::toJson(repertoire)).toJson(QJsonDocument::Indented));
        // commit() discards the temporary file if any write failed.
        if (!file.commit())
            return failure(application::RepertoireError::Kind::Unwritable, file.errorString());
        return {};
    }
} // namespace csrt::data
