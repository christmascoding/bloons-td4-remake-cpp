"""
show_bloon_states.py
--------------------
Build a visual sheet of bloon base/state graphics and generate a code-call report
showing whether glue overlay sprites are referenced by runtime code.

Run from project root:
    python tools/show_bloon_states.py
"""

from __future__ import annotations

import os
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable

from PIL import Image, ImageDraw, ImageFont


# ---------------------------------------------------------------------------
# Paths / config
# ---------------------------------------------------------------------------

PROJECT_ROOT = Path(__file__).resolve().parent.parent
ASSETS_DIR = PROJECT_ROOT / "assets"
BLOONS_DIR = ASSETS_DIR / "Bloons"
EFFECTS_DIR = ASSETS_DIR / "Effects"
SRC_DIR = PROJECT_ROOT / "src"

OUTPUT_IMAGE = PROJECT_ROOT / "tools" / "bloon_states_preview.png"
OUTPUT_REPORT = PROJECT_ROOT / "tools" / "bloon_state_report.txt"

BLOON_TYPES: list[tuple[str, str]] = [
    ("Red", "Bloon_1"),
    ("Blue", "Bloon_2"),
    ("Green", "Bloon_3"),
    ("Yellow", "Bloon_4"),
    ("Pink", "Bloon_5"),
    ("Black", "Bloon_6"),
    ("White", "Bloon_7"),
    ("Zebra", "Bloon_8"),
    ("Rainbow", "Bloon_9"),
    ("Ceramic", "Bloon_10"),
    ("MOAB", "Bloon_14"),
]

STATE_COLUMNS = [
    "Frame1 Base",
    "Frame2 Glued",
    "Frame3 Frozen",
    "Frame4 Glued+Frozen",
    "Frame5 Pop1",
    "Frame6 Pop2",
]

# Candidate overlay directories (first existing one will be used)
GLUE_OVERLAY_CANDIDATES = [
    EFFECTS_DIR / "balloon_glue_overlay",
    EFFECTS_DIR / "bloonstd4_fla_glue12_679",
    EFFECTS_DIR / "bloonstd4_fla_glue9_42",
]

FREEZE_OVERLAY_CANDIDATES = [
    EFFECTS_DIR / "balloon_freeze_overlay_2",
    EFFECTS_DIR / "balloon_freeze_overlay_3",
    EFFECTS_DIR / "balloon_freze_overlay_1",
]

SEARCH_TERMS = [
    "balloon_glue_overlay",
    "bloonstd4_fla_glue",
    "glue_overlay",
    "assets/Effects",
    "isSlowed()",
    "sprite.setColor(sf::Color(255, 230, 80))",
    "target->slow(",
    "slowAllInRadius(",
]


# ---------------------------------------------------------------------------
# Helpers
# ---------------------------------------------------------------------------


def pick_font(size: int) -> ImageFont.FreeTypeFont | ImageFont.ImageFont:
    candidates = [
        "arial.ttf",
        "Arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    ]
    for path in candidates:
        try:
            return ImageFont.truetype(path, size)
        except OSError:
            continue
    return ImageFont.load_default()


def load_png(path: Path) -> Image.Image | None:
    if not path.is_file():
        return None
    try:
        return Image.open(path).convert("RGBA")
    except Exception:
        return None


def first_png_in_dir(folder: Path) -> Image.Image | None:
    if not folder.is_dir():
        return None
    files = sorted(p for p in folder.iterdir() if p.is_file() and p.suffix.lower() == ".png")
    if not files:
        return None
    return load_png(files[0])


def fit(img: Image.Image, max_w: int, max_h: int, allow_upscale: bool = False) -> Image.Image:
    w, h = img.size
    scale = min(max_w / w, max_h / h)
    if not allow_upscale:
        scale = min(scale, 1.0)
    new_w = max(1, int(w * scale))
    new_h = max(1, int(h * scale))
    return img.resize((new_w, new_h), Image.Resampling.LANCZOS)


def tint_rgba(img: Image.Image, color: tuple[int, int, int], strength: float) -> Image.Image:
    base = img.convert("RGBA")
    alpha_mask = base.getchannel("A")
    overlay_alpha = max(0, min(255, int(255 * strength)))
    overlay = Image.new("RGBA", base.size, (color[0], color[1], color[2], overlay_alpha))
    result = Image.alpha_composite(base, overlay)
    result.putalpha(alpha_mask)
    return result


def overlay_center(base: Image.Image, top: Image.Image) -> Image.Image:
    out = base.copy().convert("RGBA")
    top = top.convert("RGBA")
    bx, by = out.size
    tx, ty = top.size
    px = (bx - tx) // 2
    py = (by - ty) // 2
    out.alpha_composite(top, (px, py))
    return out


def placeholder(w: int, h: int, text: str) -> Image.Image:
    img = Image.new("RGBA", (w, h), (90, 90, 96, 255))
    d = ImageDraw.Draw(img)
    d.rectangle([2, 2, w - 3, h - 3], outline=(170, 170, 180), width=2)
    f = pick_font(12)
    bbox = d.textbbox((0, 0), text, font=f)
    tw = bbox[2] - bbox[0]
    th = bbox[3] - bbox[1]
    d.text(((w - tw) // 2, (h - th) // 2), text, font=f, fill=(220, 220, 220))
    return img


@dataclass
class CodeHit:
    file_path: Path
    line_no: int
    line_text: str


def find_code_hits(root: Path, terms: Iterable[str]) -> list[CodeHit]:
    hits: list[CodeHit] = []
    for path in root.rglob("*"):
        if path.suffix.lower() not in {".cpp", ".hpp", ".h"}:
            continue
        try:
            lines = path.read_text(encoding="utf-8", errors="ignore").splitlines()
        except Exception:
            continue
        for i, line in enumerate(lines, start=1):
            for term in terms:
                if term in line:
                    hits.append(CodeHit(path.relative_to(PROJECT_ROOT), i, line.strip()))
                    break
    return hits


# ---------------------------------------------------------------------------
# Rendering
# ---------------------------------------------------------------------------


def build_state_sheet() -> tuple[Image.Image, dict[str, str | int]]:
    missing_frames: list[str] = []

    cols = len(STATE_COLUMNS)
    rows = len(BLOON_TYPES)

    cell_w = 180
    cell_h = 180
    sprite_h = 125
    padding = 18
    header_h = 62

    canvas_w = padding * 2 + cols * cell_w
    canvas_h = padding * 2 + header_h + rows * cell_h

    canvas = Image.new("RGB", (canvas_w, canvas_h), (26, 28, 36))
    draw = ImageDraw.Draw(canvas)

    title_font = pick_font(20)
    header_font = pick_font(13)
    label_font = pick_font(13)

    title = "Bloon Frame Contract Preview (1=Base, 2=Glue, 3=Frozen, 4=Glue+Frozen, 5/6=Pop)"
    draw.text((padding, 8), title, font=title_font, fill=(255, 220, 110))

    for c, col_name in enumerate(STATE_COLUMNS):
        x = padding + c * cell_w
        y = padding + 40
        draw.rectangle([x + 2, y, x + cell_w - 4, y + 20], fill=(45, 50, 66))
        bbox = draw.textbbox((0, 0), col_name, font=header_font)
        tw = bbox[2] - bbox[0]
        draw.text((x + (cell_w - tw) // 2, y + 2), col_name, font=header_font, fill=(220, 225, 240))

    for r, (name, folder) in enumerate(BLOON_TYPES):
        row_y = padding + header_h + r * cell_h

        variants: list[Image.Image] = []
        for frame_idx in range(1, 7):
            img = load_png(BLOONS_DIR / folder / f"{frame_idx}.png")
            if img is None:
                missing_frames.append(f"{folder}/{frame_idx}.png")
                img = placeholder(96, 96, f"missing\n{folder}/{frame_idx}.png")
            variants.append(img)

        for c, variant in enumerate(variants):
            x = padding + c * cell_w
            y = row_y

            draw.rectangle([x + 2, y + 2, x + cell_w - 4, y + cell_h - 4], fill=(43, 45, 57), outline=(76, 80, 98))

            fitted = fit(variant, cell_w - 20, sprite_h - 10)
            fx = x + (cell_w - fitted.width) // 2
            fy = y + (sprite_h - fitted.height) // 2
            canvas.paste(fitted.convert("RGBA"), (fx, fy), fitted.convert("RGBA"))

            if c == 0:
                label = f"{name} ({folder})"
                bbox = draw.textbbox((0, 0), label, font=label_font)
                tw = bbox[2] - bbox[0]
                draw.text((x + (cell_w - tw) // 2, y + sprite_h + 6), label, font=label_font, fill=(210, 214, 228))

    meta = {
        "missing_frame_count": len(missing_frames),
        "missing_frame_list": "\n".join(missing_frames[:200]),
    }
    return canvas, meta


# ---------------------------------------------------------------------------
# Main
# ---------------------------------------------------------------------------


def main() -> None:
    sheet, meta = build_state_sheet()
    sheet.save(OUTPUT_IMAGE)

    hits = find_code_hits(SRC_DIR, SEARCH_TERMS)
    glue_asset_hits = [h for h in hits if "glue_overlay" in h.line_text or "bloonstd4_fla_glue" in h.line_text]

    report_lines: list[str] = []
    report_lines.append("Bloon State Report")
    report_lines.append("==================")
    report_lines.append("")
    report_lines.append(f"Preview image: {OUTPUT_IMAGE.relative_to(PROJECT_ROOT)}")
    report_lines.append("Preview mode: direct bloon frame display (1..6), no synthetic tint compositing")
    report_lines.append(f"Missing frame files detected: {meta['missing_frame_count']}")
    if meta["missing_frame_count"]:
        report_lines.append("Sample missing frame files (max 200):")
        report_lines.append(str(meta["missing_frame_list"]))
    report_lines.append("")
    report_lines.append("Runtime glue sprite call-site scan")
    report_lines.append("----------------------------------")

    if not glue_asset_hits:
        report_lines.append("No runtime code references to glue overlay asset paths were found.")
        report_lines.append("Current glued visual appears to be tint/state-based, not overlay-sprite based.")
    else:
        report_lines.append("Found possible glue overlay references:")
        for h in glue_asset_hits:
            report_lines.append(f"  - {h.file_path}:{h.line_no} :: {h.line_text}")

    report_lines.append("")
    report_lines.append("Relevant state/tint calls")
    report_lines.append("-------------------------")
    for h in hits[:120]:
        report_lines.append(f"  - {h.file_path}:{h.line_no} :: {h.line_text}")

    OUTPUT_REPORT.write_text("\n".join(report_lines), encoding="utf-8")

    print(f"Saved: {OUTPUT_IMAGE}")
    print(f"Saved: {OUTPUT_REPORT}")
    if not glue_asset_hits:
        print("[Result] No glue overlay sprite call sites found in runtime code.")
    else:
        print(f"[Result] Found {len(glue_asset_hits)} possible glue overlay call sites.")


if __name__ == "__main__":
    main()
