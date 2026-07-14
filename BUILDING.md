# Building ATS_EX

This repository is built as an Arduino Nano sketch for the ATmega328P old
bootloader variant. The reference toolchain and library versions are fixed
because the firmware is close to the flash limit and dependency changes can
alter its size. The build script rejects unexpected library versions.

## Required toolchain

- Arduino CLI 1.2.0
- Arduino AVR Boards 1.8.6
- avr-gcc 7.3.0-atmel3.6.1-arduino7
- PU2CLR SI4735 2.1.8
- Tiny4kOLED 2.3.0
- TinyOLED-Fonts 1.2.0

The current workspace keeps the three external libraries in a sibling
directory:

```text
ats20/
|-- firmware/
`-- libraries/
    |-- PU2CLR_SI4735/
    |-- Tiny4kOLED/
    `-- TinyOLED-Fonts/
```

## Build

From the repository root, run:

```sh
./scripts/build.sh
```

The script uses this board identifier:

```text
arduino:avr:nano:cpu=atmega328old
```

Build products are written to `.build/nano-atmega328old/` and are ignored by
Git.

If Arduino CLI or the library directory is elsewhere, provide explicit paths:

```sh
ARDUINO_CLI=/path/to/arduino-cli \
ATS20_LIBRARIES_DIR=/path/to/libraries \
./scripts/build.sh
```

To place temporary output outside the repository:

```sh
ATS20_BUILD_DIR=/tmp/ats20-build ./scripts/build.sh
```

See [BASELINE.md](BASELINE.md) for the unmodified upstream build result used
to evaluate future changes.
