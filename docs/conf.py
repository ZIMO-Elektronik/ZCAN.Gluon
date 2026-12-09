import pathlib
import subprocess

DOCS = pathlib.Path(__file__).parent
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
