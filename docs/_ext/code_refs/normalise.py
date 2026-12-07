"""The hash of a piece of C++ code, unchanged by edits to its comments or whitespace."""

import hashlib

from pygments.lexers import CppLexer
from pygments.token import Comment, String

# Preprocessor lines are Comment.Preproc and Comment.PreprocFile to Pygments: they are code, so
# only these two kinds are dropped.
_DROPPED = (Comment.Single, Comment.Multiline)
_LEXER = CppLexer(stripnl=False, ensurenl=False)


def significant_tokens(text):
    """Yields the tokens of `text` that a hash covers: everything but comments and whitespace.

    Whitespace inside a token (a preprocessor line, say) is collapsed to single spaces, except in
    string literals, where it is part of the value.
    """
    for token_type, value in _LEXER.get_tokens(text):
        if any(token_type in dropped for dropped in _DROPPED):
            continue
        if not value.strip():
            continue
        if token_type in String:
            yield value
        else:
            yield " ".join(value.split())


def region_hash(text):
    """Returns the first 12 hex digits of the SHA-256 of `text`'s significant tokens.

    The tokens are joined with a NUL, so removing the whitespace between two tokens can never
    merge them into one that hashes the same as a different token.
    """
    joined = "\x00".join(significant_tokens(text))
    return hashlib.sha256(joined.encode("utf-8")).hexdigest()[:12]
