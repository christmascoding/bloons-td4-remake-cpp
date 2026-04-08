#!/usr/bin/env python3
"""
BTD Map Editor — quick-and-dirty hitmap + waypoint editor for Map 1.

Dependencies:  pip install pillow
Usage:         python tools/map_editor.py
               python tools/map_editor.py --map 2

Hotkeys:
  1 / 2 / 3 / 4  — switch mode
  Ctrl+Z          — undo last paint stroke
  Ctrl+S          — save both files
  Mouse-wheel     — adjust brush size (in paint modes)
  Right-click     — delete nearest waypoint (path mode)
"""

import tkinter as tk
from tkinter import messagebox
import os, sys, math, argparse
from PIL import Image, ImageTk, ImageDraw

# ---------------------------------------------------------------------------
BASE_DIR = os.path.join(os.path.dirname(__file__), "..", "assets", "Maps")
BASE_DIR = os.path.normpath(BASE_DIR)

# Hitmap colours the C++ engine recognises
COLOR_NO_TOWER = (255,   0,   0, 255)   # red  → isLand=false, isWater=false
COLOR_WATER    = (  0,   0, 255, 255)   # blue → isWater=true
COLOR_CLEAR    = (  0,   0,   0,   0)   # transparent → treated as land


# ---------------------------------------------------------------------------
class MapEditor:
    UNDO_LIMIT = 40

    def __init__(self, root, map_id: int = 1):
        self.root   = root
        self.map_id = map_id
        self.root.title(f"BTD Map Editor  —  Map {map_id}")
        self.root.geometry("1280x860")
        self.root.configure(bg="#1e1e1e")

        # View state
        self.scale     = 1.0
        self.offset    = (0.0, 0.0)

        # Interaction state
        self.drag_wp   = None    # index of waypoint being dragged
        self.last_pos  = None    # last image-space position while painting
        self.undo_stack: list[Image.Image] = []
        self._photo    = None    # keep reference so GC doesn't collect it

        # Control variables
        self.mode       = tk.StringVar(value="no_tower")
        self.brush_size = tk.IntVar(value=16)
        self.show_bg    = tk.BooleanVar(value=True)
        self.show_hm    = tk.BooleanVar(value=True)
        self.show_ref   = tk.BooleanVar(value=False)   # original-game hitmap as hint layer
        self.show_path  = tk.BooleanVar(value=True)
        self.hm_alpha   = tk.IntVar(value=180)
        self.ref_alpha  = tk.IntVar(value=80)

        self._load()
        self._build_ui()

        # Global hotkeys
        self.root.bind("<Control-z>", lambda _: self._undo())
        self.root.bind("<Control-s>", lambda _: self._save_all())
        for k, m in [("1","no_tower"),("2","water"),("3","clear"),("4","path")]:
            self.root.bind(k, lambda _, m=m: (self.mode.set(m), self._on_mode()))

    # ── Asset loading ────────────────────────────────────────────────────────

    def _load(self):
        mp  = os.path.join(BASE_DIR, "maps_fullView", f"{self.map_id}.png")
        hmp = os.path.join(BASE_DIR, "hit_maps",      f"{self.map_id}.png")
        rp  = os.path.join(BASE_DIR, "routes",        f"{self.map_id}.csv")

        if not os.path.exists(mp):
            raise FileNotFoundError(f"Map image not found: {mp}")

        self.map_img = Image.open(mp).convert("RGBA")
        self.iw, self.ih = self.map_img.size   # canonical coordinate space

        # We keep a *working* hitmap at the same resolution as the map image.
        # The C++ engine scales the hitmap itself, so any resolution is valid on export.
        if os.path.exists(hmp):
            hm = Image.open(hmp).convert("RGBA")
            if hm.size != (self.iw, self.ih):
                hm = hm.resize((self.iw, self.ih), Image.NEAREST)
            self.hm_img = hm
            # Keep a separate read-only copy as "reference" (shows original-game hit zones)
            self.ref_img = Image.open(hmp).convert("RGBA")
            if self.ref_img.size != (self.iw, self.ih):
                self.ref_img = self.ref_img.resize((self.iw, self.ih), Image.NEAREST)
        else:
            self.hm_img  = Image.new("RGBA", (self.iw, self.ih), COLOR_CLEAR)
            self.ref_img = None

        # Load waypoints (pixel coords relative to map image)
        self.waypoints: list[list[float]] = []
        if os.path.exists(rp):
            with open(rp) as f:
                for line in f:
                    line = line.strip()
                    if line and not line.startswith("#"):
                        parts = line.split(",")
                        if len(parts) >= 2:
                            try:
                                self.waypoints.append([float(parts[0]), float(parts[1])])
                            except ValueError:
                                pass

    # ── UI construction ──────────────────────────────────────────────────────

    def _build_ui(self):
        # ─── Sidebar ────────────────────────────────────────────────────────
        sb = tk.Frame(self.root, bg="#252526", width=230)
        sb.pack(side=tk.LEFT, fill=tk.Y)
        sb.pack_propagate(False)

        def sec(txt):
            tk.Label(sb, text=txt, bg="#3c3c3c", fg="#cccccc",
                     font=("Segoe UI", 8, "bold"), padx=8, pady=3,
                     anchor=tk.W).pack(fill=tk.X, pady=(8, 2))

        def lbl(txt, fg="#9d9d9d"):
            tk.Label(sb, text=txt, bg="#252526", fg=fg,
                     font=("Segoe UI", 8), anchor=tk.W, padx=12).pack(fill=tk.X)

        tk.Label(sb, text=f"BTD Map Editor  ·  Map {self.map_id}",
                 bg="#1e1e1e", fg="white",
                 font=("Segoe UI", 10, "bold"), pady=10).pack(fill=tk.X)

        # Paint modes
        sec("PAINT MODE")
        for txt, val in [
            ("1  No Tower Zone  (Red)",    "no_tower"),
            ("2  Water Tower Zone  (Blue)","water"),
            ("3  Erase",                   "clear"),
            ("4  Edit Bloon Path",         "path"),
        ]:
            tk.Radiobutton(sb, text=txt, variable=self.mode, value=val,
                           bg="#252526", fg="#cccccc", selectcolor="#094771",
                           activebackground="#252526", font=("Segoe UI", 8),
                           anchor=tk.W, padx=12,
                           command=self._on_mode).pack(fill=tk.X)

        # Brush
        sec("BRUSH SIZE  (scroll on canvas)")
        self._bs_lbl = tk.Label(sb, text=f"Size: {self.brush_size.get()}",
                                bg="#252526", fg="#cccccc",
                                font=("Segoe UI", 8), padx=12, anchor=tk.W)
        self._bs_lbl.pack(fill=tk.X)
        tk.Scale(sb, from_=1, to=100, orient=tk.HORIZONTAL,
                 variable=self.brush_size, bg="#252526", fg="#cccccc",
                 troughcolor="#3c3c3c", highlightthickness=0, showvalue=False,
                 command=lambda v: self._bs_lbl.config(text=f"Size: {v}")
                 ).pack(fill=tk.X, padx=8)

        # Visibility
        sec("LAYERS")
        for txt, var in [
            ("Show Map Background",    self.show_bg),
            ("Show Hitmap (editable)", self.show_hm),
            ("Show Original Hitmap",   self.show_ref),
            ("Show Bloon Path",        self.show_path),
        ]:
            tk.Checkbutton(sb, text=txt, variable=var, command=self._render,
                           bg="#252526", fg="#cccccc", selectcolor="#094771",
                           activebackground="#252526", font=("Segoe UI", 8),
                           anchor=tk.W, padx=12).pack(fill=tk.X)

        lbl("Working Hitmap Opacity:")
        tk.Scale(sb, from_=0, to=255, orient=tk.HORIZONTAL,
                 variable=self.hm_alpha, bg="#252526", fg="#cccccc",
                 troughcolor="#3c3c3c", highlightthickness=0,
                 command=lambda _: self._render()).pack(fill=tk.X, padx=8)

        lbl("Original Hitmap Opacity:")
        tk.Scale(sb, from_=0, to=255, orient=tk.HORIZONTAL,
                 variable=self.ref_alpha, bg="#252526", fg="#cccccc",
                 troughcolor="#3c3c3c", highlightthickness=0,
                 command=lambda _: self._render()).pack(fill=tk.X, padx=8)

        # Path tools
        sec("PATH TOOLS")
        tk.Button(sb, text="Clear All Waypoints", command=self._clear_path,
                  bg="#5a1d1d", fg="white", relief=tk.FLAT,
                  font=("Segoe UI", 8)).pack(fill=tk.X, padx=8, pady=2)

        # Undo
        sec("HISTORY")
        tk.Button(sb, text="Undo  (Ctrl+Z)", command=self._undo,
                  bg="#37373d", fg="#cccccc", relief=tk.FLAT,
                  font=("Segoe UI", 8)).pack(fill=tk.X, padx=8, pady=2)

        # Save
        sec("EXPORT")
        tk.Button(sb, text="Save Hitmap PNG",     command=self._save_hitmap,
                  bg="#37373d", fg="#cccccc", relief=tk.FLAT,
                  font=("Segoe UI", 8)).pack(fill=tk.X, padx=8, pady=2)
        tk.Button(sb, text="Save Waypoints CSV",  command=self._save_wps,
                  bg="#37373d", fg="#cccccc", relief=tk.FLAT,
                  font=("Segoe UI", 8)).pack(fill=tk.X, padx=8, pady=2)
        tk.Button(sb, text="Save Both  (Ctrl+S)", command=self._save_all,
                  bg="#0e639c", fg="white", relief=tk.FLAT,
                  font=("Segoe UI", 9, "bold")).pack(fill=tk.X, padx=8, pady=4)

        # Status / coords
        sec("INFO")
        self._status = tk.StringVar(value="Ready")
        self._coords = tk.StringVar(value="")
        self._wpinfo = tk.StringVar(value="")
        tk.Label(sb, textvariable=self._status, bg="#252526", fg="#9d9d9d",
                 font=("Segoe UI", 8), anchor=tk.W, padx=8,
                 wraplength=210, justify=tk.LEFT).pack(fill=tk.X)
        tk.Label(sb, textvariable=self._coords, bg="#252526", fg="#569cd6",
                 font=("Segoe UI", 8, "bold"), anchor=tk.W, padx=8).pack(fill=tk.X)
        tk.Label(sb, textvariable=self._wpinfo, bg="#252526", fg="#9d9d9d",
                 font=("Segoe UI", 8), anchor=tk.W, padx=8,
                 wraplength=210, justify=tk.LEFT).pack(fill=tk.X)

        tk.Label(sb,
                 text="\nPath mode:\n"
                      "  L-click empty area = add waypoint\n"
                      "  Drag waypoint = move it\n"
                      "  R-click waypoint = delete it\n\n"
                      "Hitmap colours:\n"
                      "  Red   = no tower placement\n"
                      "  Blue  = water towers only\n"
                      "  Clear = normal land (placeable)",
                 bg="#252526", fg="#5a5a5a", font=("Segoe UI", 7),
                 justify=tk.LEFT, anchor=tk.W, padx=8,
                 wraplength=210).pack(fill=tk.X, side=tk.BOTTOM, pady=6)

        # ─── Canvas ─────────────────────────────────────────────────────────
        self.cv = tk.Canvas(self.root, bg="#1a1a1a",
                            highlightthickness=0, cursor="crosshair")
        self.cv.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)

        self.cv.bind("<Configure>",       self._on_resize)
        self.cv.bind("<ButtonPress-1>",   self._on_press)
        self.cv.bind("<B1-Motion>",       self._on_drag)
        self.cv.bind("<ButtonRelease-1>", self._on_release)
        self.cv.bind("<ButtonPress-3>",   self._on_rclick)
        self.cv.bind("<Motion>",          self._on_move)
        self.cv.bind("<MouseWheel>",      self._on_wheel)

    # ── Coordinate helpers ───────────────────────────────────────────────────

    def _on_mode(self):
        self.cv.config(cursor="plus" if self.mode.get() == "path" else "crosshair")

    def _c2i(self, cx, cy):
        """Canvas pixel → image pixel (may be outside image bounds)."""
        return ((cx - self.offset[0]) / self.scale,
                (cy - self.offset[1]) / self.scale)

    def _i2c(self, ix, iy):
        """Image pixel → canvas pixel."""
        return (ix * self.scale + self.offset[0],
                iy * self.scale + self.offset[1])

    # ── Rendering ────────────────────────────────────────────────────────────

    def _on_resize(self, e):
        pad = 24
        sx = (e.width  - 2*pad) / self.iw
        sy = (e.height - 2*pad) / self.ih
        self.scale = min(sx, sy)
        dw = self.iw * self.scale
        dh = self.ih * self.scale
        self.offset = ((e.width - dw) / 2, (e.height - dh) / 2)
        self._render()

    def _apply_alpha(self, img: Image.Image, target_alpha: int) -> Image.Image:
        """Return a copy of img with per-pixel alpha scaled to target_alpha."""
        r, g, b, a = img.split()
        a = a.point(lambda v: int(v * target_alpha / 255) if v else 0)
        return Image.merge("RGBA", (r, g, b, a))

    def _render(self):
        w = self.cv.winfo_width()
        h = self.cv.winfo_height()
        if w < 2:
            return

        dw = int(self.iw * self.scale)
        dh = int(self.ih * self.scale)

        # Background
        if self.show_bg.get():
            comp = self.map_img.resize((dw, dh), Image.LANCZOS).copy()
        else:
            comp = Image.new("RGBA", (dw, dh), (40, 40, 40, 255))

        # Original hitmap reference layer (dim, underneath working hitmap)
        if self.show_ref.get() and self.ref_img is not None:
            ref = self._apply_alpha(
                self.ref_img.resize((dw, dh), Image.NEAREST),
                self.ref_alpha.get())
            comp = Image.alpha_composite(comp, ref)

        # Working hitmap overlay
        if self.show_hm.get():
            hm = self._apply_alpha(
                self.hm_img.resize((dw, dh), Image.NEAREST),
                self.hm_alpha.get())
            comp = Image.alpha_composite(comp, hm)

        self._photo = ImageTk.PhotoImage(comp)
        ox, oy = int(self.offset[0]), int(self.offset[1])

        self.cv.delete("all")
        self.cv.create_image(ox, oy, anchor=tk.NW, image=self._photo)
        self._draw_path_overlay()
        self._update_info()

    def _draw_path_overlay(self):
        if not self.show_path.get() or not self.waypoints:
            return

        pts = [self._i2c(wx, wy) for wx, wy in self.waypoints]

        # Path lines
        for i in range(len(pts) - 1):
            self.cv.create_line(*pts[i], *pts[i+1],
                                fill="#ffdd00", width=2, dash=(5, 3))

        # Waypoint nodes
        r = max(5, int(4 * self.scale))
        n = len(pts)
        for i, (cx, cy) in enumerate(pts):
            if i == 0:
                col, tag = "#00e676", "ENTRY"
            elif i == n - 1:
                col, tag = "#ff1744", "EXIT"
            else:
                col, tag = "#ffdd00", str(i)

            self.cv.create_oval(cx-r, cy-r, cx+r, cy+r,
                                fill=col, outline="white", width=1)
            if i in (0, n-1):
                self.cv.create_text(cx, cy - r - 9, text=tag,
                                    fill=col, font=("Segoe UI", 7, "bold"))
            elif n < 50:
                self.cv.create_text(cx, cy, text=tag,
                                    fill="black", font=("Segoe UI", 6))

    def _update_info(self):
        n = len(self.waypoints)
        if n == 0:
            self._wpinfo.set("No waypoints defined")
        else:
            e = f"({self.waypoints[0][0]:.0f}, {self.waypoints[0][1]:.0f})"
            x = f"({self.waypoints[-1][0]:.0f}, {self.waypoints[-1][1]:.0f})"
            self._wpinfo.set(f"{n} waypoints\nEntry: {e}\nExit:  {x}")

    # ── Mouse events ─────────────────────────────────────────────────────────

    def _on_press(self, e):
        ix, iy = self._c2i(e.x, e.y)
        if self.mode.get() == "path":
            idx = self._near_wp(e.x, e.y)
            if idx is not None:
                self.drag_wp = idx
            else:
                self.waypoints.append([ix, iy])
                self._render()
        else:
            self._push_undo()
            self.last_pos = (ix, iy)
            self._paint(ix, iy)

    def _on_drag(self, e):
        ix, iy = self._c2i(e.x, e.y)
        if self.mode.get() == "path":
            if self.drag_wp is not None:
                self.waypoints[self.drag_wp] = [ix, iy]
                self._render()
        else:
            if self.last_pos:
                self._paint_stroke(self.last_pos, (ix, iy))
            else:
                self._paint(ix, iy)
            self.last_pos = (ix, iy)

    def _on_release(self, e):
        self.drag_wp  = None
        self.last_pos = None
        if self.mode.get() != "path":
            self._render()

    def _on_rclick(self, e):
        if self.mode.get() == "path":
            idx = self._near_wp(e.x, e.y)
            if idx is not None:
                self.waypoints.pop(idx)
                self._render()

    def _on_move(self, e):
        ix, iy = self._c2i(e.x, e.y)
        self._coords.set(f"img ({ix:.0f}, {iy:.0f})")

    def _on_wheel(self, e):
        delta = 3 if e.delta > 0 else -3
        new = max(1, min(100, self.brush_size.get() + delta))
        self.brush_size.set(new)
        self._bs_lbl.config(text=f"Size: {new}")

    # ── Painting ─────────────────────────────────────────────────────────────

    def _near_wp(self, cx: float, cy: float, thresh: int = 14) -> int | None:
        for i, (wx, wy) in enumerate(self.waypoints):
            px, py = self._i2c(wx, wy)
            if math.hypot(cx - px, cy - py) < thresh:
                return i
        return None

    def _paint(self, ix: float, iy: float, sz: float | None = None):
        s = sz or self.brush_size.get()
        m = self.mode.get()

        if m == "clear":
            # Erase: composite a transparent ellipse over the hitmap region.
            # Clamp to image bounds for performance.
            x0 = max(0, int(ix - s))
            y0 = max(0, int(iy - s))
            x1 = min(self.iw, int(ix + s + 1))
            y1 = min(self.ih, int(iy + s + 1))
            if x0 >= x1 or y0 >= y1:
                return
            rw, rh = x1 - x0, y1 - y0
            mask  = Image.new("L", (rw, rh), 0)
            # Ellipse coords relative to the cropped region
            ImageDraw.Draw(mask).ellipse(
                [ix - s - x0, iy - s - y0, ix + s - x0, iy + s - y0],
                fill=255)
            blank  = Image.new("RGBA", (rw, rh), COLOR_CLEAR)
            region = self.hm_img.crop((x0, y0, x1, y1))
            merged = Image.composite(blank, region, mask)
            self.hm_img.paste(merged, (x0, y0))
        else:
            color = COLOR_NO_TOWER if m == "no_tower" else COLOR_WATER
            draw  = ImageDraw.Draw(self.hm_img)
            draw.ellipse([ix - s, iy - s, ix + s, iy + s], fill=color)
            del draw

    def _paint_stroke(self, p1: tuple, p2: tuple, sz: float | None = None):
        """Interpolate paint calls along a line segment."""
        s    = sz or self.brush_size.get()
        x1, y1 = p1
        x2, y2 = p2
        dist   = math.hypot(x2 - x1, y2 - y1)
        steps  = max(1, int(dist / max(1, s / 3)))
        for i in range(steps + 1):
            t = i / steps
            self._paint(x1 + (x2 - x1) * t, y1 + (y2 - y1) * t, s)
        self._render()

    # ── Undo ─────────────────────────────────────────────────────────────────

    def _push_undo(self):
        self.undo_stack.append(self.hm_img.copy())
        if len(self.undo_stack) > self.UNDO_LIMIT:
            self.undo_stack.pop(0)

    def _undo(self):
        if self.undo_stack:
            self.hm_img = self.undo_stack.pop()
            self._render()
            self._status.set("Undone")
        else:
            self._status.set("Nothing to undo")

    # ── Actions ──────────────────────────────────────────────────────────────

    def _clear_path(self):
        if messagebox.askyesno("Clear Path", "Remove all waypoints?"):
            self.waypoints = []
            self._render()

    def _save_hitmap(self):
        path = os.path.join(BASE_DIR, "hit_maps", f"{self.map_id}.png")
        self.hm_img.save(path)
        self._status.set(f"Saved → hit_maps/{self.map_id}.png")

    def _save_wps(self):
        path = os.path.join(BASE_DIR, "routes", f"{self.map_id}.csv")
        with open(path, "w") as f:
            f.write(f"# Bloon path waypoints for Map {self.map_id}\n")
            f.write(f"# Format: x,y — pixel coords relative to "
                    f"{self.iw}x{self.ih} map image\n")
            for wx, wy in self.waypoints:
                f.write(f"{wx:.1f},{wy:.1f}\n")
        self._status.set(f"Saved → routes/{self.map_id}.csv  ({len(self.waypoints)} pts)")

    def _save_all(self):
        self._save_hitmap()
        self._save_wps()
        messagebox.showinfo("Saved",
                            f"Hitmap PNG and waypoints CSV saved for Map {self.map_id}.")


# ---------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser(description="BTD Map Editor")
    parser.add_argument("--map", type=int, default=1, help="Map ID to edit (default 1)")
    args = parser.parse_args()

    root = tk.Tk()
    try:
        MapEditor(root, map_id=args.map)
    except FileNotFoundError as e:
        messagebox.showerror("File not found", str(e))
        sys.exit(1)
    root.mainloop()


if __name__ == "__main__":
    main()
