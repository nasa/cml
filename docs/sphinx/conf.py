# Copyright 2026 National Aeronautics and Space Administration
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

# Configuration file for the Sphinx documentation builder.
#
# For the full list of built-in configuration values, see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html
import os
import re

_CONF_DIR = os.path.abspath(os.path.dirname(__file__))
_CML_HOME = os.path.abspath(os.path.join(_CONF_DIR, "..", ".."))
_toplevel_cmake_lists = os.path.join(_CML_HOME, "CMakeLists.txt")

def _get_dependency_minimum_versions():
    """Read the minimum versions of dependencies from our CMakeLists.txt file."""
    with open(_toplevel_cmake_lists) as f:
            cmake_content = f.read()

    pattern = re.compile(
        r"""find_package\s*\(\s*
            (?P<name>\w+)
            \s+
            (?P<version>\d+(?:\.\d+)*)
        """,
        re.VERBOSE,
    )
    versions = {}
    for match in pattern.finditer(cmake_content):
        versions[match.group("name")] = match.group("version")
    return versions

# -- Project information -----------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#project-information

project = "The Common Model Library"
copyright = "%Y, National Aeronautics and Space Administration"

author = ""

# -- General configuration ---------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#general-configuration

extensions = [
    "breathe",
    "matplotlib.sphinxext.plot_directive",
    "sphinx.ext.graphviz",
    "sphinx_design"
]

# Render plots as SVG.
plot_formats = ["svg"]

# Removes the "Source code" and "svg"/"png" download links under plots.
plot_html_show_source_link = False
plot_html_show_formats = False

# Number figures.
numfig = True
numfig_format = {
    "figure": "Figure %s:",
    "table": "Table %s:"
}

templates_path = ["_templates"]
exclude_patterns = ["_build", "Thumbs.db", ".DS_Store"]

# Necessary for labeling a system of equations with a single equation number.
mathjax3_config = {
    "tex": {"tags": "ams"}
}

# -- Breathe configuration ---------------------------------------------------
# Breathe is our link between the Doxygen-generated XML data for the source
# code and the Sphinx documentation generator.
breathe_default_project = "CML"
smartquotes = False
breathe_show_include = True

# -- Graphviz configuration --------------------------------------------------
# Breathe hands Doxygen's inheritance graphs to sphinx.ext.graphviz as dot
# source. SVG keeps them legible at any zoom level; the default is PNG.
graphviz_output_format = "svg"

# -- Options for HTML output -------------------------------------------------
# https://www.sphinx-doc.org/en/master/usage/configuration.html#options-for-html-output

html_theme = "sphinx_book_theme"
html_theme_options = {
    "collapse_navigation": False,
    "search_as_you_type": True,
    "pygments_light_style": "tango",
    "pygments_dark_style":  "monokai",
    "repository_url": "https://github.com/nasa/cml",
    "use_repository_button": True,
    "use_issues_button": True,
    "announcement": (
        "⚠️ The transition to GitHub Pages is in-progress. Some model documentation "
        "will not be available via this webpage, but is present in the respective "
        "model docs folder. ⚠️"
    )
}
html_context = {
    "default_mode": "light",  # Light mode looks better with equations.
}
html_static_path = ["_static"]
html_js_files = ["trickunits.js"]
html_css_files = ["trickunits.css", "cml_theme.css"]

_dependency_min_versions = _get_dependency_minimum_versions()
_trick_minimum_version = _dependency_min_versions["Trick"]
_jeod_minimum_version = _dependency_min_versions["JEOD"]

rst_epilog = f"""
.. |TrickVersionRequired| replace:: {_trick_minimum_version}
.. |JEODVersionRequired| replace:: {_jeod_minimum_version}
"""

def _mark_plot_labels(app, document):
    """Move labels from the plot directive's ``only`` wrapper onto its figure.

    matplotlib's own hook only recognizes ``html_only``/``latex_only`` nodes,
    but the plot directive now emits ``only`` nodes, so :numref: can't find
    the figure.
    """
    from sphinx import addnodes
    env = app.env
    for name, explicit in document.nametypes.items():
        if not explicit:
            continue
        labelid = document.nameids[name]
        if labelid is None:
            continue
        node = document.ids[labelid]
        if not isinstance(node, addnodes.only):
            continue
        for fig in node.findall(lambda n: n.tagname == "figure"):
            caption = next((c for c in fig if c.tagname == "caption"), None)
            node["ids"].remove(labelid)
            node["names"].remove(name)
            fig["ids"].append(labelid)
            fig["names"].append(name)
            document.ids[labelid] = fig
            env.domaindata["std"]["labels"][name] = (
                env.docname, labelid, caption.astext() if caption else name)
            env.domaindata["std"]["anonlabels"][name] = (env.docname, labelid)
            break


def setup(app):
    app.connect("doctree-read", _mark_plot_labels)
