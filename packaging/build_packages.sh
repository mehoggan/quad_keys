#!/usr/bin/env bash
# Builds the library from this checkout and packages it twice:
#
#   libquad-keys        the shared library
#   libquad-keys-dev    headers, the .so link, the static library and the
#   (-devel on rpm)     pkg-config file; depends on the exact same version
#
#   build_packages.sh deb|rpm OUTPUT_DIRECTORY
#
# Needs the autotools, a C++ compiler, and nfpm on PATH. The version comes
# from packaging/version.sh.
set -euo pipefail

format=${1:-}
output=${2:-}
if [ "$format" != deb ] && [ "$format" != rpm ]; then
  echo "usage: $0 deb|rpm OUTPUT_DIRECTORY" >&2
  exit 2
fi
[ -n "$output" ] || { echo "usage: $0 deb|rpm OUTPUT_DIRECTORY" >&2; exit 2; }

root=$(cd "$(dirname "$0")/.." && pwd)
cd "$root"
mkdir -p "$output"
output=$(cd "$output" && pwd)

export VERSION
VERSION=$(packaging/version.sh)
case "$(uname -m)" in
  x86_64) export ARCH=amd64 ;;
  aarch64) export ARCH=arm64 ;;
  *) export ARCH=$(uname -m) ;;
esac

if [ "$format" = deb ]; then
  libdir=/usr/lib/$(dpkg-architecture -qDEB_HOST_MULTIARCH)
  dev_suffix=dev
  lib_depends=("libc6" "libstdc++6")
  lib_pin="libquad-keys (= ${VERSION})"
else
  libdir=/usr/lib64
  dev_suffix=devel
  lib_depends=("glibc" "libstdc++")
  lib_pin="libquad-keys = ${VERSION}"
fi

work="$root/build-package-$format"
stage="$work/stage"
rm -rf "$work"
mkdir -p "$work"

autoreconf -fi
(cd "$work" && "$root/configure" --prefix=/usr --libdir="$libdir" \
  >configure.log 2>&1) || { cat "$work/configure.log"; exit 1; }
make -C "$work/lib" -j"$(nproc)"
make -C "$work/lib" install DESTDIR="$stage"
make -C "$work" install-quad_keysHEADERS install-pkgconfigDATA DESTDIR="$stage"
find "$stage" -name '*.la' -delete

# nfpm lists each file; collect them from what was really installed, so a
# library version bump needs no edit here.
lib_files="" dev_files=""
for path in "$stage$libdir"/libquad_keys.so.*; do
  name=$(basename "$path")
  if [ -L "$path" ]; then
    lib_files+="  - src: $(readlink "$path")
    dst: $libdir/$name
    type: symlink
"
  else
    lib_files+="  - src: $path
    dst: $libdir/$name
"
  fi
done
dev_files+="  - src: $(readlink "$stage$libdir/libquad_keys.so")
    dst: $libdir/libquad_keys.so
    type: symlink
  - src: $stage/usr/include/quad_keys
    dst: /usr/include/quad_keys
    type: tree
  - src: $stage$libdir/pkgconfig/quad_keys.pc
    dst: $libdir/pkgconfig/quad_keys.pc
"
if [ -f "$stage$libdir/libquad_keys.a" ]; then
  dev_files+="  - src: $stage$libdir/libquad_keys.a
    dst: $libdir/libquad_keys.a
"
fi

depends_yaml=""
for dependency in "${lib_depends[@]}"; do
  depends_yaml+="  - \"$dependency\"
"
done

cat >"$work/nfpm-lib.yaml" <<YAML
name: libquad-keys
arch: ${ARCH}
platform: linux
version: "${VERSION}"
version_schema: none
section: libs
priority: optional
maintainer: Matthew Hoggan <mehoggan@gmail.com>
homepage: https://github.com/mehoggan/quad_keys
description: |
  Quad key tile addressing for Bing, OSGeo and other tile systems.
depends:
${depends_yaml}contents:
${lib_files}scripts:
  postinstall: ${root}/packaging/ldconfig.sh
  postremove: ${root}/packaging/ldconfig.sh
YAML

cat >"$work/nfpm-dev.yaml" <<YAML
name: libquad-keys-${dev_suffix}
arch: ${ARCH}
platform: linux
version: "${VERSION}"
version_schema: none
section: libdevel
priority: optional
maintainer: Matthew Hoggan <mehoggan@gmail.com>
homepage: https://github.com/mehoggan/quad_keys
description: |
  Headers, the development link and the pkg-config file for libquad-keys.
depends:
  - "${lib_pin}"
contents:
${dev_files}
YAML

nfpm package --config "$work/nfpm-lib.yaml" --packager "$format" --target "$output"
nfpm package --config "$work/nfpm-dev.yaml" --packager "$format" --target "$output"
ls -l "$output"
