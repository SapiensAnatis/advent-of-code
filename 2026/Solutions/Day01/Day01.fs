module Solutions.Day01

let private impl sortBy (lines: string[]) : int64 =
    lines
    |> Array.map int64
    |> Array.countBy id
    |> sortBy snd
    |> Array.truncate 3
    |> Array.map fst
    |> Array.fold (*) 1L

let part1 (lines: string[]) : int64 = impl Array.sortByDescending lines

let part2 (lines: string[]) : int64 = impl Array.sortBy lines
