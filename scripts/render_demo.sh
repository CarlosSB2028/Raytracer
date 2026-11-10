#!/usr/bin/env bash
# Renders the scenes of this repository that need no external image or 3D model, then converts them to PNG
# (when ImageMagick is available). Output goes to ./demo_out/.
#
# Usage: ./scripts/render_demo.sh
#   RAYTRACER_BIN  path of the binary (default ./raytracer)
#   CONFIG_DIR     path of the configs folder (default ./configs)
#
# Requires libconfig++ >= 1.8 (the scene files use trailing commas and the sources index settings with
# std::string, neither of which libconfig 1.7.x accepts).
set -uo pipefail
cd "$(dirname "$0")/.."
BIN="${RAYTRACER_BIN:-./raytracer}"
CFG="${CONFIG_DIR:-./configs}"
OUT=demo_out
mkdir -p "$OUT"
[ -x "$BIN" ] || { echo "Build first: make   (binary not found: $BIN)"; exit 1; }

scenes="lights/phong_reflection materials/refraction primitives/fractal5 materials/perlin_noise lights/ambient_light lights/directional_light"
pass=0; fail=0
for s in $scenes; do
    name=$(basename "$s")
    start=$(date +%s)
    timeout 300 "$BIN" "$CFG/$s.cfg" -o "$OUT/$name.ppm" > "$OUT/$name.log" 2>&1
    # The renderer may print a message after saving, so success is judged on the image itself.
    if [ -s "$OUT/$name.ppm" ] && head -c 2 "$OUT/$name.ppm" | grep -q '^P[36]'; then
        size=$(head -2 "$OUT/$name.ppm" | tail -1)
        echo "PASS  $name  ($size, $(( $(date +%s) - start )) s)"; pass=$((pass+1))
        command -v convert >/dev/null && convert "$OUT/$name.ppm" -resize 1200x "$OUT/$name.png"
    else
        echo "FAIL  $name  (see $OUT/$name.log)"; fail=$((fail+1))
    fi
done
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
