#!/usr/bin/env bash
# Internal evaluation only. Never substitutes for Developer ID / notarization.
set -euo pipefail
if [ "$#" != 3 ]; then echo "usage: $0 <build-release-dir> <output-dir> <version>" >&2; exit 2; fi
source_dir="$1"
output="$2"
version="$3"
mkdir -p "$output"
output="$(cd "$output" && pwd)"
root="$(mktemp -d)"
trap 'rm -rf "$root"' EXIT
payload="$root/payload"
mkdir -p "$payload/Library/Audio/Plug-Ins/Components" "$payload/Library/Audio/Plug-Ins/VST3"
au="$source_dir/AU/MAGNETO LEGENDS.component"
vst="$source_dir/VST3/MAGNETO LEGENDS.vst3"
for bundle in "$au" "$vst"; do
  test -d "$bundle"
  /usr/bin/codesign --verify --strict "$bundle"
done
/usr/bin/ditto "$au" "$payload/Library/Audio/Plug-Ins/Components/MAGNETO LEGENDS.component"
/usr/bin/ditto "$vst" "$payload/Library/Audio/Plug-Ins/VST3/MAGNETO LEGENDS.vst3"
/usr/bin/pkgbuild --analyze --root "$payload" "$root/components.plist"
python3 - "$root/components.plist" <<'PY'
import plistlib, sys
p=sys.argv[1]
with open(p,'rb') as f: entries=plistlib.load(f)
assert len(entries)==2, entries
for entry in entries:
    entry['BundleIsRelocatable']=False
    entry['BundleOverwriteAction']='upgrade'
with open(p,'wb') as f: plistlib.dump(entries,f)
PY
pkg="$output/MagnetoLegends-$version-macOS-test.pkg"
/usr/bin/pkgbuild --root "$payload" --component-plist "$root/components.plist" --identifier com.libertymusicsoftware.magnetolegends.plugins --version "$version" --install-location / --ownership recommended "$pkg"
test -s "$pkg"
/usr/sbin/pkgutil --expand-full "$pkg" "$root/expanded"
test -d "$root/expanded/Payload/Library/Audio/Plug-Ins/Components/MAGNETO LEGENDS.component"
test -d "$root/expanded/Payload/Library/Audio/Plug-Ins/VST3/MAGNETO LEGENDS.vst3"
cd "$output"
shasum -a 256 "MagnetoLegends-$version-macOS-test.zip" "MagnetoLegends-$version-macOS-test.pkg" > SHA256SUMS.txt
shasum -a 256 -c SHA256SUMS.txt
