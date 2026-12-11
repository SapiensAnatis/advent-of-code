open System
open System.IO
open System.Diagnostics
open System.Runtime.CompilerServices

[<MethodImpl(MethodImplOptions.NoInlining)>]
let sink (x: 'T) = GC.KeepAlive(box x)

let warmup (f: unit -> 'T) =
    let original = Console.Out

    try
        try
            Console.SetOut TextWriter.Null
            sink (f ())
        with _ ->
            ()
    finally
        Console.SetOut original

let run (day: int) (parts: int list) =
    match Map.tryFind day Days.solutions with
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
#if !DEBUG
                warmup (fun () -> f lines)
#endif

                let sw = Stopwatch.StartNew()
                let result = f lines
                sw.Stop()

                Console.WriteLine $"Day {day} part {p}: {result} (in: {sw.Elapsed.TotalMilliseconds:F3} ms)"

        exitCode

let runAllDays () =
    Days.solutions |> Map.keys |> Seq.map (fun day -> run day [ 1; 2 ]) |> Seq.max // Take worst exit code

[<EntryPoint>]
let main args =
    match args with
    | [| "all" |] -> runAllDays ()
    | [| day |] -> run (int day) [ 1; 2 ]
    | [| day; "1" | "2" as part |] -> run (int day) [ int part ]
    | [||] ->
        let maxDay = Map.maxKeyValue Days.solutions |> fst
        Console.WriteLine $"Day not specified in arguments. Defaulting to latest day: {maxDay}"
        run maxDay [ 1; 2 ]
    | _ ->
        Console.Error.WriteLine "Usage: ./Runner [day number] [part]"
        1
