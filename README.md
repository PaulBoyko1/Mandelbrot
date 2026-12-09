# Mandelbrot

An interactive C++17 Mandelbrot viewer for SFML 2.x.

## Build and run

Install a C++ compiler, GNU Make, pkg-config, and the SFML **2.x**
development files. SFML 3 uses a different API and is not supported here.
On an Ubuntu release packaging SFML 2 (for example, Ubuntu 24.04):

```sh
sudo apt install g++ make pkg-config libsfml-dev
make
./mandelbrot
```

### Windows (Visual Studio 2022, x64)

Install Visual Studio 2022 with the Desktop development with C++ workload
and extract the [Visual C++ 17 (2022), 64-bit SFML 2.6.2 package](https://www.sfml-dev.org/download/sfml/2.6.2/).
From an x64 Visual Studio Developer PowerShell in the checkout, run:

~~~powershell
.\tools\build-windows.ps1 -SfmlRoot 'C:\path\to\SFML-2.6.2'
.\build-windows\fractal-math-test.exe
.\build-windows\mandelbrot.exe
~~~

The build script copies the SFML runtime DLLs beside the executable. The
Windows CI job builds both executables, runs the math test, and verifies
rendered pixels from a snapshot. Linux CI additionally exercises zoom,
reset and resize using an offscreen display.

Run from the checkout directory so the viewer can find its existing
font file.

- **Left click:** Recenter and zoom in.
- **Right click:** Recenter and zoom out.
- **R:** Reset the view to its starting center and zoom.
- **Escape:** Close the viewer.

For a non-system SFML 2 installation, tell pkg-config where to find its
metadata with `PKG_CONFIG_PATH`, or set both `SFML_CFLAGS` and `SFML_LIBS`.
The Makefile accepts the usual `CXX`, `CPPFLAGS`, `CXXFLAGS`, `LDFLAGS`,
and `LDLIBS` overrides. Use `make clean` to remove built files.

## Save a sample image

Run `./mandelbrot --snapshot mandelbrot.png` to write a 320×200 PNG of the
initial view without opening a viewer window or loading a font. On
Windows, use `.\build-windows\mandelbrot.exe --snapshot mandelbrot.png`. SFML
still needs a graphics display; on headless Linux, use
`xvfb-run -a ./mandelbrot --snapshot mandelbrot.png`.

## Tests

Run `make check` for the fractal math tests; they do not require SFML or
a graphical display. With SFML and a display, `make check-render` also
draws and reads back a small frame before and after zooming. On headless
Linux with Xvfb installed, run `xvfb-run -a make check-render`.
