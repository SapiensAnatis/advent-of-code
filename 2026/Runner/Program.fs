open System
open Solutions

let solutions = Map [ 1, [| Day01.part1; Day01.part2 |] ]

let run (day: int) (parts: int list) =
    match Map.tryFind day solutions with
    | None ->
        eprintfn "Day %d not implemented" day
        1
    | Some fns ->
        let lines = Library.readInputLines day

        for p in parts do
            match Array.tryItem (p - 1) fns with
            | Some f -> printfn "Day %02d part %d: %d" day p (f lines)
            | None -> eprintfn "Day %02d has no part %d" day p

        0


[<EntryPoint>]
let main args =
    match args with
    | [| day |] -> run (int day) [ 1; 2 ]
    | [| day; part |] -> run (int day) [ int part ]
    | _ ->
        let maxDay = Map.maxKeyValue solutions |> fst
        printfn "Day not specified in arguments: defaulting to latest day %d" maxDay
        run maxDay [ 1; 2 ]
