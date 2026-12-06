"""Prepare the theme variants used by the architecture overview.

Export workspace.json to SVG with Structurizr in light mode. Then run:
    python prepare-svg.py <Structurizr export directory>
"""

import argparse
import re
from pathlib import Path
from xml.etree import ElementTree as ET


SVG = "{http://www.w3.org/2000/svg}"
ET.register_namespace("", SVG[1:-1])

DARK_COLORS = {
    # Canvas-colored patches behind relationship labels.
    "#ffffff": "#111217",
    # Node fills, borders and text.
    "#eaf0f7": "#233245",
    "#7290ae": "#7c9dc1",
    "#17344e": "#e3edf9",
    "#e7f0fc": "#203650",
    "#527db3": "#719ed0",
    "#143355": "#dfedff",
    "#e5f4ef": "#193b36",
    "#488472": "#68a695",
    "#143e32": "#e0f2ed",
    "#fbefdc": "#3c3022",
    "#a97941": "#c59b61",
    "#51341b": "#f6e7cc",
    "#f0f2f6": "#29323f",
    "#7c8797": "#8795a9",
    "#253244": "#edf1f8",
    # Boundaries and arrows.
    "#a9b5c3": "#66768b",
    "#8496aa": "#8194ad",
    "#41556d": "#b2c3d9",
    "#285e51": "#a8d2c6",
    "#589786": "#6da599",
    "#30475f": "#afc5df",
    "#2878a5": "#75c7f2",
    # Concentric layer frames.
    "#f1f4f8": "#1c2430",
    "#ebf4f1": "#1b2e2d",
    "#b2c0d1": "#526478",
    "#87afa3": "#5b9287",
}
COLOR = re.compile(r"#[0-9a-f]{6}\b|rgb\(\s*(\d+),\s*(\d+),\s*(\d+)\s*\)", re.I)


def dark_color(match):
    if match.group(1) is None:
        light_color = match[0].lower()
    else:
        light_color = "#{:02x}{:02x}{:02x}".format(*map(int, match.groups()))
    return DARK_COLORS.get(light_color, match[0])


def add_layer_frames(root):
    if root.get("viewBox") != "0 0 1580 830":
        raise ValueError("The export does not match the saved ArchitectureLayers layout.")

    # The domain is a Structurizr node. The surrounding frames describe layer
    # membership and sit behind the native nodes and relationship arrows.
    content = root.find(f"{SVG}g")
    frames = ET.Element(f"{SVG}g", {"font-family": "Tahoma, Verdana, sans-serif"})
    root.insert(list(root).index(content), frames)
    for name, rx, ry, label_y, fill, stroke, text_color in (
        ("Adapters", "756", "391", "68", "#f1f4f8", "#b2c0d1", "#41556d"),
        ("App layer", "425", "313", "140", "#ebf4f1", "#87afa3", "#285e51"),
    ):
        ET.SubElement(frames, f"{SVG}ellipse", {
            "cx": "790", "cy": "415", "rx": rx, "ry": ry,
            "fill": fill, "stroke": stroke, "stroke-width": "2",
        })
        label = ET.SubElement(frames, f"{SVG}text", {
            "x": "790", "y": label_y, "text-anchor": "middle",
            "font-size": "31", "font-weight": "bold", "fill": text_color,
        })
        label.text = name


def prepare(source, destination):
    diagram = ET.parse(source)
    root = diagram.getroot()
    # Width and height are already SVG attributes. The export's inline style
    # repeats those sizes and sets an opaque canvas background.
    root.attrib.pop("style", None)
    for rect in root.iter(f"{SVG}rect"):
        if rect.get("fill") == "#ffffff" and rect.get("stroke"):
            rect.set("fill", "none")

    if source.stem == "ArchitectureLayers":
        add_layer_frames(root)

    diagram.write(destination / source.name, encoding="utf-8", xml_declaration=True)
    for element in root.iter():
        for attribute in ("fill", "stroke", "style"):
            if attribute in element.attrib:
                element.set(attribute, COLOR.sub(dark_color, element.get(attribute)))
    diagram.write(destination / f"{source.stem}-dark.svg", encoding="utf-8", xml_declaration=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("export_dir", type=Path)
    arguments = parser.parse_args()
    for name in ("ArchitectureOverview", "ArchitectureLayers"):
        prepare(arguments.export_dir / f"{name}.svg", Path(__file__).parent)
