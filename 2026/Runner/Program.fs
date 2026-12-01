open System
open System.IO
open System.Diagnostics
open Solutions

let solutions = Map [ 1, [| Day01.part1; Day01.part2 |] ]

let run (day: int) (parts: int list) =
    match Map.tryFind day solutions with
    | None ->
        Console.Error.WriteLine $"Day {day} not implemented"
        1
    | Some fns ->
        let lines = Library.readInputLines day
        let mutable exitCode = 0

        for p in parts do
            match Array.tryItem (p - 1) fns with
            | None ->
                Console.Error.WriteLine $"Day {day} not implemented"
                exitCode <- 1
            | Some f ->
                let sw = Stopwatch.StartNew()
                let result = f lines
                sw.Stop()

                Console.WriteLine $"Day {day} part {p}: {result} (in: {sw.Elapsed.TotalMilliseconds:F3} ms)"

        exitCode


[<EntryPoint>]
let main args =
    match args with
    | [| day |] -> run (int day) [ 1; 2 ]
    | [| day; "1" | "2" as part |] -> run (int day) [ int part ]
    | [||] ->
        let maxDay = Map.maxKeyValue solutions |> fst
        Console.WriteLine $"Day not specified in arguments: defaulting to latest day {maxDay}"
        run maxDay [ 1; 2 ]
    | _ ->
        Console.Error.WriteLine "Usage: ./Runner [day number] [part]"
        1
