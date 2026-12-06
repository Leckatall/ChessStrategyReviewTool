"""Prepare light and dark assets from a light Structurizr SVG export.

Run with the directory containing the five light SVGs as the argument.
"""

from argparse import ArgumentParser
from pathlib import Path
from xml.etree import ElementTree as ET


SVG = "{http://www.w3.org/2000/svg}"
VIEWS = ("BoardComponents", "BoardMove", "BoardSharedPosition", "BoardArrows", "BoardCoordinates")
BOUNDARIES = {"ChessStrategyReviewTool", "CSRT desktop app"}
DARK_COLORS = {
    "#ffffff": "#111217",
    "#edf1f7": "#233245",
    "#667893": "#7c9dc1",
    "#26364b": "#e3edf9",
    "#e7f0fc": "#203650",
    "#527db3": "#719ed0",
    "#143355": "#dfedff",
    "#e5f4ef": "#193b36",
    "#488472": "#68a695",
    "#143e32": "#e0f2ed",
    "#fbefdc": "#3c3022",
    "#a97941": "#c59b61",
    "#51341b": "#f6e7cc",
    "#30475f": "#afc5df",
    "#596879": "#b6c4d5",
}


def prepare(source, destination):
    diagram = ET.parse(source)
    root = diagram.getroot()
    root.attrib.pop("style", None)

    # The page already establishes the desktop scope. Omit its outer frames,
    # which extend beyond the saved diagram dimensions.
    for parent in root.iter(f"{SVG}g"):
        for cell in parent.findall(f"{SVG}g"):
            label = cell.find(f"{SVG}g/{SVG}text")
            if label is not None and "".join(label.itertext()) in BOUNDARIES:
                parent.remove(cell)

    diagram.write(destination / source.name, encoding="utf-8", xml_declaration=True)
    for element in root.iter():
        overrides = set()
        for attribute in ("fill", "stroke"):
            color = element.get(attribute)
            if color in DARK_COLORS:
                element.set(attribute, DARK_COLORS[color])
                overrides.add(attribute)
        if overrides and "style" in element.attrib:
            # Structurizr duplicates some colors in CSS, which takes precedence.
            declarations = element.attrib.pop("style").split(";")
            style = ";".join(
                declaration for declaration in declarations
                if declaration.strip() and declaration.partition(":")[0].strip() not in overrides
            )
            if style:
                element.set("style", style)
    diagram.write(destination / f"{source.stem}-dark.svg", encoding="utf-8", xml_declaration=True)


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("export_dir", type=Path)
    args = parser.parse_args()
    ET.register_namespace("", "http://www.w3.org/2000/svg")
    ET.register_namespace("xlink", "http://www.w3.org/1999/xlink")
    for view in VIEWS:
        prepare(args.export_dir / f"{view}.svg", Path(__file__).parent)
