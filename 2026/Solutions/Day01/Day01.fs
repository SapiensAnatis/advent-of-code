module Solutions.Day01

let part1 (lines: string[]) : int64 =
    lines
    |> Array.map int64
    |> Array.countBy id
    |> Array.sortByDescending snd
    |> Array.truncate 3
    |> Array.map fst
    |> Array.fold (*) 1L
