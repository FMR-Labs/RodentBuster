# Rodent Buster

**Unleash the Rat.**

<p align="center">
  <img alt="Rodent Buster" title="Rodent Buster" src="docs/RodentBuster.png">
</p>

From gritty overdrive to raw, aggressive distortion, Rodent Buster captures the unmistakable character of the legendary ProCo RAT, with even more tonal flexibility.

Three dedicated neural models bring three distinct input-filtering characters to life, while a second 3-position switch offers three neural-modeled output options: Bass, flat or Treble boost.

Classic RAT attitude, expanded tonal range, and six dedicated neural models working together to give you the sound you're after.

**Explore. Craft. Find. Enjoy your own sound!**

This plugin models a real analog pedal that we developed.

*All pedals and brand names are trademarks of their respective owners. They are used for identification purposes only; FMR Labs is not affiliated with, endorsed or sponsored by any of them.*

---

Distributed as a free **Windows VST3 & CLAP and macOS VST3, CLAP & AU** plugin by [FMR Labs](https://github.com/FMR-Labs). Built with **iPlug2**.

> [!WARNING]
> The **macOS build is untested**: it has only been compiled (GitHub Actions), never run on a real Mac or in a DAW. It is a **universal build (Apple Silicon and Intel), macOS 13 or later**, and neither architecture has been run yet. **Beta testers wanted**: if you have a Mac, please report your results (macOS version, Mac type Intel or Apple Silicon, DAW) by opening an issue or writing to FMRLabsVST@gmail.com.

---

## Features

* 3 input filter and 3 boost, selectable with lever switchs
* Controls: **Gain**, **tone**, **Volume**, **Filter**, **Boost**, **Bypass**
* Mono or stereo (`1-1`, `2-2`), independent processing per channel
* Input level LED around bypass foot switch (green / orange / red)
* Star-shaped activation LED
* Click-free channel switching (short mute fade)
* Runs at any host sample rate: the engine works at 48 kHz, with automatic resampling when the host runs at another rate. The resampler latency is reported to the host.
* Lightweight: small recurrent neural network per model, no allocation or lock on the audio thread

## Signal chain

```
Host (any fs, 1-2 ch)
 → [fs ≠ 48 kHz] resampling → 48 kHz
 → 1st neural model (driven by Color and Filter)
 → Tone
 → 2nd neural model (driven by Boost)
 → Volume
 → [fs ≠ 48 kHz] resampling → host fs
```

## Level indicators

| Indicator | Measured | Green | Orange | Red |
|---|---|---|---|---|
| Input LED | Input level | below -9 dB | below -3 dB | above |

Input LED thresholds are relative to a 4.5 full scale.

## Download

Download the latest `.zip` for your system from the **[Releases](../../releases)** page.

## About this repository (source code notice)

This repository contains the **iPlug2 wrapper and UI** of Neural Preamp: plugin class, parameters, UI layout, resources and CMake project.

* **The DSP engine is closed source and not included.** `CMakeLists.txt`, `RodentBuster.cpp`, `RodentBusterDSP.cpp` and `RodentBusterGUI.cpp` reference it through `../FMR_Library/` (neural network inference, weights, EQ, resampler, pot curves, filters, and a custom UI control). **The project cannot be compiled from this repository alone.**
* **Images are not included** (the knob and background bitmaps). See [THIRD_PARTY.md](THIRD_PARTY.md) for their origin and licenses.
* It is published to share iPlug2 UI and parameter patterns, track issues and host documentation. Pre-compiled binaries will be distributed through GitHub Releases.

### Layout

| File | Role |
|---|---|
| `RodentBuster.h / .cpp` | Plugin class, parameters |
| `RodentBusterDSP.h / .cpp` | Plugin audio callback |
| `RodentBusterGUI.h / .cpp` | Plugin UI |
| `config.h` | iPlug2 plugin configuration (IDs, channels, UI size, resources) |
| `CMakeLists.txt` | iPlug2 CMake project (VST3, CLAP and AU targets) |
| `resources/` | Windows resources (`main.rc`, `resource.h`); images are not included |

### Building the wrapper structure (reference only)

Requires [iPlug2](https://github.com/iPlug2/iPlug2), CMake ≥ 3.14, a C++20 compiler, and the engine sources placed in `../FMR_Library/`:

```
cmake -B build -DIPLUG2_DIR=<path to iPlug2>
cmake --build build --config Release
```

## License

* **Source code in this repository** (iPlug2 UI and wrapper): [MIT License](LICENSE). The MIT license covers the code only. Fonts and images are not part of this repository and keep their own terms, see [THIRD_PARTY.md](THIRD_PARTY.md).
* **Compiled binaries (`.vst3`, `.clap`, `.component`)**: **Freeware**. Free to use in both personal and commercial music productions. You may redistribute the original, unmodified archive, free of charge. Reverse engineering, decompiling, reselling, or redistributing modified binaries is prohibited.

*VST is a trademark of Steinberg Media Technologies GmbH.*

*Audio Unit is a trademark of Apple, Inc.*

> **Note:** FMR Labs is an independent personal project and is not affiliated with FMR Audio.
