#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
VERSION="${VERSION:-2.0.0}"
DIST_DIR="${DIST_DIR:-dist}"
ARCHIVE="boxart-nx-v${VERSION}.zip"
CONTENT_DIR="atmosphere/contents/010000000000B0A7"

cd "$ROOT_DIR"
make clean all

for required in \
    "out/switch/boxart-nx/boxart-nx.nro" \
    "out/${CONTENT_DIR}/exefs.nsp" \
    "out/${CONTENT_DIR}/toolbox.json" \
    "out/${CONTENT_DIR}/flags/boot2.flag"
do
    if [[ ! -f "$required" ]]; then
        printf 'Missing required release file: %s\n' "$required" >&2
        exit 1
    fi
done

mkdir -p "$DIST_DIR"
rm -f "$DIST_DIR/$ARCHIVE"
(
    cd out
    zip -X -r "../$DIST_DIR/$ARCHIVE" atmosphere switch
)

expected="$(printf '%s\n' \
    "atmosphere/contents/010000000000B0A7/exefs.nsp" \
    "atmosphere/contents/010000000000B0A7/flags/boot2.flag" \
    "atmosphere/contents/010000000000B0A7/toolbox.json" \
    "switch/boxart-nx/boxart-nx.nro" | sort)"
actual="$(unzip -Z1 "$DIST_DIR/$ARCHIVE" | grep -v '/$' | sort)"
if [[ "$actual" != "$expected" ]]; then
    printf 'Release archive contents do not match the SD-root layout:\n%s\n' "$actual" >&2
    exit 1
fi

printf 'Created and verified %s\n' "$DIST_DIR/$ARCHIVE"
