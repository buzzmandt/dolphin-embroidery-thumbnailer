# Dolphin Embroidery Thumbnailer

![Dolphin showing multi-color embroidery thumbnails](docs/dolphin-preview.png)


A KDE Plasma 6 / Dolphin thumbnailer plugin for machine embroidery files (.dst, .pes), rendering multi-color stitch previews via pyembroidery and Pillow.

## Dependencies

- KDE Frameworks 6 development headers (KIO, ECM, CMake, C++ compiler)
- Python 3 with pyembroidery and Pillow (a virtual environment is recommended)

## Build & Install

1. Build and install the KIO thumbnail plugin:
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build -j
   sudo cmake --install build
2. Install the renderer script and make it executable:
   mkdir -p ~/.local/bin
   cp bin/embroidery-thumb ~/.local/bin/embroidery-thumb
   chmod +x ~/.local/bin/embroidery-thumb
   (If you use a virtualenv for pyembroidery and Pillow, point the shebang in ~/.local/bin/embroidery-thumb to that venv python3.)
3. Install MIME definitions if needed (see mime/), then refresh KDE caches:
   update-mime-database ~/.local/share/mime 2>/dev/null || true
   kbuildsycoca6 --noincremental
   rm -rf ~/.cache/thumbnails/fail/* ~/.cache/thumbnails/*/* 2>/dev/null || true
