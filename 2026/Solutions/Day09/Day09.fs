module Solutions.Day09

open Library

open System

[<Flags>]
type Connectivity =
    | None = 0
    | Up = 1
    | Right = 2
    | Down = 4
    | Left = 8

let findTrace (grid: Grid) (pos: Pos) =

    let above = Pos.create pos.X (pos.Y - 1)
    let right = Pos.create (pos.X + 1) pos.Y
    let down = Pos.create pos.X (pos.Y + 1)
    let left = Pos.create (pos.X - 1) pos.Y

    let getConnectivity considerDots =
        let mutable connectivity = Connectivity.None

        match Grid.tryAt above grid with
        | ValueSome '|'
        | ValueSome '7'
        | ValueSome 'F' -> connectivity <- connectivity ||| Connectivity.Up
        | ValueSome '.' when considerDots -> connectivity <- connectivity ||| Connectivity.Up
        | _ -> ()


        match Grid.tryAt right grid with
        | ValueSome '-'
        | ValueSome '7'
        | ValueSome 'J' -> connectivity <- connectivity ||| Connectivity.Right
        | ValueSome '.' when considerDots -> connectivity <- connectivity ||| Connectivity.Right
        | _ -> ()



        match Grid.tryAt down grid with
        | ValueSome '|'
        | ValueSome 'L'
        | ValueSome 'J' -> connectivity <- connectivity ||| Connectivity.Down
        | ValueSome '.' when considerDots -> connectivity <- connectivity ||| Connectivity.Down
        | _ -> ()


        match Grid.tryAt left grid with
        | ValueSome '-'
        | ValueSome 'F'
        | ValueSome 'L' -> connectivity <- connectivity ||| Connectivity.Left
        | ValueSome '.' when considerDots -> connectivity <- connectivity ||| Connectivity.Left
        | _ -> ()

        connectivity


    // If we have too many ambiguous spaces adjacent to the square, we will have something that does not make sense,
    // like Connectivity.Up & Connectivity.Right & Connectivity.Left. Simply ignoring these results should make our
    // placements correct

    let charFromConnectivity conn =
        if conn = (Connectivity.Up ||| Connectivity.Down) then
            ValueSome '|'
        else if conn = (Connectivity.Left ||| Connectivity.Right) then
            ValueSome '-'
        else if conn = (Connectivity.Down ||| Connectivity.Right) then
            ValueSome 'F'
        else if conn = (Connectivity.Down ||| Connectivity.Left) then
            ValueSome '7'
        else if conn = (Connectivity.Up ||| Connectivity.Right) then
            ValueSome 'L'
        else if conn = (Connectivity.Up ||| Connectivity.Left) then
            ValueSome 'J'
        else
            ValueNone

    // Don't consider dots initially. For in the example input we have
    //
    // F.7
    // L..
    //
    // The square between F and 7 is unequivocally -, but considering the dot below it will cause no connection to be made
    // because we think we might be able to connect 3 ways

    let noDotsConnectivity = getConnectivity false

    match charFromConnectivity noDotsConnectivity with
    | ValueSome c -> ValueSome c
    | _ ->
        let dotsConnectivity = getConnectivity true

        match charFromConnectivity dotsConnectivity with
        | ValueSome c -> ValueSome c
        | ValueNone -> ValueNone



[<TailCall>]
let rec fillUnknowns (grid: Grid) =
    printfn "fillUnknowns with grid\n%O" grid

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
