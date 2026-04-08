import os
import tkinter as tk
from tkinter import messagebox
from PIL import Image, ImageTk

# ==========================================
# 1. Das separate Labeler-Fenster
# ==========================================
class LabelerWindow(tk.Toplevel):
    def __init__(self, parent, explorer, start_index):
        super().__init__(parent)
        self.explorer = explorer
        self.current_index = start_index
        
        self.title("Asset Labeler")
        self.geometry("500x550")
        self.transient(parent)
        self.grab_set()

        self.info_label = tk.Label(self, text="", font=("Arial", 12))
        self.info_label.pack(pady=10)

        self.canvas = tk.Canvas(self, width=300, height=300, bg="#2b2b2b")
        self.canvas.pack(pady=10)

        self.entry = tk.Entry(self, font=("Arial", 16), width=25)
        self.entry.pack(pady=10)
        
        tk.Label(self, text="Pfeil HOCH/RUNTER = Skippen/Wechseln\nENTER = Speichern", fg="gray").pack(pady=5)

        self.bind('<Return>', self.save_and_next)
        self.bind('<Down>', self.next_asset)
        self.bind('<Up>', self.prev_asset)

        self.load_current_asset()

    def load_current_asset(self):
        if not self.explorer.folders:
            self.destroy()
            return
            
        self.current_index = self.current_index % len(self.explorer.folders)
        
        current_folder = self.explorer.folders[self.current_index]
        folder_path = os.path.join(self.explorer.base_path, current_folder)
        
        png_files = sorted([f for f in os.listdir(folder_path) if f.lower().endswith('.png')])
        
        self.info_label.config(text=f"Ordner: {current_folder}\n({len(png_files)} Frames) - [{self.current_index + 1}/{len(self.explorer.folders)}]")

        if png_files:
            first_image_path = os.path.join(folder_path, png_files[0])
            try:
                img = Image.open(first_image_path)
                img.thumbnail((300, 300), Image.Resampling.NEAREST)
                self.tk_image = ImageTk.PhotoImage(img)
                self.canvas.delete("all")
                self.canvas.create_image(150, 150, image=self.tk_image, anchor=tk.CENTER)
            except Exception as e:
                print(f"Fehler beim Laden: {e}")
        else:
            self.canvas.delete("all")
            self.canvas.create_text(150, 150, text="Kein PNG", fill="white")

        self.entry.delete(0, tk.END)
        self.entry.focus()

    def save_and_next(self, event=None):
        new_name = self.entry.get().strip()
        if not new_name:
            self.next_asset()
            return

        old_folder_name = self.explorer.folders[self.current_index]
        old_path = os.path.join(self.explorer.base_path, old_folder_name)
        new_path = os.path.join(self.explorer.base_path, new_name)

        try:
            os.rename(old_path, new_path)
            print(f"Umbenannt: {old_folder_name} -> {new_name}")
            
            # --- OPTIMIERUNG: Keine Bilder neu laden! ---
            # 1. Aus den internen Listen entfernen
            del self.explorer.folders[self.current_index]
            del self.explorer.thumbnails[self.current_index]
            
            # 2. Nur das UI-Element des umbenannten Assets zerstören
            removed_item = self.explorer.ui_items.pop(self.current_index)
            removed_item['card'].destroy()
            
            # 3. Den Rest einfach im Grid aufrücken lassen (superschnell)
            self.explorer.reorganize_grid()
            # --------------------------------------------
            
            if not self.explorer.folders:
                messagebox.showinfo("Fertig!", "Alle Assets benannt!")
                self.destroy()
            else:
                self.load_current_asset()
                
        except FileExistsError:
            messagebox.showerror("Fehler", f"Der Ordner '{new_name}' existiert bereits!")
        except Exception as e:
            messagebox.showerror("Fehler", f"Fehler beim Umbenennen: {e}")

    def next_asset(self, event=None):
        self.current_index += 1
        self.load_current_asset()

    def prev_asset(self, event=None):
        self.current_index -= 1
        self.load_current_asset()


# ==========================================
# 2. Das Hauptfenster (Explorer / Galerie)
# ==========================================
class AssetExplorer:
    def __init__(self, root, base_path):
        self.root = root
        self.base_path = base_path
        self.root.title("BTD4 Asset Explorer")
        self.root.geometry("1000x700")

        self.folders = []
        self.thumbnails = [] 
        self.ui_items = [] # Speichert Referenzen auf die UI-Karten

        self.canvas = tk.Canvas(root, bg="#1e1e1e")
        self.scrollbar = tk.Scrollbar(root, orient="vertical", command=self.canvas.yview)
        self.scrollable_frame = tk.Frame(self.canvas, bg="#1e1e1e")

        self.scrollable_frame.bind(
            "<Configure>",
            lambda e: self.canvas.configure(scrollregion=self.canvas.bbox("all"))
        )

        self.canvas.create_window((0, 0), window=self.scrollable_frame, anchor="nw")
        self.canvas.configure(yscrollcommand=self.scrollbar.set)

        self.canvas.pack(side="left", fill="both", expand=True)
        self.scrollbar.pack(side="right", fill="y")

        self.canvas.bind_all("<MouseWheel>", self._on_mousewheel)

        self.load_folders()
        self.populate_grid() # Wird nur noch EINMAL beim Start aufgerufen

    def _on_mousewheel(self, event):
        self.canvas.yview_scroll(int(-1*(event.delta/120)), "units")

    def load_folders(self):
        self.folders = [f for f in os.listdir(self.base_path) 
                        if os.path.isdir(os.path.join(self.base_path, f)) and f.startswith("DefineSprite_")]
        self.folders.sort()

    def populate_grid(self):
        self.thumbnails.clear()
        self.ui_items.clear()

        for index, folder in enumerate(self.folders):
            folder_path = os.path.join(self.base_path, folder)
            png_files = sorted([f for f in os.listdir(folder_path) if f.lower().endswith('.png')])
            
            img_to_show = None
            if png_files:
                try:
                    img = Image.open(os.path.join(folder_path, png_files[0]))
                    img.thumbnail((100, 100), Image.Resampling.NEAREST)
                    img_to_show = ImageTk.PhotoImage(img)
                    self.thumbnails.append(img_to_show)
                except Exception:
                    self.thumbnails.append(None)
            else:
                self.thumbnails.append(None)

            # Karte erstellen, aber NOCH NICHT mit .grid() platzieren
            card = tk.Frame(self.scrollable_frame, bg="#333333", bd=2, relief="groove")

            btn = tk.Button(card, image=img_to_show, bg="#222222", width=120, height=120)
            if not img_to_show:
                btn.config(text="Kein Bild", fg="white")
            btn.pack(padx=5, pady=5)

            label_text = folder.replace("DefineSprite_", "Sprite ")
            tk.Label(card, text=label_text, bg="#333333", fg="white", font=("Arial", 8)).pack(pady=(0, 5))

            # Referenzen speichern, damit wir sie später verschieben können
            self.ui_items.append({'card': card, 'button': btn})

        # Jetzt alle generierten Karten anordnen
        self.reorganize_grid()

    def reorganize_grid(self):
        """Ordnet die existierenden UI-Karten neu an, ohne Bilder neu zu laden."""
        columns = 6
        for index, item in enumerate(self.ui_items):
            row = index // columns
            col = index % columns
            
            # Karte auf neue Position setzen
            item['card'].grid(row=row, column=col, padx=10, pady=10)
            
            # WICHTIG: Button-Command aktualisieren, damit der Index wieder stimmt!
            item['button'].configure(command=lambda idx=index: self.open_labeler(idx))

    def open_labeler(self, index):
        LabelerWindow(self.root, self, index)


if __name__ == "__main__":
    TARGET_DIR = r"C:\Users\jonas\Documents\DHBW\Vorlesungen\SWEng2\SW_Engineering_II\assets\Misc"
    
    if not os.path.exists(TARGET_DIR):
        print(f"Fehler: Der Pfad existiert nicht:\n{TARGET_DIR}")
    else:
        root = tk.Tk()
        app = AssetExplorer(root, TARGET_DIR)
        root.mainloop()