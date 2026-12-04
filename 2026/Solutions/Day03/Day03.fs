module Solutions.Day03

open Library
open System

let private canFormSquare (a: Pos) (b: Pos) (grid: Grid) : bool =
    // Jay's taxicab grid theorem that is probably a well known result:
    // Given an initial point at (x, y), and a second point which is (dx, dy) from the initial point
    // There is a square if we also have hashes at (x + dy, y + dx) and (x + dy + dx, y + dy + dx)

    assert (Grid.tryAt a grid = Some '#')
    assert (Grid.tryAt b grid = Some '#')

    let delta = b - a

    // Maybe need to check both for tiled squares

    let delta90Anticlockwise = { DX = -delta.DY; DY = delta.DX }
    let delta90Clockwise = { DX = delta.DY; DY = -delta.DX }

    let result =
        if Grid.tryAt (a + delta90Clockwise) grid = Some '#' then
            Grid.tryAt (a + delta + delta90Clockwise) grid = Some '#'
        else if Grid.tryAt (a + delta90Anticlockwise) grid = Some '#' then
            Grid.tryAt (a + delta + delta90Anticlockwise) grid = Some '#'
        else
            false

    if result then
        Console.WriteLine($"Square detected at {a} {b}", a, b)

    result


let private getSquareCount (grid: Grid) (allowRotation: bool) (point: Pos) : int =
    if Grid.at point grid <> '#' then
        0
    else
        printfn "Hash at %O" point

        // Look for the \ diagonal edge in +x +y (or just - if in part 1 mode)
        let maxX = grid.Width - 1
        let maxY = if allowRotation then grid.Height - 1 else point.Y

        let minX = point.X
        let minY = point.Y // Avoid detecting non-rotated squares twice

        printfn "Looking for squares from %O in range %d..%d, %d..%d" point minX maxX minY maxY

        // O(N^2) oof
        // We can improve this by:
        // 1) Hash map of <int row, Pos[] hashes> to avoid searching empty squares repeatedly
        // 2) Constrain maxX and maxY further if we know the topRight / bottomRight calc in canFormSquare will be out of bounds
        let candidateHashes =
            Seq.allPairs (seq { minX..maxX }) (seq { minY..maxY })
            |> Seq.map Pos.ofTuple
            |> Seq.filter (fun pos -> pos <> point && Grid.at pos grid = '#')

        let result =
            candidateHashes
            |> Seq.filter (fun hash -> canFormSquare point hash grid)
            |> Seq.length

        printfn "Point %O can form %d squares" point result

        result

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = false

    Grid.allPoints grid
    |> Seq.sumBy (fun point -> getSquareCount grid allowDiagonal point)

let part2 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = true

    Grid.allPoints grid
    |> Seq.sumBy (fun point -> getSquareCount grid allowDiagonal point)
