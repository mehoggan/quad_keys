#!/usr/bin/env bash
# Installs the built packages and compiles and runs a program against them
# through pkg-config, so a package that builds but cannot be used fails here.
#   smoke_test.sh deb|rpm PACKAGE_DIRECTORY
set -euo pipefail

format=${1:?deb or rpm}
packages=$(cd "${2:?package directory}" && pwd)

if [ "$format" = deb ]; then
  ${SUDO:-sudo} apt-get install -y "$packages"/*.deb
else
  ${SUDO:-} dnf install -y "$packages"/*.rpm
fi

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cat >"$tmp/check.cpp" <<'CPP'
#include <quad_keys/quad_key.h>

// Central London at zoom 10 is column 511 of the slippy-map grid.
int main() {
  const quad_keys::QuadKey key =
      quad_keys::QuadKey::get_key_from_longitude_latitude_at_depth(
          quad_keys::Type::Bing,
          quad_keys::GeoCoordinate2d(quad_keys::Longitude(-0.1278),
                                     quad_keys::Latitude(51.5074)),
          10);
  return key.get_col() == 511 ? 0 : 1;
}
CPP
g++ -std=c++17 "$tmp/check.cpp" -o "$tmp/check" \
  $(pkg-config --cflags --libs quad_keys)
"$tmp/check"
echo "smoke test passed"
