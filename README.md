# daisy-seed-boilerplate

This repository provides a simple starting point for hardware DSP projects using the Daisy Seed platform.

It includes a minimal example firmware that bypasses the audio input directly to the output, and the Daisy library needed to build and run your projects.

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

- `make build_libs` - Clean and build the libraries (libDaisy)
- `make` - Build the firmware without programming a device
- `make build_and_program` - Clean, build, and program the device
- `make build_and_program_dfu` - Clean, build, and program the device via DFU

After updating libDaisy, run `make build_libs`, then `make clean && make` to rebuild the library and firmware.

## Notes

The DaisySP DSP library is not included by default. This boilerplate is intentionally kept minimal, but DaisySP can be easily added as a git submodule with:

```bash
git submodule add https://github.com/electro-smith/DaisySP libs/DaisySP
```

Once added, uncomment `DAISYSP_DIR ?= libs/DaisySP` and the DaisySP commands in the `build_libs` target in the Makefile. Run `make build_libs`, then `make clean && make` to build and link both libraries.
