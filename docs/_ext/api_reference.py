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


# doc.qt.io-style signature tables. Each member group of a top-level class
# becomes a page section holding a table (return type | signature), placed above the class's
# documentation, which moves into a "Member documentation" section. The tables are built on
# doctree-read, before Sphinx collects the page's table of contents (which only lists sections),
# so "On this page" shows the groups.
_SUMMARISED = "api-summarised"
_CLASS_LIKE = {"class", "struct"}
_HIDDEN_SPECIFIERS = {"inline", "explicit"}


def _without_ids(node):
    """Return a copy of node with no ids, so a copied signature doesn't duplicate its anchors."""
    copy = node.deepcopy()
    for element in copy.findall(nodes.Element):
        element["ids"] = []
    return copy


def _signature_row(signature):
    """Split one signature into a return-type cell and a linked signature cell."""
    if not signature["ids"]:
        return None
    lines = [c for c in signature.children if isinstance(c, addnodes.desc_signature_line)]
    line = lines[-1] if lines else signature  # A template's first line is its parameter list.
    parts = [c for c in line.children if not isinstance(c, nodes.target)]
    name_at = next(
        (i for i, part in enumerate(parts)
         if isinstance(part, (addnodes.desc_name, addnodes.desc_addname))),
        None,
    )
    if name_at is None:
        return None
    before = parts[:name_at]
    # Specifiers that say nothing about the interface, as doc.qt.io leaves them out of its tables.
    kept = []
    for part in before:
        hidden = (
            isinstance(part, addnodes.desc_sig_keyword) and part.astext() in _HIDDEN_SPECIFIERS
        )
        spaces = isinstance(part, addnodes.desc_sig_space)
        if hidden or (spaces and (not kept or isinstance(kept[-1], addnodes.desc_sig_space))):
            continue
        kept.append(part)
    before = kept
    while before and isinstance(before[-1], addnodes.desc_sig_space):
        before.pop()
    name_end = name_at
    while name_end < len(parts) and isinstance(
        parts[name_end], (addnodes.desc_name, addnodes.desc_addname)
    ):
        name_end += 1

    returns = nodes.literal("", "", *(_without_ids(part) for part in before))
    link = nodes.reference(
        "", "", *(_without_ids(part) for part in parts[name_at:name_end]),
        internal=True, refid=signature["ids"][0],
    )
    rest = nodes.literal("", "", link, *(_without_ids(part) for part in parts[name_end:]))
    return nodes.row(
        "",
        nodes.entry("", nodes.paragraph("", "", returns), classes=["api-sig-returns"]),
        nodes.entry("", nodes.paragraph("", "", rest), classes=["api-sig-name"]),
    )


def _signature_table(members):
    """A two-column table with one row per signature of the given member entries."""
    rows = []
    for member in members:
        if not isinstance(member, addnodes.desc) or member.get("domain") != "cpp":
            continue
        for signature in member.children:
            if isinstance(signature, addnodes.desc_signature):
                row = _signature_row(signature)
                if row is not None:
                    rows.append(row)
    if not rows:
        return None
    group = nodes.tgroup(
        "", nodes.colspec(colwidth=30), nodes.colspec(colwidth=70), nodes.tbody("", *rows), cols=2
    )
    return nodes.table("", group, classes=["api-signatures"])


def _new_section(document, title, prefix):
    """A section registered with the document, its id prefixed with the class if taken."""
    section_id = nodes.make_id(title)
    if section_id in document.ids:
        section_id = nodes.make_id(f"{prefix}-{title}")
    section = nodes.section(ids=[section_id], names=[nodes.fully_normalize_name(title)])
    section += nodes.title(title, title)
    document.ids[section_id] = section
    return section


def _summary_sections(document, entry):
    """One section per member group of a class entry, each holding its signature table."""
    content = entry[-1]
    prefix = entry.get("fullname", "") or entry.astext().split("(")[0]
    sections = []
    for child in content.children:
        if isinstance(child, nodes.container) and "breathe-sectiondef" in child["classes"]:
            title = next((c for c in child.children if isinstance(c, nodes.rubric)), None)
            table = _signature_table(child.children)
            if title is not None and table is not None:
                section = _new_section(document, title.astext(), prefix)
                section += table
                sections.append(section)
    nested = [
        child for child in content.children
        if isinstance(child, addnodes.desc) and child.get("objtype") in _CLASS_LIKE
    ]
    table = _signature_table(nested)
    if table is not None:
        section = _new_section(document, "Nested Types", prefix)
        section += table
        sections.append(section)
    return sections


def _description_nodes(content):
    """The class's own description: what Breathe renders before the first member group."""
    description = []
    for child in content.children:
        if (isinstance(child, nodes.container) and "breathe-sectiondef" in child["classes"]) or (
            isinstance(child, addnodes.desc)
        ):
            break
        description.append(child)
    return description


def _honour_toc_object_entries(app, doctree):
    """Breathe names every object for the table of contents itself, ignoring
    toc_object_entries; clear those names when the setting is off."""
    if app.config.toc_object_entries:
        return
    for signature in doctree.findall(addnodes.desc_signature):
        signature["_toc_name"] = ""
        signature["_toc_parts"] = ()


def _add_signature_tables(app, doctree):
    """Give each top-level class on an API page doc.qt.io-style signature table sections."""
    _honour_toc_object_entries(app, doctree)
    if not app.env.docname.startswith("api/"):
        return
    entries = [
        entry for entry in doctree.findall(addnodes.desc)
        if entry.get("domain") == "cpp"
        and entry.get("objtype") in _CLASS_LIKE
        and isinstance(entry[-1], addnodes.desc_content)
        and not any(isinstance(a, addnodes.desc) for a in _ancestors(entry))
    ]
    for entry in entries:
        sections = _summary_sections(doctree, entry)
        if not sections:
            continue
        entry["classes"].append(_SUMMARISED)
        parent = entry.parent
        at = parent.index(entry)
        # Move the class description above the tables, as doc.qt.io does.
        description = _description_nodes(entry[-1])
        for node in description:
            entry[-1].remove(node)
        # Everything from the entry up to the next section goes into "Member documentation".
        following = []
        for sibling in parent.children[at:]:
            if isinstance(sibling, nodes.section):
                break
            following.append(sibling)
        details = _new_section(doctree, "Member documentation", entry.get("fullname", ""))
        for node in following:
            parent.remove(node)
            details += node
        new_children = description + sections + [details]
        for offset, node in enumerate(new_children):
            parent.insert(at + offset, node)


def _ancestors(node):
    """The node's ancestors, innermost first."""
    node = node.parent
    while node is not None:
        yield node
        node = node.parent


def _compact_api_page(app, doctree, docname):
    """Change only HTML reference pages after Sphinx has resolved their links."""
    if app.builder.format != "html" or not docname.startswith("api/"):
        return
    for entry in list(doctree.findall(addnodes.desc)):
        if entry.get("domain") != "cpp" or not isinstance(entry[-1], addnodes.desc_content):
            continue
        if entry.get("objtype") == "class" and _SUMMARISED not in entry["classes"]:
            _add_member_index(entry[-1])
        elif entry.get("objtype") in {"enum", "enum-class", "enum-struct"}:
            _render_enum_table(entry[-1])


def _include_stylesheet(app, pagename, _template, _context, _doctree):
    """Load the compact API styles after the theme's styles."""
    if pagename.startswith("api/"):
        app.add_css_file("api-reference.css", priority=910)  # Breeze uses priority 900.


def setup(app):
    """Register the API page presentation hooks."""
    # Before Sphinx's table-of-contents collector, which also listens on doctree-read (priority 500).
    app.connect("doctree-read", _add_signature_tables, priority=400)
    app.connect("doctree-resolved", _compact_api_page)
    app.connect("html-page-context", _include_stylesheet)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
