# Dolphin Embroidery Thumbnailer

![Dolphin showing multi-color embroidery thumbnails](docs/dolphin-preview.png)

Multi-color stitch thumbnails for machine embroidery files (`.dst`, `.pes`, etc.) in KDE Plasma 6 / Dolphin.

## Install

```bash
pip install pyembroidery pillow

git clone [https://github.com/buzzmandt/dolphin-embroidery-thumbnailer.git](https://github.com/buzzmandt/dolphin-embroidery-thumbnailer.git)

cd dolphin-embroidery-thumbnailer

cmake -B build && cmake --build build && sudo cmake --install build



Then restart Dolphin:

```bash
kquitapp6 dolphin; kbuildsycoca6 --noincremental; dolphin &


Press F12 (or open Configure → Configure Dolphin… → General → Previews), make sure Previews is checked on, and enable the embroidery thumbnail option.


Troubleshooting

    No thumbnails: Confirm previews are checked on under Configure Dolphin… → General → Previews, run kbuildsycoca6 --noincremental, and check that bin/embroidery-thumb is executable.

    Bad file associations: Remove any stale application/x-kdeuser1 override and run update-mime-database ~/.local/share/mime.
