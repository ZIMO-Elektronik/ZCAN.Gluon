import functools
import pathlib
import re
import subprocess

from sphinx.util import logging

DOCS = pathlib.Path(__file__).parent
SRC = DOCS.parent / "src"
INCLUDE = DOCS.parent / "include"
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


# Spec page: a collapsed "Gluon code" block under each frame heading, and a side
# panel with the typedefs that code uses. A function joins a frame through an ID
# in the comment right above it: "@brief [0x00.0x04] ...". Frames without a spec
# heading get their blocks at the end of the deviations page.
FRAME_ID = re.compile(r"\\?\[0x([0-9A-F]{2})\.0x([0-9A-F]{2})\\?\]", re.IGNORECASE)
COMMON_TYPES = {"zcan_msg", "zcan_reader"}  # every frame uses them; the panel leaves them out
GROUP_CMD_ENUM = re.compile(r"zcan_[a-z]+_cmd")  # e.g. zcan_veh_cmd: all cmds of a group, left out too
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


@functools.cache
def read_typedefs():
    """Type name -> (header name, typedef text with the doc comment above it)"""
    types = {}
    for path in sorted(INCLUDE.glob("*.h")):
        lines = path.read_text(encoding="utf-8").splitlines()
        for i, line in enumerate(lines):
            if not line.startswith("typedef"):
                continue
            start = i
            while start and lines[start - 1].startswith(("/*", " *")):
                start -= 1
            one_liner = line.endswith(";")  # also a plain alias: typedef uint16_t x;
            end = i if one_liner else next(j for j in range(i, len(lines)) if lines[j].startswith("}"))
            name = re.search(r"(\w+);$", lines[end])[1]
            types[name] = (path.name, "\n".join(lines[start : end + 1]))
    return types


def hidden_type(name):
    return name in COMMON_TYPES or GROUP_CMD_ENUM.fullmatch(name) is not None


def frame_types(functions):
    """Typedefs the functions name, then every typedef those name, e.g. the enum of
    a uint8_t field. zcan_msg.h types go last, because every frame uses them."""
    types = read_typedefs()

    def named_in(text):
        return [word for word in re.findall(r"\w+", text) if word in types and not hidden_type(word)]

    used = list(dict.fromkeys(name for _, text in functions for name in named_in(text)))
    for name in used:  # the list grows while the loop runs, until no new name turns up
        used += [new for new in dict.fromkeys(named_in(types[name][1])) if new not in used]
    return sorted(used, key=lambda name: types[name][0] == "zcan_msg.h")


def wrapped_c_code(open_tag, close_tag, c_code):
    return ["", open_tag, "", "```c", c_code, "```", "", close_tag]


def frame_blocks(functions, side_panel=True):
    """Side panel (wide screens), collapsed code, collapsed types (narrow screens,
    and every screen without a side panel)"""
    files = ", ".join(dict.fromkeys(f"src/{name}" for name, _ in functions))
    code = "\n\n".join(text for _, text in functions)
    types = read_typedefs()
    type_text = "\n\n".join(types[name][1] for name in frame_types(functions))
    code_summary = f'<details class="gluon-code"><summary>Gluon code: {files}</summary>'
    lines = wrapped_c_code(code_summary, "</details>", code)
    if type_text:
        panel = wrapped_c_code('<aside class="gluon-types">', "</aside>", type_text) if side_panel else []
        lines = (
            panel
            + lines
            + wrapped_c_code('<details class="gluon-types-inline"><summary>Gluon types</summary>', "</details>", type_text)
        )
    return lines


def add_spec_code(markdown, code):
    lines, shown = [], set()
    for line in markdown.splitlines():
        lines.append(line)
        if line.startswith("#"):
            for frame in frame_ids(line):
                if frame in code and frame not in shown:  # first heading only; the appendix repeats IDs
                    lines += frame_blocks(code[frame])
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
        lines += ["", f"### {titles.get(frame, frame)}"] + frame_blocks(code[frame], side_panel=False)  # sections too short for a panel
    return lines


def add_frame_code(app, docname, source):
    if docname not in ("spec", "deviations"):
        return
    for path in [*SRC.glob("*.c"), *INCLUDE.glob("*.h")]:
        app.env.note_dependency(str(path))  # rebuild the page when the code changes
    add_code = add_spec_code if docname == "spec" else add_deviation_code
    source[0] = "\n".join(add_code(source[0], collect_frame_code()))


def setup(app):
    app.connect("source-read", add_frame_code)
