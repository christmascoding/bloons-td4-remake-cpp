"""
show_all_bloon_textures.py
--------------------------
Generate an exhaustive gallery of bloon-related textures so you can inspect
all base bloon frames and all potential state/overlay textures (glue/freeze/etc).

Outputs:
  - tools/bloon_texture_gallery.html
  - tools/bloon_texture_index.csv

Run from project root:
  python tools/show_all_bloon_textures.py
"""

from __future__ import annotations

import csv
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable


PROJECT_ROOT = Path(__file__).resolve().parent.parent
ASSETS_DIR = PROJECT_ROOT / "assets"
TOOLS_DIR = PROJECT_ROOT / "tools"

OUTPUT_HTML = TOOLS_DIR / "bloon_texture_gallery.html"
OUTPUT_CSV = TOOLS_DIR / "bloon_texture_index.csv"

BASE_ROOTS = [
    ASSETS_DIR / "Bloons",
]

STATE_ROOTS = [
    ASSETS_DIR / "Effects",
    ASSETS_DIR / "Misc",
]

# Keywords for state/overlay candidate discovery in Effects/Misc paths
KEYWORDS = [
    "bloon",
    "balloon",
    "glue",
    "freeze",
    "frozen",
    "overlay",
    "moab",
    "ceramic",
    "zebra",
    "rainbow",
]

IMG_EXTS = {".png", ".jpg", ".jpeg", ".webp"}


@dataclass(frozen=True)
class Entry:
    rel_path: str
    category: str
    reason: str


def iter_images(root: Path) -> Iterable[Path]:
    if not root.exists():
        return
    for p in root.rglob("*"):
        if p.is_file() and p.suffix.lower() in IMG_EXTS:
            yield p


def classify_state_asset(path: Path) -> tuple[bool, str]:
    text = str(path.relative_to(PROJECT_ROOT)).lower().replace("\\", "/")
    hits = [kw for kw in KEYWORDS if kw in text]
    if not hits:
        return False, ""
    return True, ",".join(sorted(set(hits)))


def collect_entries() -> list[Entry]:
    seen: set[str] = set()
    out: list[Entry] = []

    # 1) Include all bloon base textures (every frame)
    for root in BASE_ROOTS:
        for img in iter_images(root):
            rel = img.relative_to(PROJECT_ROOT).as_posix()
            if rel in seen:
                continue
            seen.add(rel)
            out.append(Entry(rel, "base_bloon", "under_assets/Bloons"))

    # 2) Include all state/overlay candidates from Effects + Misc by keyword
    for root in STATE_ROOTS:
        for img in iter_images(root):
            include, reason = classify_state_asset(img)
            if not include:
                continue
            rel = img.relative_to(PROJECT_ROOT).as_posix()
            if rel in seen:
                continue
            seen.add(rel)
            out.append(Entry(rel, "state_or_overlay_candidate", reason))

    # Sort for deterministic output
    out.sort(key=lambda e: (e.category, e.rel_path))
    return out


def write_csv(entries: list[Entry]) -> None:
    with OUTPUT_CSV.open("w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["relative_path", "category", "reason", "parent_folder", "filename"])
        for e in entries:
            p = Path(e.rel_path)
            w.writerow([e.rel_path, e.category, e.reason, p.parent.as_posix(), p.name])


def to_img_src(rel_path: str) -> str:
    # HTML sits in tools/, so image source must be relative from tools/ to project root.
    return "../" + rel_path


def write_html(entries: list[Entry]) -> None:
    base_entries = [e for e in entries if e.category == "base_bloon"]
    state_entries = [e for e in entries if e.category == "state_or_overlay_candidate"]

    # Group by folder for easier inspection
    by_folder: dict[str, list[Entry]] = {}
    for e in entries:
        folder = str(Path(e.rel_path).parent).replace("\\", "/")
        by_folder.setdefault(folder, []).append(e)

    for lst in by_folder.values():
        lst.sort(key=lambda e: e.rel_path)

    folder_items = sorted(by_folder.items(), key=lambda kv: kv[0])

    html = []
    html.append("<!doctype html>")
    html.append("<html lang='en'><head><meta charset='utf-8'>")
    html.append("<meta name='viewport' content='width=device-width, initial-scale=1'>")
    html.append("<title>Bloon Texture Gallery</title>")
    html.append("<style>")
    html.append("body{font-family:Segoe UI,Arial,sans-serif;background:#1d2230;color:#e8ecff;margin:0;padding:20px;}")
    html.append("h1{margin:0 0 10px;color:#ffd36a;font-size:28px}")
    html.append("h2{margin:28px 0 8px;color:#c3d2ff}")
    html.append("p,li{color:#b8c3ea}")
    html.append(".meta{background:#2a3145;border:1px solid #3a4461;border-radius:10px;padding:12px;margin:14px 0 20px}")
    html.append(".search{margin:10px 0 18px}")
    html.append("input{width:100%;max-width:640px;padding:10px 12px;border-radius:8px;border:1px solid #4e5a7d;background:#21283a;color:#e8ecff}")
    html.append("details{margin:12px 0;background:#252c3f;border:1px solid #394462;border-radius:10px;padding:8px 10px}")
    html.append("summary{cursor:pointer;color:#d7e1ff;font-weight:600}")
    html.append(".grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(160px,1fr));gap:10px;margin-top:10px}")
    html.append(".card{background:#1f2536;border:1px solid #3a4564;border-radius:10px;padding:8px;display:flex;flex-direction:column;gap:6px}")
    html.append(".card img{width:100%;height:120px;object-fit:contain;background:#131827;border-radius:6px}")
    html.append(".file{font-size:12px;line-height:1.3;color:#c8d3ff;word-break:break-word}")
    html.append(".reason{font-size:11px;color:#9fb2ef}")
    html.append(".hidden{display:none !important}")
    html.append("</style></head><body>")

    html.append("<h1>Bloon Texture Gallery (Exhaustive)</h1>")
    html.append("<div class='meta'>")
    html.append(f"<div>Total textures listed: <b>{len(entries)}</b></div>")
    html.append(f"<div>Base bloon textures: <b>{len(base_entries)}</b></div>")
    html.append(f"<div>State/overlay candidates: <b>{len(state_entries)}</b></div>")
    html.append("<div>This gallery includes all files under assets/Bloons and keyword-matched files under assets/Effects + assets/Misc.</div>")
    html.append("</div>")

    html.append("<div class='search'><input id='q' type='text' placeholder='Filter by path/keyword (e.g. glue, freeze, Bloon_10, overlay)'></div>")

    html.append("<h2>Folders</h2>")

    for folder, folder_entries in folder_items:
        html.append(f"<details open data-folder='{folder}'>")
        html.append(f"<summary>{folder} ({len(folder_entries)})</summary>")
        html.append("<div class='grid'>")
        for e in folder_entries:
            src = to_img_src(e.rel_path)
            # searchable text
            search_blob = f"{e.rel_path} {e.reason} {e.category}".lower()
            html.append(f"<div class='card' data-search='{search_blob}'>")
            html.append(f"<img loading='lazy' src='{src}' alt='{e.rel_path}'>")
            html.append(f"<div class='file'>{e.rel_path}</div>")
            html.append(f"<div class='reason'>{e.category} | {e.reason}</div>")
            html.append("</div>")
        html.append("</div></details>")

    html.append("<script>")
    html.append("const q=document.getElementById('q');")
    html.append("q.addEventListener('input',()=>{const t=q.value.trim().toLowerCase();")
    html.append("document.querySelectorAll('.card').forEach(c=>{const ok=!t||c.dataset.search.includes(t);c.classList.toggle('hidden',!ok);});")
    html.append("});")
    html.append("</script>")

    html.append("</body></html>")

    OUTPUT_HTML.write_text("\n".join(html), encoding="utf-8")


def main() -> None:
    entries = collect_entries()
    write_csv(entries)
    write_html(entries)

    print(f"Saved: {OUTPUT_HTML}")
    print(f"Saved: {OUTPUT_CSV}")
    print(f"Total listed textures: {len(entries)}")


if __name__ == "__main__":
    main()
