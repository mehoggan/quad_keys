#!/usr/bin/env bash
# Installs a pinned nfpm (https://nfpm.goreleaser.com), which builds both the
# .deb and the .rpm from one description. The download is checked against
# the release's published checksums.
#   install_nfpm.sh [DIRECTORY]      (default /usr/local/bin)
set -euo pipefail

version=2.49.0
directory=${1:-/usr/local/bin}
case "$(uname -m)" in
  x86_64) arch=x86_64 ;;
  aarch64) arch=arm64 ;;
  *) echo "unsupported architecture $(uname -m)" >&2; exit 1 ;;
esac

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
base="https://github.com/goreleaser/nfpm/releases/download/v${version}"
file="nfpm_${version}_Linux_${arch}.tar.gz"
curl -fsSL -o "$tmp/$file" "$base/$file"
curl -fsSL -o "$tmp/checksums.txt" "$base/nfpm_${version}_checksums.txt"
(cd "$tmp" && grep " ${file}\$" checksums.txt | sha256sum -c -)
tar -xzf "$tmp/$file" -C "$tmp" nfpm
install -m 0755 "$tmp/nfpm" "$directory/nfpm"
"$directory/nfpm" --version
