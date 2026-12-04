//
// Created by Lecka on 21/09/2025.
//

#ifndef CHESSREPO_TEST_UTILS_H
#define CHESSREPO_TEST_UTILS_H
#include "repertoire/repertoire.h"
#include "types/collections.h"

namespace csrt::test {
    domain::MoveData createTestMoveData();
    domain::RepertoireData createHeaderOnlyRepertoire();

    domain::RepertoireData createTestRepertoire();
} // namespace csrt::test

#endif //CHESSREPO_TEST_UTILS_H