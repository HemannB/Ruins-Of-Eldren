#!/bin/sh
set -eu

game_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)

cmake -S "$game_dir" -B "$game_dir/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$game_dir/build" --parallel
exec "$game_dir/build/ruins_of_eldren"
