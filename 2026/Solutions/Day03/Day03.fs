module Solutions.Day03

open Library
open System

let private formsSquare (a: Pos) (b: Pos) (grid: Grid) =
    assert (Grid.tryAt a grid = ValueSome '#')
    assert (Grid.tryAt b grid = ValueSome '#')

    let delta = b - a

    if delta.DX > 0 && delta.DY >= 0 then
        let delta90Clockwise = { DX = delta.DY; DY = -delta.DX }

        let clockwisePoint1 = a + delta90Clockwise
        let clockwisePoint2 = a + delta + delta90Clockwise

        Grid.tryAt clockwisePoint1 grid = ValueSome '#'
        && Grid.tryAt clockwisePoint2 grid = ValueSome '#'
    else
        false


let private getSquareCount (grid: Grid) (hashes: Pos[]) (allowRotation: bool) (point: Pos) =
    assert (Grid.tryAt point grid = ValueSome '#')

    // Look for the \ diagonal edge in +x +y (or just - if in part 1 mode)
    let maxX = grid.Width - 1
    let maxY = if allowRotation then grid.Height - 1 else point.Y

    let minX = point.X
    let minY = point.Y

    // O(N^2) oof
    // We can improve this by:
    // 1) Constrain maxX and maxY further if we know the topRight / bottomRight calc in canFormSquare will be out of bounds
    let candidateHashes =
        hashes
        |> Seq.filter (fun pos -> pos <> point && pos.X >= minX && pos.Y >= minY && pos.X <= maxX && pos.Y <= maxY)

    let result =
        candidateHashes
        |> Seq.filter (fun hash -> formsSquare point hash grid)
        |> Seq.length

    result

let private getHashes (grid: Grid) =
    Grid.allPoints grid
    |> Seq.filter (fun pos -> Grid.at pos grid = '#')
    |> Seq.toArray

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = false
    let hashes = getHashes grid

    hashes |> Array.sumBy (getSquareCount grid hashes allowDiagonal) |> int64


let part2 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowDiagonal = true
    let hashes = getHashes grid

    hashes |> Array.sumBy (getSquareCount grid hashes allowDiagonal) |> int64
