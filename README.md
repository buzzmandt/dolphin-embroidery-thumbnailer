# Dolphin Embroidery Thumbnailer

![Dolphin showing multi-color embroidery thumbnails](docs/dolphin-preview.png)

Multi-color stitch thumbnails for machine embroidery files (`.dst`, `.pes`, etc.) in KDE Plasma 6 / Dolphin.

Step 1:
## Install Build files
Ubuntu/Debian
sudo apt install libkf6kio-dev extra-cmake-modules cmake build-essential python3-pil python3-venv

openSUSE
sudo zypper install -t pattern devel_basis && sudo zypper install kf6-kio-devel extra-cmake-modules cmake python3-Pillow

Fedora
sudo dnf install kf6-kio-devel extra-cmake-modules cmake @development-tools python3-pillow

Arch
sudo pacman -S kio extra-cmake-modules cmake base-devel python-pillow


Step 2:
Create the shared venv and install Python libraries:

python3 -m venv ~/.local/share/embroidery-venv
~/.local/share/embroidery-venv/bin/pip install pyembroidery pillow


Step 3:
Build and install the C++ plugin:


cmake -B build
cmake --build build
sudo cmake --install build


Step 4:
Refresh KDE's plugin cache and restart Dolphin:


kbuildsycoca6 --noincremental
kquitapp6 dolphin 2>/dev/null || true
dolphin &


Step 5:
Enable the preview in Dolphin: Open Configure Dolphin… → General → Previews and check the embroidery entry.
