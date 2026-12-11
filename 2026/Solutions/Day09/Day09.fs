module Solutions.Day09

open Library

open System
open System.Numerics
open System.Collections.Generic

[<Flags>]
type Connectivity =
    | None = 0
    | UpDown = 1
    | UpRight = 2
    | LeftRight = 4
    | DownRight = 8
    | DownLeft = 16
    | UpLeft = 32

let connectsUp (c: char) =
    match c with
    | '|'
    | 'L'
    | 'J' -> true
    | _ -> false

let (|ConnectsUp|) = connectsUp

let connectsRight (c: char) =
    match c with
    | '-'
    | 'L'
    | 'F' -> true
    | _ -> false

let (|ConnectsRight|) = connectsRight

let connectsDown (c: char) =
    match c with
    | '|'
    | '7'
    | 'F' -> true
    | _ -> false

let (|ConnectsDown|) = connectsDown

let connectsLeft (c: char) =
    match c with
    | '-'
    | '7'
    | 'J' -> true
    | _ -> false

let (|ConnectsLeft|) = connectsLeft

let getConnectivity pos grid =
    let up = Pos.create pos.X (pos.Y - 1)

    let right = Pos.create (pos.X + 1) pos.Y

    let down = Pos.create pos.X (pos.Y + 1)

    let left = Pos.create (pos.X - 1) pos.Y

    let aboveMask = Connectivity.UpDown ||| Connectivity.UpLeft ||| Connectivity.UpRight

    let rightMask =
        Connectivity.LeftRight ||| Connectivity.UpRight ||| Connectivity.DownRight

    let downMask =
        Connectivity.UpDown ||| Connectivity.DownLeft ||| Connectivity.DownRight

    let leftMask =
        Connectivity.LeftRight ||| Connectivity.UpLeft ||| Connectivity.DownLeft

    let mutable possible =
        Connectivity.UpDown
        ||| Connectivity.UpRight
        ||| Connectivity.LeftRight
        ||| Connectivity.DownRight
        ||| Connectivity.DownLeft
        ||| Connectivity.UpLeft

    match Grid.tryAt up grid with
    | ValueSome(ConnectsDown true) -> possible <- possible &&& aboveMask
    | ValueSome '.' -> ()
    | _ -> possible <- possible &&& ~~~aboveMask

    match Grid.tryAt right grid with
    | ValueSome(ConnectsLeft true) -> possible <- possible &&& rightMask
    | ValueSome '.' -> ()
    | _ -> possible <- possible &&& ~~~rightMask

    match Grid.tryAt down grid with
    | ValueSome(ConnectsUp true) -> possible <- possible &&& downMask
    | ValueSome '.' -> ()
    | _ -> possible <- possible &&& ~~~downMask

    match Grid.tryAt left grid with
    | ValueSome(ConnectsRight true) -> possible <- possible &&& leftMask
    | ValueSome '.' -> ()
    | _ -> possible <- possible &&& ~~~leftMask

    possible

let findTrace (grid: Grid) (pos: Pos) =

    // If we have too many ambiguous spaces adjacent to the square, we will have something that does not make sense,
    // like Connectivity.UpRight & Connectivity.Right. Simply ignoring these results should make our
    // placements correct

    match getConnectivity pos grid with
    | Connectivity.UpDown -> ValueSome '|'
    | Connectivity.LeftRight -> ValueSome '-'
    | Connectivity.UpRight -> ValueSome 'L'
    | Connectivity.DownLeft -> ValueSome '7'
    | Connectivity.DownRight -> ValueSome 'F'
    | Connectivity.UpLeft -> ValueSome 'J'
    | _ -> ValueNone



[<TailCall>]
let rec fillUnknowns (grid: Grid) =
    let changes =
        Grid.allPoints grid
        |> Seq.filter (fun p -> Grid.at p grid = '.')
        |> Seq.choose (fun p ->
            match findTrace grid p with
            | ValueSome c -> Some(p, c)
            | ValueNone -> None)
        |> Seq.toArray

    if changes.Length <> 0 then
        for pos, change in changes do
            Grid.set pos change grid

        fillUnknowns grid
    else
        ()

let getPrintTime (grid: Grid) =
    Grid.allPoints grid
    |> Seq.sumBy (fun p ->
        let basePrintTime =
            match Grid.at p grid with
            | '|' -> 2L
            | '-' -> 3L
            | 'F' -> 5L
            | '7' -> 7L
            | 'L' -> 11L
            | 'J' -> 13L
            | _ -> 0

        let posFactor = 1L + int64 p.Y + 1000L * int64 p.X

        basePrintTime * posFactor)

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines

    fillUnknowns grid

    getPrintTime grid

type DfsStep =
    | Go
    | Update of ChangeSquare: char
    | Undo of OriginalSquare: Option<char>

let backtrackingDfs (grid: Grid) =
    let initialPos =
        Grid.allPoints grid |> Seq.filter (fun p -> Grid.at p grid <> '#') |> Seq.head

    let seen = HashSet<Pos>()
    let stack = Stack<Pos * DfsStep> [ (initialPos, Go) ]

    let mutable success = false

    let expectedPathLength =
        Grid.allPoints grid |> Seq.filter (fun p -> Grid.at p grid <> '#') |> Seq.length

    while stack.Count <> 0 && not success do
        let pos, step = stack.Pop()

        match step with
        | Undo original ->
            match original with
            | Some c -> Grid.set pos c grid
            | None -> ()

            seen.Remove pos |> ignore // We may fail to remove if we have an Undo from a Go followed by an Undo from an Update right afterwards for the same square
        | Update changeSquare ->
            let original = Grid.at pos grid
            Grid.set pos changeSquare grid
            stack.Push(pos, Undo(Some original))

            // Check we haven't blocked off any nodes. For example, if we have just changed
            //
            // F-.. -> F--.
            // L-J#    L-J#
            //
            // We know this is incorrect because the J is now blocked and can never become part of the cycle.
            // Each node must have an entry and an exit.

            let brokenConnectivity =
                Grid.cardinalNeighbours pos grid
                |> Array.exists (fun f -> getConnectivity f grid = Connectivity.None)

            if not brokenConnectivity then
                stack.Push(pos, Go)
        | Go ->
            if not (seen.Add pos) then
                failwithf
                    "Instruction %A encountered duplicate square (should have checked when enumerating neighbours)"
                    (pos, step)


            stack.Push(pos, Undo None)

            let square = Grid.at pos grid

            let availableMoves =
                match square with
                | '|' -> [| Vec.create 0 1; Vec.create 0 -1 |]
                | '-' -> [| Vec.create 1 0; Vec.create -1 0 |]
                | 'F' -> [| Vec.create +1 0; Vec.create 0 1 |]
                | '7' -> [| Vec.create -1 0; Vec.create 0 1 |]
                | 'L' -> [| Vec.create 1 0; Vec.create 0 -1 |]
                | 'J' -> [| Vec.create -1 0; Vec.create 0 -1 |]
                | _ -> failwithf "Encountered unexpected square %c" square


            let availableSquares =
                availableMoves
                |> Array.map (fun m -> pos + m)
                |> Array.filter (fun p -> Grid.inBounds p grid)

            if Array.contains initialPos availableSquares && seen.Count = expectedPathLength then
                success <- true
            else
                let newSquares = availableSquares |> Array.filter (seen.Contains >> not)

                printfn "Seen: %d / %d" seen.Count expectedPathLength

                for newPos in newSquares do
                    if Grid.at newPos grid = '.' then
                        let conn = getConnectivity newPos grid

                        if conn.HasFlag Connectivity.UpDown then
                            stack.Push(newPos, Update '|')

                        if conn.HasFlag Connectivity.UpRight then
                            stack.Push(newPos, Update 'L')

                        if conn.HasFlag Connectivity.LeftRight then
                            stack.Push(newPos, Update '-')

                        if conn.HasFlag Connectivity.DownRight then
                            stack.Push(newPos, Update 'F')

                        if conn.HasFlag Connectivity.DownLeft then
                            stack.Push(newPos, Update '7')

                        if conn.HasFlag Connectivity.UpLeft then
                            stack.Push(newPos, Update 'J')

                    else
                        stack.Push(newPos, Go)

    // printfn "Stack: %A" stack

    if success then Ok() else Error "Failed to find loop"


let part2 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines

    fillUnknowns grid

    // printfn "%O" grid

    match backtrackingDfs grid with
    | Ok _ -> ()
    | Error e -> failwith e

    // printf "%O" grid

    getPrintTime grid
