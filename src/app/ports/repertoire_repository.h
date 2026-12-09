/**
 * @file
 * The port through which the app layer reads and writes repertoire files.
 */

#ifndef CHESSREPO_REPERTOIRE_REPOSITORY_H
#define CHESSREPO_REPERTOIRE_REPOSITORY_H
#include <expected>
#include <QString>

#include "repertoire/repertoire.h"

namespace csrt::application {
    /** Why a repertoire file could not be read or written. */
    struct RepertoireError {
        /** The kind of failure. */
        enum class Kind {
            Unreadable,         ///< The file could not be opened or read.
            NotARepertoire,     ///< The file isn't JSON, or isn't a repertoire document.
            UnsupportedVersion, ///< The file's major version is not one this app reads.
            Invalid,            ///< A repertoire document whose contents can't be read.
            Unwritable          ///< The file could not be written; the old file is unchanged.
        };

        Kind kind;      ///< What went wrong.
        QString detail; ///< The cause, readable by a user. It doesn't name the file's path.
    };

    /** A repertoire read from a file, and what the file's version means for writing it back. */
    struct LoadedRepertoire {
        domain::Repertoire repertoire; ///< The repertoire the file holds.
        /// The file was written by a newer minor version of the format: it may hold keys this
        /// version ignored, which writing it back would drop.
        bool newerFormat = false;
    };

    /**
     * Driven port: repertoires stored as files. The data layer implements it, and the app layer
     * knows only this interface.
     *
     * Calls are synchronous and never touch the network. Each reads or writes a whole file.
     */
    class RepertoireRepository {
    public:
        /** Destroys the repository. */
        virtual ~RepertoireRepository() = default;

        /**
         * Reads the repertoire stored at @p path.
         *
         * @returns the complete repertoire, or the reason it could not be read. A file that
         *          can't be read in full gives an error, never part of a repertoire.
         */
        [[nodiscard]] virtual std::expected<LoadedRepertoire, RepertoireError> load(
            const QString &path) const = 0;

        /**
         * Writes @p repertoire to @p path in the current format version, replacing any file
         * there.
         *
         * @returns nothing on success. On failure the error's kind is
         *          RepertoireError::Kind::Unwritable, and the file at @p path keeps its previous
         *          contents.
         */
        [[nodiscard]] virtual std::expected<void, RepertoireError> save(
            const QString &path,
            const domain::Repertoire &repertoire) = 0;
    };
} // namespace csrt::application

#endif //CHESSREPO_REPERTOIRE_REPOSITORY_H
