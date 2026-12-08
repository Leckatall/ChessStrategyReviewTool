"""Compact HTML presentation for the C++ entries Breathe renders on API pages."""

from docutils import nodes
from sphinx import addnodes


def _member_links(members):
    """Link each direct member signature to its existing detail."""
    links = nodes.bullet_list()
    for member in members:
        if not isinstance(member, addnodes.desc) or member.get("domain") != "cpp":
            continue
        for signature in member.children:
            if isinstance(signature, addnodes.desc_signature) and signature["ids"]:
                label = signature.astext()
                link = nodes.reference("", "", nodes.literal(text=label), refid=signature["ids"][0])
                links += nodes.list_item("", nodes.paragraph("", "", link))
    return links


def _add_member_index(content):
    """Place the index before the first Breathe member group, after the class description."""
    groups = [
        child for child in content.children
        if isinstance(child, nodes.container) and "breathe-sectiondef" in child["classes"]
    ]
    # Breathe renders nested classes and structs outside the ordinary member groups.
    nested_types = [
        child for child in content.children
        if isinstance(child, addnodes.desc)
        and child.get("domain") == "cpp"
        and child.get("objtype") in {"class", "struct"}
    ]
    index = nodes.container(classes=["api-member-index"])
    for group in groups:
        links = _member_links(group.children)
        if not links.children:
            continue
        title = next((child for child in group.children if isinstance(child, nodes.rubric)), None)
        if title is not None:
            index += nodes.paragraph(text=title.astext(), classes=["api-index-group"])
        index += links
    nested_links = _member_links(nested_types)
    if nested_links.children:
        index += nodes.paragraph(text="Nested types", classes=["api-index-group"])
        index += nested_links
    if index.children:
        first_detail = min(content.index(child) for child in groups + nested_types)
        content.insert(first_detail, index)


def _enumerator_row(enumerator):
    """Copy a single declaration and its description, preserving its anchors."""
    if len(enumerator) != 2:
        return None
    signature, description = enumerator.children
    if not isinstance(signature, addnodes.desc_signature) or not signature["ids"]:
        return None
    if not isinstance(description, addnodes.desc_content) or len(signature) != 1:
        return None
    line = signature[0]
    if not isinstance(line, addnodes.desc_signature_line):
        return None

    targets = [part for part in line.children if isinstance(part, nodes.target)]
    declaration = [part for part in line.children if not isinstance(part, nodes.target)]
    if (
        len(declaration) < 3
        or declaration[0].astext() != "enumerator"
        or not isinstance(declaration[1], addnodes.desc_sig_space)
        or not any(isinstance(part, addnodes.desc_name) for part in declaration[2:])
    ):
        return None

    # Put all signature IDs inside the cell so legacy links land on the same row.
    anchors = signature["ids"] + enumerator["ids"] + line["ids"]
    name = nodes.paragraph("", "", nodes.target("", "", ids=anchors))
    name.extend(target.deepcopy() for target in targets)
    name += nodes.literal("", "", *(part.deepcopy() for part in declaration[2:]))

    comment = nodes.entry(ids=description["ids"][:])
    comment.extend(child.deepcopy() for child in description.children)
    return nodes.row("", nodes.entry("", name), comment)


def _render_enum_table(content):
    """Replace a run of enumerator declarations with a table when every row can be converted."""
    values = [
        child for child in content.children
        if isinstance(child, addnodes.desc)
        and child.get("domain") == "cpp"
        and child.get("objtype") == "enumerator"
    ]
    if not values:
        return

    first = content.index(values[0])
    last = content.index(values[-1])
    if any(
        child not in values and not isinstance(child, addnodes.index)
        for child in content.children[first:last + 1]
    ):
        return

    rows = [_enumerator_row(value) for value in values]
    if any(row is None for row in rows):
        return

    headings = nodes.row()
    for heading in ("Name", "Description"):
        headings += nodes.entry("", nodes.paragraph(text=heading))
    columns = nodes.tgroup(
        "",
        nodes.colspec(colwidth=36),
        nodes.colspec(colwidth=64),
        nodes.thead("", headings),
        nodes.tbody("", *rows),
        cols=2,
    )
    content.replace(values[0], nodes.table("", columns, classes=["api-enum-values"]))
    for value in values[1:]:
        content.remove(value)


def _compact_api_page(app, doctree, docname):
    """Change only HTML reference pages after Sphinx has resolved their links."""
    if app.builder.format != "html" or not docname.startswith("api/"):
        return
    for entry in list(doctree.findall(addnodes.desc)):
        if entry.get("domain") != "cpp" or not isinstance(entry[-1], addnodes.desc_content):
            continue
        if entry.get("objtype") == "class":
            _add_member_index(entry[-1])
        elif entry.get("objtype") in {"enum", "enum-class", "enum-struct"}:
            _render_enum_table(entry[-1])


def _include_stylesheet(app, pagename, _template, _context, _doctree):
    """Load the compact API styles after the theme's styles."""
    if pagename.startswith("api/"):
        app.add_css_file("api-reference.css", priority=910)  # Breeze uses priority 900.


def setup(app):
    """Register the API page presentation hooks."""
    app.connect("doctree-resolved", _compact_api_page)
    app.connect("html-page-context", _include_stylesheet)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
