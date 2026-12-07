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

[<TailCall>]
let rec private bfs
    (seen: HashSet<LightId>)
    (queue: Queue<LightId * int>)
    (target: LightId)
    (allConnections: Map<LightId, LightId[]>)
    =
    if queue.Count = 0 then
        None
    else
        let pos, distance = queue.Dequeue()

        if pos = target then
            Some distance
        else
            for connection in allConnections[pos] do
                if seen.Add connection then
                    queue.Enqueue(connection, distance + 1)

            bfs seen queue target allConnections


let private getTargetDistance (start: LightId) (target: LightId) (allConnections: Map<LightId, LightId[]>) =
    let seen = HashSet<LightId> [ start ]
    let queue = Queue<LightId * int>()
    queue.Enqueue(start, 0)

    match bfs seen queue target allConnections with
    | Some distance -> distance
    | None -> failwith "No route to target"


type private Boundary =
    { MinU: int
      MaxU: int
      MinV: int
      MaxV: int }

let private findTaxicabIntersection (circles: (Pos * int) list) =
    let boxes =
        [| for pos, radius in circles do
               // Transform into non-rotated square geometry (we will call these co-ordinates u and v rather than x and y)
               let uvCoords = Pos.create (pos.X + pos.Y) (pos.X - pos.Y)

               { MinU = uvCoords.X - radius
                 MaxU = uvCoords.X + radius
                 MinV = uvCoords.Y - radius
                 MaxV = uvCoords.Y + radius } |]

    let allIntersection =
        boxes
        |> Array.reduce (fun acc b ->
            { MinU = max acc.MinU b.MinU
              MaxU = min acc.MaxU b.MaxU
              MinV = max acc.MinV b.MinV
              MaxV = min acc.MaxV b.MaxV })

    let candidatePoints =
        [| for u in allIntersection.MinU .. allIntersection.MaxU do
               for v in allIntersection.MinV .. allIntersection.MaxV do
                   if (u + v) % 2 = 0 then // Ensure this doesn't translate back to a decimal co-ordinate
                       Pos.create u v |]
        |> Array.map (fun pos ->
            // Back to X, Y system
            { X = (pos.X + pos.Y) / 2
              Y = (pos.X - pos.Y) / 2 })

    candidatePoints
    |> Array.filter (fun candidate ->
        List.forall
            (fun (circle, distance) -> abs (candidate.X - circle.X) + abs (candidate.Y - circle.Y) = distance)
            circles)

let findLightPosition
    (allConnections: Map<LightId, LightId[]>)
    (constraints: (LightId * Pos) list)
    (targetLight: LightId)
    =
    // The idea behind this one:
    //
    // We have three point constraints of certain lights that have to be in particular locations.
    // We do a breadth first search along all of the connections to work out the distance to the target
    // light from each constrained point.
    //
    // After that, we have a taxicab geometry situation where we have three radii from the constraint
    // points, and then wherever all three circles meet is the position of the target point.

    let circles =
        constraints
        |> List.map (fun (light, pos) -> pos, getTargetDistance light targetLight allConnections)

    findTaxicabIntersection circles


let part2Parameterized (lines: string[]) (constraints: (LightId * Pos) list) (target: LightId) =
    let parsed = parseInput lines
    let allConnections = getFullConnectionLists parsed



    let corners =
        allConnections
        |> Map.filter (fun _ connections -> connections.Length = 2)
        |> Map.keys
        |> Seq.toArray

    assert (corners.Length = 4)

    let cornerCandidates =
        corners
        |> Seq.map (fun l -> l, findLightPosition allConnections constraints l)
        |> Map.ofSeq


    let c0, c1, c2, c3 = corners.[0], corners.[1], corners.[2], corners.[3]

    let solvedCorners =
        seq {
            for p0 in cornerCandidates[c0] do
                for p1 in cornerCandidates[c1] do
                    for p2 in cornerCandidates[c2] do
                        for p3 in cornerCandidates[c3] do
                            let pts = [ p0; p1; p2; p3 ]
                            let xs = pts |> List.map _.X |> List.distinct
                            let ys = pts |> List.map _.Y |> List.distinct

                            if pts |> List.distinct |> List.length = 4 && xs.Length = 2 && ys.Length = 2 then
                                let width = List.max xs - List.min xs + 1
                                let height = List.max ys - List.min ys + 1

                                if width * height = allConnections.Count then
                                    yield [ c0, p0; c1, p1; c2, p2; c3, p3 ]
        }
        |> Seq.exactlyOne

    let constraints = solvedCorners @ constraints

    findLightPosition allConnections constraints target |> Seq.exactlyOne

let part2 (lines: string[]) =
    let constraints =
        [ LightId 1, Pos.create 47 30
          LightId 2, Pos.create 29 59
          LightId 3, Pos.create 56 35 ]

    part2Parameterized lines constraints (LightId 2026)
