module Solutions.Day06

open System.Collections.Generic
open Library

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
        let connections = dashSplit[1].Split ',' |> Array.map (int >> LightId)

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
let rec private findMiddleImpl (edge: LightId list) (seen: HashSet<LightId>) (allConnections: Map<LightId, LightId[]>) =
    let mutable newEdge = []

    for node in edge do
        for connection in allConnections[node] do
            if seen.Add connection then
                newEdge <- connection :: newEdge

    match newEdge with
    | [ centre ] -> centre
    | [] -> failwith "no unique centre"
    | _ -> findMiddleImpl newEdge seen allConnections

let private findMiddle (edge: LightId list) (allConnections: Map<LightId, LightId[]>) =
    findMiddleImpl edge (HashSet<LightId> edge) allConnections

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
    //
    // Visually you can imagine this as like a spiral that closes in on the edge of the graph. I don't
    // know if there's a name for this, but it seemed like the only way to get the center without actually
    // laying out the entire graph.

    let outerEdge =
        allConnections
        |> Map.filter (fun _ connections -> connections.Length <= 3)
        |> Map.keys
        |> Seq.toList

    let ans = findMiddle outerEdge allConnections

    ans.Value |> int64

type Constraint =
    { BoundTo: LightId
      DegreesRemoved: int }

let mergeMin (a: Map<'K, 'V>) (b: Map<'K, 'V>) =
    b
    |> Map.fold
        (fun acc key value ->
            acc
            |> Map.change key (function
                | Some existing -> Some(min existing value)
                | None -> Some value))
        a

let part2Parameterized (lines: string[]) (constraints: (LightId * Pos) list) (_targetLight: LightId) : Pos =

    // MY NEW IDEA
    // Iterate through constraints and draw an expanding radius each time until we find the target point
    // Then produce 3 constraints of { BoundTo = a; Distance = b; }
    // This produces 3 distances that the coordinates of the target point have to satisfy
    // In taxicab geometry a radius is a diamond rather than a circle (I think) so with 3 diamonds that intersect one another you are guaranteed to produce a point

    Pos.create 0 0

let part2 (lines: string[]) : Pos =
    part2Parameterized
        lines
        [ LightId 1, Pos.create 47 30
          LightId 2, Pos.create 29 59
          LightId 3, Pos.create 56 35 ]
        (LightId 2026)
