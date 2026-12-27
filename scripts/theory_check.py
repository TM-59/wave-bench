"""Check docs/theory against the code (Python standard library only).

Fails when a statement has no section or no figure, a figure or a link is broken,
the legend of a figure covers data, a function or
test named in the handbook no longer exists (or a test is defined but never run), a test run by
make test is missing from the handbook, or a public function of src/*.h is in neither table.

Run: make theory-check
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
THEORY = ROOT / "docs" / "theory"
PARTS = ("Statement.", "Assumptions", "Derivation.", "Code.", "Tests.")
ROW = re.compile(r"^\| (S\d\d) \| (.+?) \| \[\d+\]\(([^)]+)\) \| (.+?) \| (.+?) \| (.+?) \|$")
REF = re.compile(r"`([^`#\s]+)#([A-Za-z_][A-Za-z0-9_]*)`")
SECTION = re.compile(r"^## (S\d\d) — .*$", re.MULTILINE)
IMAGE = re.compile(r"!\[[^\]]*\]\(([^)]+)\)")
LINK = re.compile(r"\]\(([^)#\s]+)(?:#[^)]*)?\)")
# A declaration starts at the beginning of a line with a return type: "Fresnel fresnel(",
# "double vec2_angle(", "RayPath trace_layers(". Continuation lines are indented and do not match.
PROTOTYPE = re.compile(r"^(?:[A-Za-z_]\w*[ \*]+)+([A-Za-z_]\w*)\(", re.MULTILINE)


def attribute(tag: str, name: str) -> float:
    found = re.search(rf'\b{name}="([-\d.]+)"', tag)
    return float(found.group(1)) if found else 0.0


def covered_by_legend(svg: str) -> bool | None:
    """Whether a curve or dot of a chart of src/svg.c passes under its legend card; None without one."""
    card = re.search(r'<rect [^>]*fill-opacity="0.9" stroke="#ccc"/>', svg)
    plot = re.search(r'<clipPath id="plot">(<rect [^>]*/>)', svg)
    if not card or not plot:
        return None
    # Only what is inside both the card and the plot can hide data: curves are clipped to the plot.
    boxes = [(attribute(r, "x"), attribute(r, "y"), attribute(r, "x") + attribute(r, "width"),
              attribute(r, "y") + attribute(r, "height")) for r in (card.group(0), plot.group(1))]
    x0, y0 = max(b[0] for b in boxes), max(b[1] for b in boxes)
    x1, y1 = min(b[2] for b in boxes), min(b[3] for b in boxes)

    def inside(x: float, y: float) -> bool:
        return x0 < x < x1 and y0 < y < y1

    data = svg.split('<g clip-path="url(#plot)">')[1].split("</g>")[0]
    if any(inside(attribute(c, "cx"), attribute(c, "cy")) for c in re.findall(r"<circle [^>]*>", data)):
        return True
    for points in re.findall(r'<polyline [^>]*points="([^"]*)"', data):
        path = [tuple(map(float, pair.split(","))) for pair in points.split()]
        for (ax, ay), (bx, by) in zip(path, path[1:]):
            steps = max(1, round(abs(bx - ax) + abs(by - ay)))  # at least one sample per pixel
            if any(inside(ax + (bx - ax) * k / steps, ay + (by - ay) * k / steps)
                   for k in range(steps + 1)):
                return True
    return False


def main() -> int:
    errors: list[str] = []
    index = (THEORY / "README.md").read_text(encoding="utf-8")
    pages = {p.name: p.read_text(encoding="utf-8") for p in sorted(THEORY.glob("[0-9]*.md"))}
    sources: dict[str, str] = {}

    def source(name: str) -> str | None:
        if name not in sources:
            path = ROOT / name
            if not path.is_file():
                return None
            sources[name] = path.read_text(encoding="utf-8")
        return sources[name]

    def check_ref(where: str, file: str, name: str) -> None:
        text = source(file)
        if text is None:
            errors.append(f"{where}: {file} does not exist")
        elif not re.search(rf"\b{re.escape(name)}\s*\(", text):
            errors.append(f"{where}: {name} is not defined in {file}")
        elif file.startswith("tests/") and name.startswith("test_") and f"RUN({name})" not in text:
            errors.append(f"{where}: {name} is defined in {file} but never run")

    rows = {}
    for line in index.splitlines():
        m = ROW.match(line)
        if m:
            rows[m.group(1)] = {"page": m.group(3), "figure": m.group(4), "code": m.group(5),
                                "test": m.group(6)}
    if not rows:
        errors.append("docs/theory/README.md: coverage table not found")

    sections = {}
    for name, text in pages.items():
        for m in SECTION.finditer(text):
            end = text.find("\n## ", m.end())
            sections[m.group(1)] = (name, text[m.end(): end if end >= 0 else len(text)])

    for sid in sorted(set(rows) | set(sections)):
        if sid not in rows:
            errors.append(f"{sid}: has a section but is missing from the coverage table")
            continue
        if sid not in sections:
            errors.append(f"{sid}: is in the coverage table but has no section")
            continue
        page, body = sections[sid]
        row = rows[sid]
        if row["page"] != page:
            errors.append(f"{sid}: the table points to {row['page']}, the section is in {page}")
        images = IMAGE.findall(body)
        mermaid = "```mermaid" in body
        if not images and not mermaid:
            errors.append(f"{sid}: no figure (neither an image nor a mermaid diagram)")
        for image in images:
            if not (THEORY / image).is_file():
                errors.append(f"{sid}: figure {image} does not exist (run make theory-figs)")
        for figure in re.findall(r"`(figures/[^`]+)`", row["figure"]):
            if figure not in images:
                errors.append(f"{sid}: the table lists {figure}, the section does not show it")
        if "mermaid" in row["figure"] and not mermaid:
            errors.append(f"{sid}: the table says mermaid, the section has none")
        positions = [body.find(f"**{part}") for part in PARTS]
        if min(positions) < 0 or positions != sorted(positions):
            errors.append(f"{sid}: needs {', '.join(PARTS)} in this order")
        for column in ("code", "test"):
            refs = REF.findall(row[column])
            if not refs:
                errors.append(f"{sid}: the {column} cell has no `file#name` reference")
            for file, name in refs:
                check_ref(sid, file, name)

    for name, text in {**pages, "README.md": index}.items():
        for target in LINK.findall(text):
            if "://" not in target and not (THEORY / target).exists():
                errors.append(f"{name}: broken link {target}")

    for figure in sorted((THEORY / "figures").glob("*.svg")):
        svg = figure.read_text(encoding="utf-8")
        if '<clipPath id="plot">' in svg and covered_by_legend(svg) is not False:
            errors.append(f"figures/{figure.name}: the legend is missing or covers a curve or a dot")

    referenced = {name for _, name in REF.findall(index)}
    for file, name in REF.findall(index):
        check_ref("README.md", file, name)
    for header in sorted((ROOT / "src").glob("*.h")):
        for fn in PROTOTYPE.findall(header.read_text(encoding="utf-8")):
            if fn not in referenced:
                errors.append(f"src/{header.name}: public function {fn} is in neither table")
    for test_file in sorted((ROOT / "tests").glob("test_*.c")):
        for test in re.findall(r"RUN\((\w+)\)", test_file.read_text(encoding="utf-8")):
            if test not in referenced and f"`{test}`" not in index:
                errors.append(f"tests/{test_file.name}: {test} is not in the handbook")

    if errors:
        sys.stdout.write("\n".join(errors) + "\n")
        sys.stdout.write(f"theory-check: {len(errors)} problem(s)\n")
        return 1
    figures = len(list((THEORY / "figures").glob("*.svg")))
    sys.stdout.write(f"theory-check: OK ({len(rows)} statements, each with a figure; {figures} "
                     f"generated figures; {len(referenced)} functions and tests referenced)\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
