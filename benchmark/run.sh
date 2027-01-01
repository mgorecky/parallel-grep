#!/usr/bin/env bash
set -euo pipefail

data=build/benchmark-data
[ -d "$data" ] || python3 benchmark/generate_data.py "$data"

for set in small medium big; do
	echo "== $set"
	hyperfine --shell=none --warmup 3 --output=pipe \
		--parameter-list threads 1,2,4,8,16 \
		"build/release/pargrep -j {threads} needle $data/$set"
	hyperfine --shell=none --warmup 3 --output=pipe \
		"grep -rnF needle $data/$set"
done