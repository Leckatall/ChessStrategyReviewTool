/**
 * @file
 * An in-memory application::RepertoireRepository for tests, holding files in a map. Header-only.
 */

#ifndef CHESSREPO_FAKE_REPERTOIRE_REPOSITORY_H
#define CHESSREPO_FAKE_REPERTOIRE_REPOSITORY_H
#include <expected>
#include <map>
#include <set>
#include <vector>
#include <QString>

#include "ports/repertoire_repository.h"
#include "repertoire/repertoire.h"

namespace csrt::test {
    /**
     * An in-memory repertoire repository. Its files are entries in files; it records every load()
     * and save() path, and fails the loads and saves a test asks it to.
     */
    class FakeRepertoireRepository : public application::RepertoireRepository {
    public:
        /**
         * Reads @p path from files, appending it to loads first.
         *
         * @returns the loadErrors entry for @p path as an error if there is one, else the files
         *          entry, else an application::RepertoireError::Kind::Unreadable error with
         *          detail `no such file`.
         */
        [[nodiscard]] std::expected<application::LoadedRepertoire, application::RepertoireError>
        load(const QString &path) const override {
            loads.push_back(path);
            if (const auto error = loadErrors.find(path); error != loadErrors.end()) {
                return std::unexpected(error->second);
            }
            if (const auto file = files.find(path); file != files.end()) {
                return file->second;
            }
            return std::unexpected(
                application::RepertoireError{
                    application::RepertoireError::Kind::Unreadable,
                    QStringLiteral("no such file")});
        }

        /**
         * Stores @p repertoire in files at @p path, not newer-format, unless @p path is in
         * unwritable, in which case files is left unchanged. Appends @p path to saves either way.
         *
         * @returns nothing on success, or an application::RepertoireError::Kind::Unwritable error
         *          with detail `disk full` for a path in unwritable.
         */
        [[nodiscard]] std::expected<void, application::RepertoireError> save(
            const QString &path,
            const domain::Repertoire &repertoire) override {
            saves.push_back(path);
            if (unwritable.contains(path)) {
                return std::unexpected(
                    application::RepertoireError{
                        application::RepertoireError::Kind::Unwritable,
                        QStringLiteral("disk full")});
            }
            files[path] = application::LoadedRepertoire{repertoire, false};
            return {};
        }

        /** Empties loads and saves, leaving the files and the failures in place. */
        void clearLogs() {
            loads.clear();
            saves.clear();
        }

        /// The stored files by path, as load() returns them. Tests may seed and read it.
        std::map<QString, application::LoadedRepertoire> files;
        /// Paths whose load() fails, with the error it returns, ahead of any entry in files.
        std::map<QString, application::RepertoireError> loadErrors;
        /// Paths whose save() fails with an Unwritable error.
        std::set<QString> unwritable;
        /// Every path passed to load(), oldest first.
        mutable std::vector<QString> loads;
        /// Every path passed to save(), oldest first, whether or not the write succeeded.
        std::vector<QString> saves;
    };
} // namespace csrt::test

#endif //CHESSREPO_FAKE_REPERTOIRE_REPOSITORY_H
