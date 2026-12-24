# FB-Image-Viewer

> Display JPEG and PNG images directly on the Linux framebuffer — no X server, no desktop environment required.

![Platform](https://img.shields.io/badge/platform-Linux-blue)
![Language](https://img.shields.io/badge/language-C%2B%2B17-informational)
![License](https://img.shields.io/badge/license-GPLv3-blue)

---

## Why

Headless Linux systems (embedded boards, servers, rescue environments) expose a framebuffer device (`/dev/fb0`) that allows pixel-level screen access without a display server. **FB-Image-Viewer** leverages that interface to render images directly from the command line, making it useful for kiosk setups, embedded UIs, or just viewing images over SSH on a machine that has no desktop.

---

## Features

- Supports **JPEG** and **PNG** formats
- Writes pixels directly to `/dev/fb*` in BGRA order
- Auto-detects screen resolution via `/sys/class/graphics/`
- Selectable framebuffer target (default: `/dev/fb0`)
- Zero runtime GUI dependencies

---

## Requirements

| Dependency | Version | Package (Debian/Ubuntu) |
|---|---|---|
| g++ | C++17 capable | `build-essential` |
| Boost.GIL | ≥ 1.62 | `libboost-dev` |
| libpng | any | `libpng-dev` |
| libjpeg | any | `libjpeg-dev` |

---

## Build

```bash
# Clone the repository
git clone https://github.com/igorbispo99/FB-Image-Viewer.git
cd FB-Image-Viewer

# Install dependencies (Debian/Ubuntu)
sudo apt install build-essential libboost-dev libpng-dev libjpeg-dev

# Compile
make all
```

The binary is placed at `bin/img_reader`.

### Pre-built binary

If you prefer not to compile, a pre-built binary for **Linux x86-64** is included at `bin/img_reader`. It requires `libjpeg.so.8` (`libjpeg-turbo8` on Ubuntu) and `libpng16.so.16`. On systems that ship a different libjpeg version, such as Debian with `libjpeg.so.62`, build from source instead.

---

## Usage

```bash
./bin/img_reader <path-to-image>
```

**Examples:**

```bash
# Display a PNG image on the default framebuffer (/dev/fb0)
./bin/img_reader photo.png

# Display a JPEG
./bin/img_reader /home/user/wallpaper.jpg
```

> **Note:** Your user must have write access to `/dev/fb0`. Add yourself to the `video` group if needed:
> ```bash
> sudo usermod -aG video $USER
> ```

---

## Project Structure

```
FB-Image-Viewer/
├── src/
│   ├── img_reader.cpp      # Entry point (main)
│   ├── load_img.cpp/hpp    # Image loading (JPEG & PNG via Boost.GIL)
│   ├── display_img.cpp/hpp # Framebuffer rendering
│   └── py/
│       └── screen_dump_decoder.py  # Utility to decode raw framebuffer dumps
├── test/
│   ├── test_load_img.cpp      # Image loading
│   ├── test_framebuffer.cpp   # Pixel layout and clipping
│   └── test_display_img.cpp   # Manual on-screen check
├── bin/                    # Compiled binary / pre-built binary
├── sandbox_test/           # Experimental/prototype code
└── Makefile
```

---

## Running Tests

```bash
make test
```

The tests need no framebuffer and run on every push and pull request through GitHub Actions.

To draw a sample image on a real screen (from the `test/` directory):

```bash
make test_display_img
cd test && sudo ../bin/test_display_img
```

---

## Contributing

Contributions are welcome! Feel free to open issues or pull requests.

1. Fork the repository
2. Create a feature branch: `git checkout -b feature/my-change`
3. Commit your changes: `git commit -m "feat: describe your change"`
4. Push and open a Pull Request

Please keep the code style consistent with the existing C++17 conventions and run the tests before submitting.

---

## License

This project is released under the [GNU General Public License v3.0](LICENSE).
You are free to use, modify, and distribute it, provided that derivative works are also distributed under the same license.

