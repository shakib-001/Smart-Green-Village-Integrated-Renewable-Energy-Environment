# 🌿 Smart Green Village: Integrated Renewable Energy Environment

**Course:** Computer Graphics &nbsp;|&nbsp; **Section:** E &nbsp;|&nbsp; **American International University-Bangladesh (AIUB)**

A **Computer Graphics (OpenGL/GLUT)** project that visualizes a smart village concept through four interactive 2D scenes — a river with a wind turbine, a chicken farm, a solar-powered green village, and a village road with day/night and traffic simulation. Built entirely with legacy OpenGL (immediate mode) and GLUT, running in a single window with menu-based navigation.

---

## 👥 Group Members

| # | Name | ID |
|---|---|---|
| 1 | Shakib Mozumder | 23-51600-2 |
| 2 | Mithila Chowdhury Medha | 23-50430-1 |
| 3 | Sadia Tasnim | 23-52807-2 |
| 4 | Rumaiya Rashid Ema | 22-48565-3 |

---

## ✨ Features

- **Single-window menu system** — launches into a styled instruction/menu page, then navigates between scenes without opening multiple windows.
- **4 interactive scenes**, each with its own animations and keyboard controls.
- **Day/Night and weather simulation** (rain, sky color transitions).
- **Renewable energy visuals** — wind turbine blades, solar panels.
- **Simple, dependency-free build** — pure C++ with OpenGL/GLUT, no external assets.

---

## 🖼️ Screenshots

### Menu
![Menu](screenshots/menu.png)

### Scene A — River / Mountain / Boat
![Scene A](screenshots/scene-a.png)

### Scene B — Chicken Farm
![Scene B](screenshots/scene-b.png)

### Scene C — Smart Green Village (Solar Energy)
| Day | Night |
|---|---|
| ![Scene C Day](screenshots/scene-c-day.png) | ![Scene C Night](screenshots/scene-c-night.png) |
| Rain | |
| ![Scene C Rain](screenshots/scene-c-rain.png) | |

### Scene D — Smart Village Road
| Day | Night |
|---|---|
| ![Scene D Day](screenshots/scene-d-day.png) | ![Scene D Night](screenshots/scene-d-night.png) |

> Replace the images above with your own captures — see **"Adding Screenshots"** below.

---

## 🎮 Controls

### Menu
| Key | Action |
|---|---|
| `1` `2` `3` `4` | Open Scene A / B / C / D |
| `ESC` | Quit |

### Scene A — River / Mountain / Boat
| Key | Action |
|---|---|
| `L` | Move boat left |
| `R` | Move boat right |
| `T` | Toggle wind turbine |
| `C` | Toggle cloud |
| `B` | Toggle birds |

### Scene C — Smart Green Village (Solar Energy)
| Key | Action |
|---|---|
| `D` | Day mode |
| `N` | Night mode |
| `R` | Toggle rain |

### Scene D — Smart Village Road
| Key | Action |
|---|---|
| `C` | Toggle car movement |
| `T` | Toggle truck movement |
| `N` | Toggle day/night |
| `+` / `-` | Speed up / slow down |
| `←` `→` | Shift clouds |

### Global (inside any scene)
| Key | Action |
|---|---|
| `M` | Return to menu |
| `ESC` | Quit |

---

## 🛠️ Tech Stack

- **Language:** C++
- **Graphics API:** OpenGL (legacy / immediate mode)
- **Windowing/Input:** GLUT (freeglut)

---

## ⚙️ Build & Run

The source code is inside the `Smart Green Village/` folder.

### Option 1 — Code::Blocks
Open `Smart Green Village/*.cbp` in Code::Blocks and hit **Build & Run** (make sure freeglut is set up in your compiler's linker settings: `libglut32`/`freeglut`, `libglu32`, `libopengl32`).

### Option 2 — Command line (Linux)
```bash
sudo apt-get install freeglut3-dev
cd "Smart Green Village"
g++ main.cpp -o smart_village -lGL -lGLU -lglut
./smart_village
```

### Option 3 — Command line (Windows, MinGW + freeglut)
```bash
cd "Smart Green Village"
g++ main.cpp -o smart_village.exe -lfreeglut -lopengl32 -lglu32
smart_village.exe
```

> Make sure `freeglut` headers/libraries are installed and linked correctly for your compiler/IDE.

---

## 📁 Project Structure

```
├── Smart Green Village/     # Code::Blocks project folder (.cpp, .cbp, etc.)
├── screenshots/              # Screenshots used in this README
└── README.md
```

---

## 📸 Adding Screenshots (GitHub)

1. In your repo, create a folder named `screenshots/`.
2. Run the program, take screenshots of the menu and each scene (Win+Shift+S / Snipping Tool on Windows, or any screenshot tool), save them as `.png`.
3. Put the images inside the `screenshots/` folder, e.g.:
   ```
   screenshots/menu.png
   screenshots/scene-a.png
   screenshots/scene-b.png
   screenshots/scene-c-day.png
   screenshots/scene-c-night.png
   screenshots/scene-c-rain.png
   screenshots/scene-d-day.png
   screenshots/scene-d-night.png
   ```
4. Push/commit them along with your code:
   ```bash
   git add screenshots/
   git commit -m "Add screenshots"
   git push
   ```
5. Reference them in `README.md` using relative paths:
   ```markdown
   ![Menu](screenshots/menu.png)
   ```
   GitHub automatically renders these images when you view the README on the repo page.

**Alternative (no folder needed):** open your repo on GitHub → click into the README file → click **Edit (pencil icon)** → drag and drop an image directly into the text box. GitHub uploads it and auto-inserts a Markdown image link pointing to a hosted URL — you can copy that link and use it anywhere (issues, PRs, README).

---

## 👤 Credits

Developed by the group members listed above, as part of the **Computer Graphics** course (Section E) at **AIUB**.

---

## 📄 License

Add a license of your choice (e.g. MIT) if you want others to freely reuse this project.
