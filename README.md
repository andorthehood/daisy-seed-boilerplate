# Daisy Seed and Field boilerplate

This repository provides a minimal starting point for hardware DSP projects using Daisy Seed or Daisy Field. Choose the board when building; both use the same pinned libDaisy dependency.

The example firmware passes stereo audio input directly to the output. Audio processing is shared, with a small initialization file for each board.

## Prerequisites

The Daisy toolchain must be installed to build and program the Daisy Seed. Follow the appropriate guide for your operating system:

- [macOS Toolchain](https://daisy.audio/tutorials/toolchain-mac/)
- [Windows Toolchain](https://daisy.audio/tutorials/toolchain-windows/)
- [Linux Toolchain](https://daisy.audio/tutorials/toolchain-linux/)

## Getting started

Clone the project with its submodules:

```bash
git clone --recurse-submodules https://github.com/andorthehood/daisy-seed-boilerplate.git
cd daisy-seed-boilerplate
```

For an existing clone, or after pulling an update to the library, initialize the pinned dependencies:

```bash
git submodule update --init --recursive
```

The project pins libDaisy to `v9.0.0`. Recursive initialization also downloads its driver and middleware dependencies.

## Building

Build libDaisy first, then select a board:

```bash
make build_libs
make                 # Seed is the default
make BOARD=field     # Field
```

The firmware is written to `build/bypass_seed.{elf,hex,bin}` or `build/bypass_field.{elf,hex,bin}`. Each board has a separate board object and firmware name, so you can switch between builds without cleaning. `make clean` removes the generated files for both boards.

To clean, build, and program a device, select the same board for the programming command:

- `make build_and_program` - Seed via OpenOCD
- `make build_and_program_dfu` - Seed via DFU
- `make BOARD=field build_and_program` - Field via OpenOCD
- `make BOARD=field build_and_program_dfu` - Field via DFU

After updating libDaisy, run `make build_libs`, then `make clean && make` to rebuild the library and Seed firmware. Add `BOARD=field` to build Field firmware.

## Extending the starter

- `src/main.cpp` contains the shared stereo audio callback.
- `src/boards/seed.cpp` initializes Seed with a four-sample audio block.
- `src/boards/field.cpp` initializes Field with a 48-sample audio block and starts its ADC. Knobs, CV inputs, switches, keyboard, and gate input are processed once per audio callback, at 1 kHz with the default 48 kHz sample rate.
- `src/board.h` declares the board hooks used by the shared application.

The Field build clears the OLED and LEDs, sets the gate output low, and sets both CV outputs to zero during initialization. Controls are ready to use, with no control-to-audio mappings in the bypass example. Keep subsequent OLED and LED updates in the foreground loop, outside the audio callback.

## Notes

The DaisySP DSP library is not included by default. This boilerplate is intentionally kept minimal, but DaisySP can be easily added as a git submodule with:

```bash
git submodule add https://github.com/electro-smith/DaisySP libs/DaisySP
```

Once added, uncomment `DAISYSP_DIR ?= libs/DaisySP` and the DaisySP commands in the `build_libs` target in the Makefile. Run `make build_libs`, then `make clean && make` to build and link both libraries.
