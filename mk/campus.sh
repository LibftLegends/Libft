#!/bin/sh
set -eu
umask 077
base="${HOME:?}/goinfre"
if [ ! -d "$base" ] || [ ! -w "$base" ]; then
    echo "Campus builds require a writable $base" >&2
    exit 1
fi
key=$(pwd -P | cksum | awk '{print $1}')
root="$base/voxel-build-${key:?}"
case "$1" in
    campus-clean) rm -rf -- "$root"; exit 0 ;;
    campus) goal=all ;;
    campus-analytics) goal=analytics ;;
    campus-tests) goal=tests ;;
    campus-plan) goal=plan ;;
    *) exit 2 ;;
esac
if [ -L "$root" ]; then
    echo "Refusing symbolic link at $root" >&2
    exit 1
fi
mkdir -p "$root/tmp"
export TMPDIR="$root/tmp" TMP="$root/tmp" TEMP="$root/tmp"
printf 'Campus build directory: %s\n' "$root"
exec "$2" -j1 --no-print-directory CAMPUS_BUILD_DIR="$root" "$goal"
