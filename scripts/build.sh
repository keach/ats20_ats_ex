#!/usr/bin/env bash

set -euo pipefail

readonly SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
readonly REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
readonly SKETCH_DIR="${REPO_ROOT}/ATS_EX"
readonly FQBN="arduino:avr:nano:cpu=atmega328old"

BUILD_DIR="${ATS20_BUILD_DIR:-${REPO_ROOT}/.build/nano-atmega328old}"
LIBRARIES_DIR="${ATS20_LIBRARIES_DIR:-${REPO_ROOT}/../libraries}"

if [[ -n "${ARDUINO_CLI:-}" ]]; then
    CLI="${ARDUINO_CLI}"
elif command -v arduino-cli >/dev/null 2>&1; then
    CLI="$(command -v arduino-cli)"
elif [[ -x "/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli" ]]; then
    CLI="/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"
else
    echo "arduino-cli was not found. Install it or set ARDUINO_CLI." >&2
    exit 1
fi

check_library() {
    local directory="$1"
    local expected_version="$2"
    local properties="${LIBRARIES_DIR}/${directory}/library.properties"

    if [[ ! -f "${properties}" ]]; then
        echo "Required library not found: ${LIBRARIES_DIR}/${directory}" >&2
        echo "Set ATS20_LIBRARIES_DIR to the directory containing the libraries." >&2
        exit 1
    fi

    local actual_version
    actual_version="$(awk -F= '$1 == "version" { gsub(/\r/, "", $2); print $2; exit }' "${properties}")"
    if [[ "${actual_version}" != "${expected_version}" ]]; then
        echo "Unexpected ${directory} version: ${actual_version:-unknown}" >&2
        echo "Required version: ${expected_version}" >&2
        exit 1
    fi
}

check_library PU2CLR_SI4735 2.1.8
check_library Tiny4kOLED 2.3.0
check_library TinyOLED-Fonts 1.2.0

mkdir -p "${BUILD_DIR}"

"${CLI}" compile \
    --fqbn "${FQBN}" \
    --libraries "${LIBRARIES_DIR}" \
    --warnings all \
    --build-path "${BUILD_DIR}" \
    "${SKETCH_DIR}"

echo
echo "Build output: ${BUILD_DIR}"
if command -v shasum >/dev/null 2>&1; then
    shasum -a 256 "${BUILD_DIR}/ATS_EX.ino.hex"
fi
