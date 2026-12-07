import unittest

from code_refs.normalise import region_hash

CODE = """\
#include "board.h"

// Plays the move if it is legal.
bool play(const Move &move) {
    const char *url = "https://explorer.lichess.org/lichess";
    return apply(move); /* applied */
}
"""


class NormaliseTest(unittest.TestCase):
    def test_whitespace_changes_keep_the_hash(self):
        reformatted = CODE.replace("    return apply(move);", "return   apply( move );\n\n")
        self.assertEqual(region_hash(CODE), region_hash(reformatted))

    def test_comment_changes_keep_the_hash(self):
        edited = CODE.replace("// Plays the move if it is legal.", "/// Plays a legal move.")
        edited = edited.replace("/* applied */", "///< done")
        self.assertEqual(region_hash(CODE), region_hash(edited))

    def test_comment_removed_keeps_the_hash(self):
        edited = CODE.replace("// Plays the move if it is legal.\n", "")
        self.assertEqual(region_hash(CODE), region_hash(edited))

    def test_edit_after_double_slash_in_a_string_changes_the_hash(self):
        edited = CODE.replace("lichess.org/lichess", "lichess.org/masters")
        self.assertNotEqual(region_hash(CODE), region_hash(edited))

    def test_include_change_changes_the_hash(self):
        edited = CODE.replace('#include "board.h"', '#include "move.h"')
        self.assertNotEqual(region_hash(CODE), region_hash(edited))

    def test_code_change_changes_the_hash(self):
        edited = CODE.replace("return apply(move);", "return !apply(move);")
        self.assertNotEqual(region_hash(CODE), region_hash(edited))

    def test_whitespace_inside_a_string_counts(self):
        edited = CODE.replace("lichess.org/lichess", "lichess.org /lichess")
        self.assertNotEqual(region_hash(CODE), region_hash(edited))

    def test_hash_is_twelve_hex_digits(self):
        value = region_hash(CODE)
        self.assertRegex(value, r"^[0-9a-f]{12}$")


if __name__ == "__main__":
    unittest.main()
