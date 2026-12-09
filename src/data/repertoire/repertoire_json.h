/**
 * @file
 * The JSON document of a repertoire file, read and written.
 */

#ifndef CHESSREPO_REPERTOIRE_JSON_H
#define CHESSREPO_REPERTOIRE_JSON_H
#include <expected>
#include <QJsonObject>

#include "ports/repertoire_repository.h"
#include "repertoire/repertoire.h"

namespace csrt::data {
    /**
     * Converts between a domain::Repertoire and the JSON document of a `.csrt` file, as the
     * Repertoire file format design page describes. It owns the whole document, including the
     * `"format"` and `"version"` checks, and touches no file.
     */
    class RepertoireJson {
    public:
        /** The format's major version, the only one this class reads, and the one it writes. */
        static constexpr int MAJOR = 1;
        /** The format's minor version, which this class writes. */
        static constexpr int MINOR = 0;

        /**
         * Returns the document for @p repertoire in the current version. Positions appear in the
         * order domain::PositionGraph::positions() gives, so equal repertoires give equal
         * documents.
         */
        [[nodiscard]] static QJsonObject toJson(const domain::Repertoire &repertoire);

        /**
         * Reads the repertoire in @p document. Keys it doesn't know are ignored, and so are
         * position records that no recorded move reaches.
         *
         * @returns the repertoire, and whether the document came from a newer minor version; or
         *          the reason it can't be read: application::RepertoireError::Kind::NotARepertoire
         *          for a document of another format, UnsupportedVersion for another major
         *          version, and Invalid for contents that can't be read.
         */
        [[nodiscard]] static std::
            expected<application::LoadedRepertoire, application::RepertoireError>
            fromJson(const QJsonObject &document);
    };
} // namespace csrt::data

#endif //CHESSREPO_REPERTOIRE_JSON_H
