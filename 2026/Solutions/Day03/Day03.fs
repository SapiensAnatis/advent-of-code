module Solutions.Day03

open Library
open System

let inline private isHash (grid: Grid) (p: Pos) =
    match Grid.tryAt p grid with
    | ValueSome '#' -> true
    | _ -> false

let private formsSquare (a: Pos) (b: Pos) (grid: Grid) =
    assert (Grid.tryAt a grid = ValueSome '#')
    assert (Grid.tryAt b grid = ValueSome '#')

    let delta = b - a

    if delta.DX > 0 && delta.DY >= 0 then
        let rot = { DX = delta.DY; DY = -delta.DX }
        isHash grid (a + rot) && isHash grid (a + delta + rot)
    else
        false

let private countSquares (grid: Grid) (hashes: Pos[]) (allowRotation: bool) =
    // Assert hashes are sorted by Y so that our while loop that stops scanning is valid
    assert (hashes |> Array.pairwise |> Array.forall (fun (a, b) -> a.Y < b.Y))

    let mutable count = 0

    for i in 0 .. hashes.Length - 1 do
        let a = hashes[i]
        let maxDY = if allowRotation then grid.Width - 1 - a.X else 0
        let mutable j = i + 1

        while j < hashes.Length && hashes[j].Y - a.Y <= maxDY do
            let b = hashes[j]
            let dx = b.X - a.X

            if dx > 0 && dx <= a.Y && formsSquare a b grid then
                count <- count + 1

            j <- j + 1

    int64 count

let private getHashes (grid: Grid) =
    [| for i in 0 .. grid.Cells.Length - 1 do
           if grid.Cells[i] = '#' then
               { X = i % grid.Width
                 Y = i / grid.Width } |]

let part1 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowRotation = false

    countSquares grid (getHashes grid) allowRotation

let part2 (lines: string[]) : int64 =
    let grid = Grid.ofLines lines
    let allowRotation = true

    countSquares grid (getHashes grid) allowRotation
