"""Add layer and port annotations to a native Structurizr SVG.

Export workspace.json to SVG with Structurizr, then run:
    python annotate-svg.py OpeningExplorer.svg opening-explorer-request-flow.svg
"""

import argparse
from xml.etree import ElementTree as ET


SVG = "http://www.w3.org/2000/svg"
ET.register_namespace("", SVG)


def add(parent, tag, text=None, **attributes):
    element = ET.SubElement(parent, f"{{{SVG}}}{tag}", attributes)
    element.text = text
    return element


def annotate(source, destination):
    diagram = ET.parse(source)
    root = diagram.getroot()
    if root.get("viewBox") != "0 0 1570 710":
        raise ValueError("The export does not match the saved Opening Explorer layout.")

    # Structurizr always includes the enclosing C4 boundaries in a dynamic view.
    parents = {child: parent for parent in root.iter() for child in parent}
    scopes = {"[Software System]", "[Container]"}
    boundaries = set()
    for span in root.iter(f"{{{SVG}}}tspan"):
        if span.text in scopes:
            cell = parents[span]
            while not cell.get("id", "").startswith("j_"):
                cell = parents[cell]
            boundaries.add(cell)
    if len(boundaries) != len(scopes):
        raise ValueError("Could not find the two scope frames in the Structurizr export.")
    for boundary in boundaries:
        parents[boundary].remove(boundary)

    label_offsets = {"2:": -30, "3:": -16, "4:": 35, "5:": 32}
    for label in root.iter(f"{{{SVG}}}g"):
        if label.get("label-idx") != "0":
            continue
        first_span = label.find(f".//{{{SVG}}}tspan")
        if first_span is not None and first_span.text:
            number = first_span.text.split(maxsplit=1)[0]
            if number in label_offsets:
                offset = label_offsets.pop(number)
                label.set("transform", f"translate(0,{offset}) {label.attrib['transform']}")
                background = label.find(f"{{{SVG}}}rect")
                if background is not None and number in {"3:", "4:"}:
                    background.set("fill", "none")
    if label_offsets:
        raise ValueError("Could not find the layer-crossing labels in the Structurizr export.")

    # Insert the port behind the two native arrow paths so both remain visible.
    layers = ET.Element(f"{{{SVG}}}g", {"font-family": "Arial, sans-serif"})
    canvas = root.find(f"{{{SVG}}}g")
    root.insert(list(root).index(canvas), layers)

    for name, x, y, width, height, title_x, title_y, colour, stroke in [
        ("Presentation", "18", "259", "382", "429", "38", "287", "#143355", "#9cb5d4"),
        ("App", "552", "56", "600", "436", "580", "87", "#143e32", "#91b4a7"),
        ("Data", "1168", "259", "386", "208", "1190", "287", "#51341b", "#c9af8c"),
    ]:
        layer = add(layers, "g", id=f"layer-{name.lower()}")
        add(layer, "rect", x=x, y=y, width=width, height=height, rx="12",
            fill="none", stroke=stroke, **{"stroke-width": "2"})
        add(layer, "text", name, x=title_x, y=title_y, fill=colour,
            **{"font-size": "27", "font-weight": "700"})

    port = add(layers, "g", id="opening-explorer-port")
    add(port, "rect", x="941", y="227", width="199", height="246", rx="12",
        fill="#eff8f4", stroke="#488472", **{"stroke-width": "2"})
    add(port, "text", "OpeningExplorer", x="1040.5", y="263", fill="#143e32",
        **{"text-anchor": "middle", "font-size": "23", "font-weight": "700"})
    add(port, "text", "App-owned port", x="1040.5", y="288", fill="#355e52",
        **{"text-anchor": "middle", "font-size": "19"})
    add(port, "line", x1="955", x2="1126", y1="299", y2="299",
        stroke="#91b4a7", **{"stroke-width": "1.5"})

    title = ET.Element(f"{{{SVG}}}title")
    title.text = "Opening Explorer request flow"
    root.insert(0, title)
    diagram.write(destination, encoding="utf-8", xml_declaration=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source")
    parser.add_argument("destination")
    arguments = parser.parse_args()
    annotate(arguments.source, arguments.destination)
