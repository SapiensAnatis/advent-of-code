#!/usr/bin/env bash

set -euo pipefail

if [ $# != 1 ]; then
    echo "Usage: ./create_day.sh <day_number>"
    exit 1
fi

cd "$(dirname "${BASH_SOURCE[0]}")"

day_num=$((10#$1))
day_name=$(printf "Day%02d" "$day_num")

mkdir -p "./Solutions/$day_name"

touch "./Solutions/${day_name}/input.txt"
touch "./Solutions/${day_name}/example.txt"

# ==== Generate puzzle solution file ====

solution_file_name="./Solutions/$day_name/$day_name.fs"

if [ ! -f "$solution_file_name" ]; then
  cat > "$solution_file_name" <<EOF
module Solutions.$day_name

let part1 (_lines: string[]) : int64 = failwith "Not implemented"

let part2 (_lines: string[]) : int64 = failwith "Not implemented"
EOF
fi

# ==== Generate puzzle test file ====

test_file_name="./Tests/$day_name.fs"

if [ ! -f "$test_file_name" ]; then
  cat > "$test_file_name" << EOF
namespace Tests

open Xunit
open Library
open Solutions

type $day_name() =
    [<Fact>]
    member _.\`\`Part 1 example\`\`() =
        let lines = readExampleLines $day_num
        Assert.Equal(0L, $day_name.part1 lines)

    [<Fact>]
    member _.\`\`Part 2 example\`\`() =
        let lines = readExampleLines $day_num
        Assert.Equal(0L, $day_name.part2 lines)
EOF
fi

# ==== Update runner definitions ====

{
  echo "module Days"
  echo
  echo "open Solutions"
  echo
  echo "let solutions ="
  echo "    Map ["
  for d in Solutions/Day*/; do
    n=$(basename "$d"); n=${n#Day}
    echo "        $n, [| Day$n.part1 >> string; Day$n.part2 >> string |]"
  done
  echo "    ]"
} > Runner/Days.fs
