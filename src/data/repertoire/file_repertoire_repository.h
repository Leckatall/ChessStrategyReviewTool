/**
 * @file
 * Repertoires stored as `.csrt` files on the local disk.
 */

#ifndef CHESSREPO_FILE_REPERTOIRE_REPOSITORY_H
#define CHESSREPO_FILE_REPERTOIRE_REPOSITORY_H
#include <expected>
#include <QString>

#include "ports/repertoire_repository.h"
#include "repertoire/repertoire.h"

namespace csrt::data {
    /**
     * Implements the app layer's application::RepertoireRepository port with local files holding
     * the JSON document RepertoireJson reads and writes.
     *
     * A save writes a temporary file beside the destination and then replaces the destination
     * with it, so a failed save leaves the previous file as it was.
     */
    class FileRepertoireRepository : public application::RepertoireRepository {
    public:
        /**
         * Reads the file at @p path, as application::RepertoireRepository::load() describes. A
         * file that can't be opened or read is Unreadable, and one that isn't a JSON object is
         * NotARepertoire.
         */
        [[nodiscard]] std::expected<application::LoadedRepertoire, application::RepertoireError>
        load(const QString &path) const override;

        /**
         * Writes @p repertoire to @p path, indented, as application::RepertoireRepository::save()
         * describes.
         */
        [[nodiscard]] std::expected<void, application::RepertoireError> save(
            const QString &path,
            const domain::Repertoire &repertoire) override;
    };
} // namespace csrt::data

#endif //CHESSREPO_FILE_REPERTOIRE_REPOSITORY_H
