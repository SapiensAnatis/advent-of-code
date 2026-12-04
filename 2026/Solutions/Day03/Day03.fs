module Solutions.Day03

open Library
open System

type Square = { Points: Pos[] }

let private tryGetSquare (a: Pos) (b: Pos) (grid: Grid) =
    // Jay's taxicab grid theorem that is probably a well known result:
    // Given an initial point at (x, y), and a second point which is (dx, dy) from the initial point
    // There is a square if we also have hashes at (x + dy, y + dx) and (x + dy + dx, y + dy + dx)

    assert (Grid.tryAt a grid = ValueSome '#')
    assert (Grid.tryAt b grid = ValueSome '#')

    let delta = b - a

    // Maybe need to check both for tiled squares

    let delta90AntiClockwise = { DX = -delta.DY; DY = delta.DX }
    let delta90Clockwise = { DX = delta.DY; DY = -delta.DX }

    let clockwisePoint1 = a + delta90Clockwise
    let clockwisePoint2 = a + delta + delta90Clockwise

    let antiClockwisePoint1 = a + delta90AntiClockwise
    let antiClockwisePoint2 = a + delta + delta90AntiClockwise

    let result =
        if
            Grid.tryAt clockwisePoint1 grid = ValueSome '#'
            && Grid.tryAt clockwisePoint2 grid = ValueSome '#'
        then
            Some { Points = [| a; b; clockwisePoint1; clockwisePoint2 |] }
        else if
            Grid.tryAt antiClockwisePoint1 grid = ValueSome '#'
            && Grid.tryAt antiClockwisePoint2 grid = ValueSome '#'
        then
            Some { Points = [| a; b; antiClockwisePoint1; antiClockwisePoint2 |] }
        else
            None

    result


let private getSquares (grid: Grid) (allowRotation: bool) (point: Pos) =
    if Grid.at point grid <> '#' then
        Seq.empty
    else
        // Look for the \ diagonal edge in +x +y (or just - if in part 1 mode)
        let maxX = grid.Width - 1
        let maxY = if allowRotation then grid.Height - 1 else point.Y

        let minX = point.X
        let minY = point.Y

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
            |> Seq.choose (fun hash -> tryGetSquare point hash grid)
            |> Seq.map (fun square -> { Points = square.Points |> Array.sortBy (fun point -> point.X, point.Y) })

        result

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = false

    Grid.allPoints grid
    |> Seq.collect (getSquares grid allowDiagonal)
    |> Seq.distinct
    |> Seq.length
    |> int64


let part2 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = true

    Grid.allPoints grid
    |> Seq.collect (getSquares grid allowDiagonal)
    |> Seq.distinct
    |> Seq.length
    |> int64
