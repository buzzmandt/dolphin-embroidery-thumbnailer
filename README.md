
# Embroidery Thumbnailer for KDE 6 / Dolphin

![Dolphin showing multi-color embroidery thumbnails](docs/dolphin-preview.png)

Multi-color stitch thumbnails for machine embroidery files (`.dst`, `.pes`, and more) in KDE Plasma 6 and Dolphin.

## Installation

### Prep

Clone the repository and enter the project directory:

```bash
git clone https://github.com/buzzmandt/dolphin-embroidery-thumbnailer.git
cd dolphin-embroidery-thumbnailer
```

### 1. Install Build Dependencies

Pick the command for your distribution:

**Kubuntu / Ubuntu / Debian**
```bash
sudo apt install libkf6kio-dev extra-cmake-modules cmake build-essential python3-pil python3-venv
```

**openSUSE Tumbleweed**
```bash
sudo zypper install -t pattern devel_basis && sudo zypper install kf6-kio-devel extra-cmake-modules cmake python3-Pillow
```

**Fedora**
```bash
sudo dnf install kf6-kio-devel extra-cmake-modules cmake @development-tools python3-pillow
```

**Arch Linux**
```bash
sudo pacman -S kio extra-cmake-modules cmake base-devel python-pillow
```

### 2. Set Up the Shared Python Environment

Install `pyembroidery` and `Pillow` into a shared virtual environment to avoid PEP 668 system conflicts:

```bash
python3 -m venv ~/.local/share/embroidery-venv && ~/.local/share/embroidery-venv/bin/pip install pyembroidery pillow
```

### 3. Build and Install the Plugin

```bash
cmake -B build -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build
grep -E "thumbcreator|embroidery-thumb|embroidery-mime" build/install_manifest.txt
```

### 4. Refresh KDE's Cache and Restart Dolphin

```bash
kbuildsycoca6 --noincremental
kquitapp6 dolphin 2>/dev/null || true
dolphin &
```

### 5. Enable Previews in Dolphin

Open **Configure Dolphin… → General → Previews** and enable the embroidery thumbnailer entry.

## Notes

- **MIME types:** If Dolphin skips your files or falls back to a generic custom type (such as `application/x-kdeuser...`), make sure your embroidery MIME XML is installed and run `update-mime-database ~/.local/share/mime` before rebuilding `kbuildsycoca6`.
