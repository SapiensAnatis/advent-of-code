module Solutions.Day07

open Library

open System.Text.RegularExpressions
open System.Collections.Generic

type private Location =
    | Point of Pos: Pos
    | Offset of Offset: Vec * From: string
    | Between of First: string * Second: string

type private Instruction = { Name: string; Location: Location }

let private pointRegex =
    Regex("^([A-Z]+) is at (\d+),(\d+)$", RegexOptions.Compiled)

let private offsetRegex =
    Regex("^([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+)$", RegexOptions.Compiled)

let private betweenRegex =
    Regex("^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$", RegexOptions.Compiled)

let private (|Point|_|) (line: string) =
    let m = pointRegex.Match line

    if m.Success then
        // m.Groups[0] is the whole match
        let name = m.Groups[1].Value
        let x = m.Groups[2].Value |> int
        let y = m.Groups[3].Value |> int

        let pos = Pos.create x y

        Some(name, Location.Point pos)
    else
        None

let private (|Offset|_|) (line: string) =
    let m = offsetRegex.Match line

    if m.Success then
        let name = m.Groups[1].Value
        let dx = m.Groups[2].Value |> int
        let dy = m.Groups[3].Value |> int
        let from = m.Groups[4].Value

        let vec = Vec.create dx dy

        Some(name, Location.Offset(vec, from))
    else
        None

let private (|Between|_|) (line: string) =
    let m = betweenRegex.Match line

    if m.Success then
        let name = m.Groups[1].Value
        let first = m.Groups[2].Value
        let second = m.Groups[3].Value

        Some(name, Location.Between(first, second))
    else
        None

let private parseInput (lines: string[]) : Map<string, Location list> =
    lines
    |> Array.map (fun l ->
        match l with
        | Point(name, p) -> name, p
        | Offset(name, o) -> name, o
        | Between(name, b) -> name, b
        | _ -> failwith $"Unable to parse line {l}")
    |> Array.groupBy (fun (name, _) -> name) // We can get multiple instructions for the same location
    |> Array.map (fun (name, insArray) -> name, insArray |> Seq.map snd |> List.ofSeq)
    |> Map.ofArray

let private findLocation (dag: Map<string, Location list>) (target: string) : Pos =
    let seen = HashSet<string>()
    let mutable dfsTrail = List.empty

    let rec dfs (node: string) =
        seen.Add node |> ignore

        match dag.TryFind node with
        | Some dependencies ->
            for dependency in dependencies do
                let dependentNodes =
                    match dependency with
                    | Location.Point _ -> []
                    | Location.Offset(_, from) -> [ from ]
                    | Location.Between(first, second) -> [ first; second ]

                for n in dependentNodes do
                    if not (seen.Contains n) then
                        dfs n

            dfsTrail <- node :: dfsTrail
        | None -> ()

    dfs target

    let dependencyOrder = List.rev dfsTrail
    let positions = Dictionary<string, Pos>()

    printfn "%A" dependencyOrder

    for node in dependencyOrder do
        printfn "%A" node

        let position =
            dag[node]
            |> List.map (fun loc ->
                match loc with
                | Location.Point p -> p
                | Location.Offset(vec, from) -> positions[from] + vec
                | Location.Between(first, second) ->
                    let firstPos = positions[first]
                    let secondPos = positions[second]

                    let x2 = firstPos.X + secondPos.X
                    let y2 = firstPos.Y + secondPos.Y

                    assert (x2 % 2 = 0)
                    assert (y2 % 2 = 0)

                    Pos.create (x2 / 2) (y2 / 2))
            |> List.distinct
            |> List.exactlyOne

        positions[node] <- position

    positions[target]


let part1 (lines: string[]) : Pos =
    let dag = parseInput lines
    findLocation dag "SHOVEL"

let part2 (lines: string[]) : Pos =
    let input = parseInput lines

    // In part 2 not every node has an explicit <node> is ... instruction
    // We have to infer where it is using its presence in other offset instructions
    let reciprocalOffsets =
        input
        |> Map.toSeq
        |> Seq.collect (fun (key, locs) ->
            locs
            |> List.choose (fun loc ->
                match loc with
                | Location.Offset(vec, from) -> Some(from, Location.Offset(-vec, key))
                | _ -> None))
        |> Seq.groupBy (fun (name, _) -> name)
        |> Seq.map (fun (name, insArray) -> name, insArray |> Seq.map snd |> List.ofSeq)
        |> Map.ofSeq

    let merged =
        (input, reciprocalOffsets)
        ||> Map.fold (fun acc k v ->
            acc
            |> Map.change k (function
                | Some existing -> Some(existing @ v)
                | None -> Some v))

    findLocation merged "X"
