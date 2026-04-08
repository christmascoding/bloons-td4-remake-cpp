"""
generate_hitmap.py  —  Regenerate a placement hit-map aligned to the visual map.

Convention (must match Map.cpp isLand / isWater):
  Transparent (A=0)       → open land  (towers can be placed here)
  Red   (255, 0, 0, 255)  → blocked    (bloon path / no placement)
  Blue  (0, 0, 255, 255)  → water      (water-only towers, e.g. Monkey Buccaneer)

Usage:
  python3 tools/generate_hitmap.py [MAP_ID] [--path-width N]

Examples:
  python3 tools/generate_hitmap.py 2
  python3 tools/generate_hitmap.py 2 --path-width 60
"""

import argparse
import sys
from pathlib import Path
from PIL import Image, ImageDraw


def load_waypoints(csv_path: Path) -> list[tuple[float, float]]:
    waypoints = []
    with csv_path.open() as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            parts = line.split(',')
            if len(parts) >= 2:
                try:
                    waypoints.append((float(parts[0]), float(parts[1])))
                except ValueError:
                    pass
    return waypoints


def generate(map_id: int, path_width: int) -> None:
    root = Path(__file__).parent.parent  # repo root

    vis_path = root / f"assets/Maps/maps_fullView/{map_id}.png"
    csv_path = root / f"assets/Maps/routes/{map_id}.csv"
    out_path = root / f"assets/Maps/hit_maps/{map_id}.png"

    if not vis_path.exists():
        sys.exit(f"Visual map not found: {vis_path}")
    if not csv_path.exists():
        sys.exit(f"Waypoint CSV not found: {csv_path}")

    vis = Image.open(vis_path).convert("RGBA")
    W, H = vis.size
    print(f"Visual map: {W}×{H}  ({vis_path.name})")

    # --- Start with a fully transparent canvas (= all land) ---
    hm = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    draw = ImageDraw.Draw(hm)

    # --- Mark water: detect teal/cyan pixels from the visual map ---
    # BTD4 water is roughly R<50, G>80, B>150
    vis_px = vis.load()
    hm_px  = hm.load()
    water_count = 0
    for y in range(H):
        for x in range(W):
            r, g, b, a = vis_px[x, y]
            if b > 150 and r < 50 and g > 80:
                hm_px[x, y] = (0, 0, 255, 255)
                water_count += 1
    print(f"Water pixels marked: {water_count}")

    # --- Mark bloon path: draw a thick red line along the waypoints ---
    waypoints = load_waypoints(csv_path)
    print(f"Waypoints loaded: {len(waypoints)}")

    if len(waypoints) >= 2:
        for i in range(len(waypoints) - 1):
            draw.line([waypoints[i], waypoints[i + 1]],
                      fill=(255, 0, 0, 255), width=path_width)
        # Round caps at each waypoint to fill corners
        r = path_width // 2
        for x, y in waypoints:
            draw.ellipse([(x - r, y - r), (x + r, y + r)],
                         fill=(255, 0, 0, 255))

    hm.save(out_path)
    print(f"Saved: {out_path}")
    print()
    print("If the red band doesn't perfectly cover the bloon track, re-run with")
    print(f"  python3 tools/generate_hitmap.py {map_id} --path-width <N>")
    print("and increase/decrease N (current: {path_width}).")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate a placement hit-map.")
    parser.add_argument("map_id", nargs="?", type=int, default=2,
                        help="Map ID (default: 2)")
    parser.add_argument("--path-width", type=int, default=50,
                        help="Width in pixels of the bloon-path red zone (default: 50)")
    args = parser.parse_args()
    generate(args.map_id, args.path_width)


if __name__ == "__main__":
    main()
