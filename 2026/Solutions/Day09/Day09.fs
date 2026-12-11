module Solutions.Day09

open Library

open System
open System.Numerics

[<Flags>]
type Connectivity =
    | None = 0
    | UpDown = 1
    | UpRight = 2
    | LeftRight = 4
    | DownRight = 8
    | DownLeft = 16
    | UpLeft = 32

module Connectivity =
    let all =
        Connectivity.UpDown
        ||| Connectivity.UpRight
        ||| Connectivity.LeftRight
        ||| Connectivity.DownRight
        ||| Connectivity.DownLeft
        ||| Connectivity.UpLeft

    let count (p: Connectivity) = BitOperations.PopCount(uint32 p)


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

    let mutable possible = Connectivity.all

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

    let charFromConnectivity conn =
        match conn with
        | Connectivity.UpDown -> ValueSome '|'
        | Connectivity.LeftRight -> ValueSome '-'
        | Connectivity.UpRight -> ValueSome 'L'
        | Connectivity.DownLeft -> ValueSome '7'
        | Connectivity.DownRight -> ValueSome 'F'
        | Connectivity.UpLeft -> ValueSome 'J'
        | _ -> ValueNone

    let conn = getConnectivity pos grid

    charFromConnectivity conn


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

let part2 (_lines: string[]) : int64 = failwith "Not implemented"
