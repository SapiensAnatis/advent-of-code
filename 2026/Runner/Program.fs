open System
open System.IO
open System.Diagnostics
open Solutions

let solutions = Map [ 1, [| Day01.part1; Day01.part2 |] ]

let warmup f =
    let out = Console.Out
    Console.SetOut TextWriter.Null

    try
        f ()
    finally
        Console.SetOut out

let run (day: int) (parts: int list) =
    match Map.tryFind day solutions with
    | None ->
        eprintfn "Day %d not implemented" day
        1
    | Some fns ->
        let lines = Library.readInputLines day
        let mutable exitCode = 0

        for p in parts do
            match Array.tryItem (p - 1) fns with
            | None ->
                eprintfn "Day %d has no part %d" day p
                exitCode <- 1
            | Some f ->
                // Warmup / JIT to make timing more accurate
                warmup (fun () -> f lines |> ignore)

                let sw = Stopwatch.StartNew()
                let result = f lines
                sw.Stop()

                printfn "Day %d part %d: %d (in: %.3f ms)" day p result sw.Elapsed.TotalMilliseconds

        exitCode


[<EntryPoint>]
let main args =
    match args with
    | [| day |] -> run (int day) [ 1; 2 ]
    | [| day; ("1" | "2" as part) |] -> run (int day) [ int part ]
    | [||] ->
        let maxDay = Map.maxKeyValue solutions |> fst
        printfn "Day not specified in arguments: defaulting to latest day %d" maxDay
        run maxDay [ 1; 2 ]
    | _ ->
        eprintfn "Usage: ./Runner [day number] [part]"
        1
