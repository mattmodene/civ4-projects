#!/usr/bin/env bash
# tools/stage.sh
#
# Purpose: put the built module into a "stage": a folder civ4ml-manager can install from (HOST-007 in
#          civ4-mod-loader). It writes only that folder and touches no game folder.
# Authors: Matt Modene (@mattmodene)
#
# Usage: bash tools/stage.sh LOADER_DIR STAGE_CHECK OUT MODULE     (run from the example's folder; `make stage` does)

set -euo pipefail

[ $# -eq 4 ] || { echo "usage: stage.sh LOADER_DIR STAGE_CHECK OUT MODULE" >&2; exit 2; }
loader=$1
stage_check=$2
out=$3
root=$PWD
name=$4
producer=$name                    # a name for your project (A-Z a-z 0-9 . _ -); the module name will do
version=$(sed -n 's/^version=//p' "module/$name.module.ini")

# The loader's staging helpers build in a temporary folder and swap it in only when everything passed.
# shellcheck source=/dev/null
. "$loader/tools/lib-stage.sh"
# shellcheck source=/dev/null
. "$loader/tools/lib-stage-atomic.sh"
STAGE_REFRESH_CHECKER=("$stage_check" --accept for-play)
stage_check_target stage "$out" "$root" 0 "$producer" for-play || exit 1
stage_atomic_begin "$out"

stage_copy "$root" "build/$name.dll"          "$STAGE_TMP" "civ4ml/modules/$name.dll"
stage_copy "$root" "module/$name.module.ini"  "$STAGE_TMP" "civ4ml/modules/$name.module.ini"
stage_copy "$root" "module/$name.ini"         "$STAGE_TMP" "civ4ml/civ4ml.ini"
# The DLL holds a little of the loader's own code, so its MIT notice travels with it. Never installed.
stage_copy "$root" "$loader/LICENSE"          "$STAGE_TMP" "tools/licenses/civ4-mod-loader-LICENSE.txt"
printf '[stage]\nformat=1\nkind=for-play\nproducer=%s\nproducer_version=%s\n' "$producer" "$version" \
    > "$STAGE_TMP/stage.ini"
stage_write_manifest "$STAGE_TMP"

"$stage_check" --accept for-play "$STAGE_TMP"
stage_atomic_commit
echo "staged: $out"
