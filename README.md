# LVGL 9.3 Previewer
A lightweight Qt-based application for previewing UIs built with [LVGL](https://lvgl.io/).

> Currently uses LVGL **9.3**, but can be adapted for other versions.

---
## 📦 Installation
Clone the repository along with its submodules:
```bash
git clone --recurse-submodules <repository-url>
```

Update LVGL to the latest 9.3 version:
```bash
git submodule update --init --recursive
```

---
## ⚙️ Configuration
The LVGL configuration file is located at:
```
config/lv_conf.h
```

Use this file to enable additional fonts, components, and features.
Reference: [lv\_conf\_template.h](https://github.com/lvgl/lvgl/blob/release/v9.3/lv_conf_template.h)

**Note:** The `LV_COLOR_DEPTH` parameter in `lv_conf.h` **must** be set to `24`.

---
## 🎨 Creating a UI
All UI files should be placed in:
```
src/ui
```

This is the **root folder** for your application’s UI.
No changes should be made outside of this directory.

---
## ▶️ Running the Preview
It’s recommended to compile the project in a separate `build` or `.build` directory.

1. **Build the project:**
```bash
mkdir .build
cd .build
cmake ..
make -j8
```

2. **Run the preview application:**
```bash
./preview
```

---
## 🔄 Changing the LVGL Version
To switch to another LVGL version:

1. Replace the existing LVGL submodule at:
```
/libs/lvgl
```
using the appropriate `git submodule` commands.

2. Update `config/lv_conf.h` to match the new version’s requirements.

---
## ✏️​ Author
[@nix.dev](https://github.com/nixsmz)
