# SPDX-License-Identifier: GPL-3.0-or-later
# CCNerdScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
# Generates TERMS.md (the readable term list) from data/terms.txt.
import os

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "..", "data", "terms.txt")
OUT = os.path.join(HERE, "..", "TERMS.md")


def split_fields(line):
    out, cur, i = [], "", 0
    while i < len(line):
        if line[i] == "\\" and i + 1 < len(line) and line[i + 1] == "|":
            cur += "|"
            i += 2
            continue
        if line[i] == "|":
            out.append(cur.strip())
            cur = ""
        else:
            cur += line[i]
        i += 1
    out.append(cur.strip())
    return out


def md(s):
    return s.replace("|", "\\|").replace("<", "&lt;").replace(">", "&gt;").replace("*", "\\*").replace("_", "\\_")


groups = []
for raw in open(SRC, encoding="utf-8"):
    line = raw.strip()
    if not line or line.startswith("#"):
        continue
    if line.startswith("@group"):
        f = split_fields(line[6:])
        groups.append((f[0], f[1] if len(f) > 1 else f[0], []))
        continue
    f = split_fields(line)
    term, long_form, text = (f[0], f[1], f[2]) if len(f) == 3 else (f[0], "", f[1])
    groups[-1][2].append((term, long_form, text))

total = sum(len(g[2]) for g in groups)
lines = [
    "# CCNerdScreenSaver - Term list",
    "",
    f"{total} built-in terms in {len(groups)} topics. Generated from `data/terms.txt` by `tools/make_terms_md.py`.",
    "",
    "## Topics",
    "",
]
for gid, name, terms in groups:
    anchor = name.lower().replace(" & ", "--").replace(" ", "-")
    lines.append(f"- [{name}](#{anchor}) ({len(terms)}) - id `{gid}`")
lines.append("")
for gid, name, terms in groups:
    lines += [f"## {name}", "", "| Term | Long form | Explanation |", "|---|---|---|"]
    for term, long_form, text in terms:
        lines.append(f"| **{md(term)}** | {md(long_form)} | {md(text)} |")
    lines.append("")

open(OUT, "w", encoding="utf-8", newline="\n").write("\n".join(lines))
print("written", OUT, total, "terms")
