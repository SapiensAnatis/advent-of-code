module Solutions.Day03

open Library
open System

let private canFormSquare (topLeft: Pos) (bottomLeft: Pos) (grid: Grid) : bool =
    // Jay's taxicab grid theorem that is probably a well known result:
    // Given an initial point at (x, y), and a second point which is (dx, dy) from the initial point
    // There is a square if we also have hashes at (x + dy, y + dx) and (x + dy + dx, y + dy + dx)

    assert (Grid.tryAt topLeft grid = Some '#')
    assert (Grid.tryAt bottomLeft grid = Some '#')

    let delta = bottomLeft - topLeft

    let topRight =
        { X = topLeft.X + delta.DY
          Y = topLeft.Y + delta.DX }

    let bottomRight =
        { X = topLeft.X + delta.DX + delta.DY
          Y = topLeft.Y + delta.DX + delta.DY }

    let result =
        Grid.tryAt topRight grid = Some '#' && Grid.tryAt bottomRight grid = Some '#'

    if result then
        Console.WriteLine(
            $"Square detected at {topLeft} {bottomLeft} {topRight} {bottomRight}",
            topLeft,
            bottomLeft,
            topRight,
            bottomRight
        )

    result


let private getSquareCount (grid: Grid) (allowRotation: bool) (point: Pos) : int =
    if Grid.at point grid <> '#' then
        0
    else
        // Look for the \ diagonal edge in +x +y (or just - if in part 1 mode)
        let maxX = grid.Width - 1
        let maxY = if allowRotation then grid.Height - 1 else point.Y

        // O(N^2) oof
        // We can improve this by:
        // 1) Hash map of <int row, Pos[] hashes> to avoid searching empty squares repeatedly
        // 2) Constrain maxX and maxY further if we know the topRight / bottomRight calc in canFormSquare will be out of bounds
        let candidateHashes =
            Seq.allPairs (seq { point.X .. maxX }) (seq { point.Y .. maxY })
            |> Seq.map Pos.ofTuple
            |> Seq.filter (fun pos -> pos <> point && Grid.at pos grid = '#')

        candidateHashes
        |> Seq.filter (fun hash -> canFormSquare point hash grid)
        |> Seq.length

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines

    Grid.allPoints grid |> Seq.sumBy (fun point -> getSquareCount grid false point)

let part2 (_lines: string[]) : int64 = failwith "Not implemented"
