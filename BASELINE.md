# Build baseline

This baseline records the unmodified upstream firmware before custom fixes.
It is the reference for reviewing flash, SRAM, and binary changes.

## Source

- Recorded: 2026-07-14
- Commit: `c6b7d70ebba87ff766131fb173b0a092b77c836a`
- Upstream branch: `upstream/master`
- Development branch at capture: `custom/main`
- Sketch version: ATS_EX v1.18
- Source changes relative to the commit: none

## Build configuration

- FQBN: `arduino:avr:nano:cpu=atmega328old`
- Arduino CLI: 1.2.0 (`9c495211`)
- Arduino AVR Boards: 1.8.6
- avr-gcc: 7.3.0-atmel3.6.1-arduino7
- PU2CLR SI4735: 2.1.8
- Tiny4kOLED: 2.3.0
- TinyOLED-Fonts: 1.2.0
- RDS: enabled (`USE_RDS=1`)

## Result

| Resource | Used | Maximum | Remaining |
| --- | ---: | ---: | ---: |
| Program storage | 30,682 bytes (99%) | 30,720 bytes | 38 bytes |
| Global variables | 1,245 bytes (60%) | 2,048 bytes | 803 bytes |

Generated HEX:

```text
SHA-256  33bc4d38dbb9e670b57a591a04a9b1c45617db0e517f6448c2263b1f1acfaf1e
```

Two builds with separate clean build directories produced byte-identical HEX
files. The build succeeds with compiler warnings already present upstream;
future changes should be compared against both this size and the warning set.
