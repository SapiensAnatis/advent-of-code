module Solutions.Day06

open System.Collections.Generic

[<Struct>]
type LightId =
    | LightId of int

    member this.Value = let (LightId n) = this in n

let private parseInput (lines: string[]) =
    lines
    |> Array.map (fun line ->
        let dashSplit = line.Split '-'
        assert (dashSplit.Length = 2)

        let lightId = int dashSplit[0]
        let connections = dashSplit[1].Split ',' |> Array.map int |> Array.map LightId

        LightId lightId, connections)
    |> Map.ofArray

let private getFullConnectionLists (connections: Map<LightId, LightId[]>) =
    let mutable result = connections

    for entry in connections do
        for connection in entry.Value do
            result <-
                result
                |> Map.change connection (function
                    | Some existing -> Some(Array.append existing [| entry.Key |])
                    | None -> Some [| entry.Key |])

    result

[<TailCall>]
let rec findMiddle (edge: Map<LightId, LightId[]>) (seen: HashSet<LightId>) (allConnections: Map<LightId, LightId[]>) =
    let mutable newEdge = Map.empty

    for kv in edge do
        for connection in kv.Value do
            if not (Map.containsKey connection edge) && seen.Add connection then
                newEdge <- newEdge |> Map.add connection allConnections[connection]

    if newEdge.Count = 1 then
        newEdge |> Map.keys |> Seq.head
    else
        findMiddle newEdge seen allConnections


let part1 (lines: string[]) : int64 =
    let parsed = parseInput lines

    let allConnections = getFullConnectionLists parsed

    // Basic idea:
    //
    // We know in the example that every node on the outer edge has 2 (corner) or 3 (edge) connections
    // We can immediately select 6 by finding a node with 4 connections BUT this doesn't generalise to
    // the real input as many inner nodes will have 4 connections.
    //
    // Instead, we find the nodes with 2 / 3 connections and identify the outer edge. Then we walk all
    // nodes connected to this outer edge until we have the set of nodes that is the (outer - 1) edge.
    // We walk all nodes connected to _those_, excluding the previously recorded outer edge nodes, which
    // gives us the (outer - 2) edge. Repeat until the set of connected nodes - the set of current edge
    // nodes is of length 1, which is the central node.

    let outerEdge =
        allConnections |> Map.filter (fun _ connections -> connections.Length <= 3)

    let ans = findMiddle outerEdge (HashSet<LightId>()) allConnections

    ans.Value |> int64

let part2 (_lines: string[]) : int64 = failwith "Not implemented"
