import functools
import pathlib
import re
import subprocess

from sphinx.util import logging

DOCS = pathlib.Path(__file__).parent
SRC = DOCS.parent / "src"
DOXYGEN_OUT = DOCS.parent / "build" / "docs" / "doxygen"  # = OUTPUT_DIRECTORY in Doxyfile

project = "ZCAN.Gluon"
copyright = "2026, ZIMO Elektronik"

extensions = ["myst_parser", "breathe"]
exclude_patterns = ["_build"]
html_theme = "sphinx_rtd_theme"
html_static_path = ["_static"]
html_css_files = ["zimo.css"]  # retro ZIMO website look
html_extra_path = ["Zimo CAN Protokoll 4.42.pdf"]  # served as-is, linked from spec.md
suppress_warnings = ["myst.header"]  # spec.md keeps the Word heading levels, which skip some

breathe_projects = {"gluon": str(DOXYGEN_OUT / "xml")}
breathe_default_project = "gluon"
breathe_domain_by_extension = {"h": "c"}

# Doxygen runs on every Sphinx build so the API pages always match the headers;
# it does not create missing parent directories itself
DOXYGEN_OUT.mkdir(parents=True, exist_ok=True)
subprocess.run(["doxygen", "Doxyfile"], cwd=DOCS, check=True)


# Spec page: a collapsed "Gluon code" block under each frame heading. A function
# joins a frame through an ID in the comment right above it: "@brief [0x00.0x04] ..."
# Frames without a spec heading get their block at the end of the deviations page.
FRAME_ID = re.compile(r"\\?\[0x([0-9A-F]{2})\.0x([0-9A-F]{2})\\?\]", re.IGNORECASE)
logger = logging.getLogger(__name__)


def frame_ids(text):
    return [f"0x{grp.upper()}.0x{cmd.upper()}" for grp, cmd in FRAME_ID.findall(text)]


def heading_frame_ids(markdown):
    return {frame for line in markdown.splitlines() if line.startswith("#") for frame in frame_ids(line)}


def read_functions(path):
    """Yield (line number, frame IDs of the comment block above, function text).
    clang-format style: a function starts in column 0 and ends with "}" in column 0."""
    lines = path.read_text(encoding="utf-8").splitlines()
    ids, i = [], 0
    while i < len(lines):
        line = lines[i]
        if line.startswith(("/*", " *", "//")):
            ids += frame_ids(line)
        elif line[:1].strip() and line[0] not in "#}":
            one_liner = line.endswith("}")
            end = i if one_liner else next((j for j in range(i, len(lines)) if lines[j] == "}"), None)
            if end is None:
                logger.warning("src/%s:%d: no '}' in column 0 ends this function", path.name, i + 1)
                return
            yield i + 1, ids, "\n".join(lines[i : end + 1])
            ids, i = [], end
        else:
            ids = []  # a blank line or #include ends the comment block
        i += 1


@functools.cache  # spec and deviations both use it; warn once
def collect_frame_code():
    """Frame ID -> [(file name, function text)], in file order"""
    code = {}
    for path in sorted(SRC.glob("*.c")):
        functions = list(read_functions(path))
        if not any(ids for _, ids, _ in functions):
            continue  # a file without frames, e.g. zcan_msg.c
        for line_number, ids, text in functions:
            if not ids:
                logger.warning("src/%s:%d: function has no frame tag", path.name, line_number)
            for frame in ids:
                code.setdefault(frame, []).append((path.name, text))
    if not code:
        logger.warning("no frame tags found in src/*.c")
    return code


def code_block(functions):
    files = ", ".join(dict.fromkeys(f"src/{name}" for name, _ in functions))
    body = "\n\n".join(text for _, text in functions)
    summary = f'<details class="gluon-code"><summary>Gluon code: {files}</summary>'
    return ["", summary, "", "```c", body, "```", "", "</details>"]


def add_spec_code(markdown, code):
    lines, shown = [], set()
    for line in markdown.splitlines():
        lines.append(line)
        if line.startswith("#"):
            for frame in frame_ids(line):
                if frame in code and frame not in shown:  # first heading only; the appendix repeats IDs
                    lines += code_block(code[frame])
                    shown.add(frame)
    return lines


def add_deviation_code(markdown, code):
    """Append the code of frames without a spec heading. Title = first cell of the frame's row."""
    titles = {}
    for line in markdown.splitlines():
        first_cell = line.split("|")[1].strip() if line.startswith("|") else ""
        for frame in frame_ids(first_cell):
            titles.setdefault(frame, first_cell)
    in_spec = heading_frame_ids((DOCS / "spec.md").read_text(encoding="utf-8"))
    lines = markdown.splitlines()
    missing = sorted(frame for frame in code if frame not in in_spec)
    if missing:
        lines += ["", "## Code for frames without a spec heading"]
    for frame in missing:
        if frame not in titles:
            logger.warning("frame %s is tagged in src/ but has no spec heading and no deviations row", frame)
        lines += ["", f"### {titles.get(frame, frame)}"] + code_block(code[frame])
    return lines


def add_frame_code(app, docname, source):
    if docname not in ("spec", "deviations"):
        return
    for path in SRC.glob("*.c"):
        app.env.note_dependency(str(path))  # rebuild the page when the code changes
    add_code = add_spec_code if docname == "spec" else add_deviation_code
    source[0] = "\n".join(add_code(source[0], collect_frame_code()))


def setup(app):
    app.connect("source-read", add_frame_code)
