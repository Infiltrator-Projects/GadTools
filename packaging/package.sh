#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/.."
umask 022
version=$(<VERSION)
revision=$(git rev-parse HEAD)
profile=${1:-portable}
out=${2:-dist}
arch=$(dpkg --print-architecture)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ && $arch == amd64 ]]
case "$profile" in
  portable) flags="-O2" ;;
  native) flags="-O2 -march=native"; version+=+native1 ;;
  aggressive) flags="-O3 -march=native -flto"; version+=+native1 ;;
  *) exit 2 ;;
esac
git diff --quiet HEAD --
export SOURCE_DATE_EPOCH=$(git show -s --format=%ct HEAD)
make -B CXXFLAGS="$flags" all
mkdir -p "$out"
root=$(mktemp -d)
chmod 755 "$root"
trap 'rm -rf -- "$root"' EXIT
install -Dm644 build/gadtools.so "$root/System/Libraries/gadtools.so"
install -Dm644 README.md "$root/usr/share/doc/gadtools/README.md"
install -d -m755 "$root/DEBIAN"
cat > "$root/DEBIAN/control" <<CONTROL
Package: gadtools
Version: $version
Architecture: $arch
Section: libs
Priority: optional
Maintainer: Infiltrator Projects <noreply@infiltrator-projects.invalid>
Homepage: https://github.com/Infiltrator-Projects/GadTools
Replaces: infiltrator-file-requester (<< 0.3.0)
X-Infiltrator-Source-Revision: $revision
X-Infiltrator-Native-Profile: $profile
Description: GadTools
 Menus, toolbars, text fields and dialog controls.
CONTROL
dpkg-deb --root-owner-group -Zxz --build "$root" "$out/gadtools_${version}_${arch}.deb"
