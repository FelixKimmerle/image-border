# image-border

![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![SFML](https://img.shields.io/badge/SFML-3-8CC445.svg)
![Build](https://img.shields.io/badge/build-nobcpp-brightgreen.svg)
![Platform](https://img.shields.io/badge/platform-Linux-lightgrey.svg)

**A small command-line tool that turns images into square posts, with a border coloured to match each image.**

| Before | After |
| :---: | :---: |
| ![ex1 before](images/preview/ex1.jpg) | ![ex1 after](images/preview/ex1_border.jpg) |
| ![ex2 before](images/preview/ex2.jpg) | ![ex2 after](images/preview/ex2_border.jpg) |

---

## How It Works

For every image passed on the command line, the tool:

1. **Samples the colour:** reads `n` random pixels (default `2000`) and averages their RGB values.
2. **Darkens it:** divides the average by a darken factor (default `2.5`), which gives a muted tone that matches the image.
3. **Scales and centres:** scales the image so its longer side fits a `4320 × 4320` canvas with a `400 px` border (`200 px` on each side), then centres it along the shorter side.
4. **Renders and saves:** draws the image onto the coloured background with SFML and saves the result as `<name>_border.<ext>`.

Random sampling keeps it fast even for very large scans, and the result is close enough to the true average for a background colour.

> [!WARNING]
> After the bordered version is saved, the **original file is deleted**. Files that already end in `_border` are skipped, so running the tool twice on a folder is safe.

---

## Prerequisites

* **Compiler:** GCC or Clang with C++20 support (the tool itself is C++17)
* **Build System:** [nobcpp](https://github.com/FelixKimmerle/nobcpp), a single header in this repository
* **CMake and git:** [SFML 3](https://www.sfml-dev.org/) is downloaded and built automatically, so you don't need to install it yourself

On Linux, SFML needs a few system development packages. SFML's Linux backend is X11-only, so these are X11 *client*
libraries (not an X server). On Wayland the app runs through XWayland, which GNOME, KDE and most other compositors
provide out of the box.

```bash
# Debian / Ubuntu
sudo apt install libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev
```

```bash
# Arch Linux
sudo pacman -S libxrandr libxcursor libxi systemd-libs mesa
```

---

## Building and Running

```bash
git clone https://github.com/FelixKimmerle/image-border.git
cd image-border
c++ -std=c++20 -o nobcpp nobcpp.cpp   # once, it rebuilds itself afterwards
./nobcpp release                      # the first build takes a while because it builds SFML
./build/release/border photo1.jpg photo2.jpg
```

To build with a different compiler (it gets its own directory, `build/release-clang++`):

```bash
./nobcpp release --cxx clang++
```

Or process a whole folder:

```bash
./build/release/border /path/to/photos/*.jpg
```

---

## Configuration

The parameters are constants in [`src/main.cpp`](src/main.cpp):

| Parameter | Default | Description |
| --- | --- | --- |
| `TARGET_WIDTH` / `TARGET_HEIGHT` | `4320` | Output canvas size in pixels |
| `BORDER` | `400` | Total border on the longer side |
| `samples` | `2000` | Number of random pixels averaged for the colour |
| `darken` | `2.5` | Divisor applied to the averaged colour |
