#!/bin/sh
# story.sh : one command for everything (Mac and Linux). On Windows, use story.bat.
#   check                                        looks for the C++ compiler and FFmpeg
#   new PROJECT [--from simple|marathon|otis|emus]   starts a story from a ready template
#   voice PROJECT RECORDING.m4a                  cleans your voice and finds the time of every word (captions and mouth)
#   sound PROJECT                                music and effects made by code, with the voice on top
#   measure PROJECT                              checks that the camera never stops
#   proof PROJECT SCENE:frame,frame ...          a few frames, fast, in one sheet (proof.jpg)
#   draft PROJECT                                the whole film at half size
#   final PROJECT [--only SCENE,SCENE]           1080 x 1920. --only redoes just those scenes
# Options: --out FILE.mp4   --clean (no captions, no sound)   --rays 6 (cleaner and slower)
# To keep part of the computer free: CORES=6 story.sh final PROJECT
# The render picks up where it stopped: if it crashes, run the same command again.
set -e
A=$(cd "$(dirname "$0")" && pwd); CXX=${CXX:-c++}; OP="-std=c++20 -O3 -ffp-contract=fast -fno-math-errno -pthread"
die() { echo "ERROR: $1" >&2; exit 1; }
compiler() { command -v "$CXX" >/dev/null 2>&1 && echo 'int main(){struct{int a;}b{.a=0};return b.a;}' | "$CXX" -std=c++20 -x c++ - -o /dev/null 2>/dev/null; }
case "${1:-}" in
  ""|-h|--help|help) sed -n '2,13p' "$0" | cut -c3-; exit 0;;
  check)
    r=0; if compiler; then echo "ok       C++ compiler"; else echo "MISSING  C++ compiler  ->  Mac: xcode-select --install | Linux: apt install g++"; r=1; fi
    if command -v "${FFMPEG:-ffmpeg}" >/dev/null 2>&1; then echo "ok       FFmpeg"; else echo "MISSING  FFmpeg  ->  Mac: brew install ffmpeg | Linux: apt install ffmpeg"; r=1; fi
    if command -v whisper-cli >/dev/null 2>&1; then echo "ok       whisper.cpp (needs a model in ~/.cache/whisper.cpp or WHISPER_MODEL)"; else echo "note     whisper.cpp is not installed. It is free and optional: it makes the word timing more accurate"; fi
    echo "disk     $(df -h "$A" | awk 'NR==2{print $4}') free (a 40 s film uses about 1.5 GB while rendering)"; exit $r;;
  new)
    P=${2:-}; [ -n "$P" ] || die "give the project a name"; M=simple; [ "${3:-}" = "--from" ] && M=${4:-}; [ -n "$M" ] && [ -d "$A/templates/$M" ] || die "there is no template called $M. Templates: simple, marathon, otis, emus"; [ ! -e "$P" ] || die "$P already exists. Pick another name"
    mkdir -p "$(dirname "$P")"; cp -R "$A/templates/$M" "$P"; rm -rf "$P/_work"; echo "created: $P"; echo "edit in this order: script.tsv, shots.hpp (camera), places.hpp (sets), characters.hpp, sound.hpp"; exit 0;;
  voice|sound|measure|proof|scenery|draft|final) ;;
  *) die "unknown command $1. Run story.sh with nothing to see the list";;
esac
P=${2:-}; [ -n "$P" ] || die "missing project folder"; [ -f "$P/story.cpp" ] || die "could not find $P/story.cpp. Create it with: story.sh new $P"
command -v "${FFMPEG:-ffmpeg}" >/dev/null 2>&1 || die "FFmpeg is missing. Run: story.sh check"
mkdir -p "$P/_work"; B="$P/_work/film"
if [ ! -x "$B" ] || [ -n "$(find "$P" "$A/cpp" -maxdepth 1 \( -name '*.hpp' -o -name '*.cpp' \) -newer "$B" | head -1)" ]; then
  compiler || die "the C++ compiler is missing. Run: story.sh check"; echo "   compiling..."
  N=-march=native; echo 'int main(){}' | "$CXX" $N -x c++ - -o /dev/null 2>/dev/null || N=
  "$CXX" --version 2>/dev/null | grep -q clang && OP="$OP -Werror=reorder-init-list"
  if ! "$CXX" $OP $N -I "$A/cpp" "$P/story.cpp" -o "$B.new" 2>"$P/_work/error.txt"; then grep -E 'error' "$P/_work/error.txt" | head -6 >&2; die "the story did not compile. Above: file, line and reason. Full text in $P/_work/error.txt"; fi
  mv "$B.new" "$B"
fi
SKILL="$A" exec "$B" "$@"
