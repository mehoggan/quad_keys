#!/usr/bin/env bash
# Prints the package version for this checkout, from the nearest v<N>.<N>.<N>
# git tag. Needs the tags (actions/checkout with fetch-depth: 0).
#
#   on the tag v1.2.3          1.2.3
#   N commits after it         1.2.3+N.g<sha>   (sorts after the release)
#   no tag in history at all   <AC_INIT version>~git<N>.g<sha>
#                              (sorts before that version's first release)
#
# The same string works as a Debian and as an RPM version.
set -euo pipefail
cd "$(dirname "$0")/.."

sha=$(git rev-parse --short=7 HEAD)
if tag=$(git describe --tags --match 'v[0-9]*' --abbrev=0 2>/dev/null); then
  base=${tag#v}
  base=${base//-/\~}
  ahead=$(git rev-list --count "${tag}..HEAD")
  if [ "$ahead" = 0 ]; then
    echo "$base"
  else
    echo "${base}+${ahead}.g${sha}"
  fi
else
  declared=$(sed -n 's/^AC_INIT(\[[^]]*\], *\[\([^]]*\)\].*/\1/p' configure.ac)
  echo "${declared}~git$(git rev-list --count HEAD).g${sha}"
fi
