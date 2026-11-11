"""Optional reference material added to the first prompt.

Put .md or .txt files in reference/, named after a component type or always.md.
"""

from pathlib import Path

import config


def available() -> list[Path]:
    folder = Path(config.REFERENCE_DIR)
    if not folder.exists():
        return []
    return sorted(p for p in folder.iterdir() if p.suffix.lower() in (".md", ".txt"))


def notes_for(case) -> str:
    """Reference text relevant to one case, or an empty string when disabled."""
    if not config.REFERENCE_ENABLED:
        return ""

    kinds = {part.kind for part in case.components} | {"arduino-mega", "always"}
    chosen = [path for path in available() if path.stem in kinds]
    if not chosen:
        return ""

    blocks = []
    for path in chosen:
        body = path.read_text(encoding="utf-8").strip()
        if body:
            blocks.append(f"--- {path.stem}\n{body}")
    if not blocks:
        return ""
    return "### Reference\n" + "\n\n".join(blocks) + "\n"


def describe() -> str:
    """One line for the interface, so it is obvious whether this is on."""
    if not config.REFERENCE_ENABLED:
        return "off"
    found = available()
    return f"on, {len(found)} file(s) in {Path(config.REFERENCE_DIR).name}/"
