module Library

open System
open System.IO
open System.Text

let private readLines day file =
    File.ReadAllLines(Path.Combine(AppContext.BaseDirectory, $"Day{day:D2}", file))

let readExampleLines day = readLines day "example.txt"
let readNumberedExampleLines day number = readLines day $"example{number:D2}.txt"
let readInputLines day = readLines day "input.txt"

type Grid =
    { Width: int
      Height: int
      Cells: char[] }

    override p.ToString() : string =
        let sb = StringBuilder()

        for y in 0 .. p.Height - 1 do
            if y > 0 then
                sb.Append '\n' |> ignore

            sb.Append(p.Cells, y * p.Width, p.Width) |> ignore

        sb.ToString()


[<Struct>]
type Vec =
    { DX: int
      DY: int }

    static member inline (+)(a: Vec, b: Vec) = { DX = a.DX + b.DX; DY = a.DY + b.DY }
    static member inline (-)(a: Vec, b: Vec) = { DX = a.DX - b.DX; DY = a.DY - b.DY }
    static member inline (~-)(a: Vec) = { DX = -a.DX; DY = -a.DY }

[<Struct>]
type Pos =
    { X: int
      Y: int }

    static member inline (+)(p: Pos, v: Vec) = { X = p.X + v.DX; Y = p.Y + v.DY }
    static member inline (-)(p: Pos, v: Vec) = { X = p.X - v.DX; Y = p.Y - v.DY }
    static member inline (-)(a: Pos, b: Pos) = { DX = a.X - b.X; DY = a.Y - b.Y }

    override p.ToString() = $"({p.X},{p.Y})"

module Vec =
    let inline create dx dy = { DX = dx; DY = dy }
    let up = create 0 -1
    let right = create 1 0
    let down = create 0 1
    let left = create -1 0
    let manhattan v = abs v.DX + abs v.DY

module Pos =
    let inline create x y = { X = x; Y = y }
    let origin = create 0 0
    let inline ofTuple ((x, y): int * int) = { X = x; Y = y }
    let manhattan a b = Vec.manhattan (a - b)

module Grid =
    let private index (pos: Pos) (grid: Grid) : int = pos.Y * grid.Width + pos.X

    let inBounds (pos: Pos) (grid: Grid) : bool =
        pos.X >= 0 && pos.Y >= 0 && pos.X < grid.Width && pos.Y < grid.Height

    let ofLines (lines: string[]) : Grid =
        let height = lines.Length
        let width = if lines.Length > 0 then lines[0].Length else 0
        let cells = Array.zeroCreate (width * height)

        for y in 0 .. lines.Length - 1 do
            let line = lines[y]
            line.AsSpan().CopyTo(cells.AsSpan().Slice(y * width, width))

        { Width = width
          Height = height
          Cells = cells }

    let at (pos: Pos) (grid: Grid) : char =
        if not (inBounds pos grid) then
            failwith "Out of range grid access"

        let index = index pos grid
        grid.Cells[index]

    let tryAt (pos: Pos) (grid: Grid) : ValueOption<char> =
        if not (inBounds pos grid) then
            ValueNone
        else
            let index = index pos grid
            ValueSome grid.Cells[index]

    let set (pos: Pos) (value: char) (grid: Grid) : unit =
        if not (inBounds pos grid) then
            failwith "Out of range grid access"

        grid.Cells[index pos grid] <- value

    let allPoints (grid: Grid) : seq<Pos> =
        seq {
            for y in 0 .. grid.Width - 1 do
                for x in 0 .. grid.Height - 1 do
                    yield { X = x; Y = y }
        }

    let cardinalNeighbours (pos: Pos) (grid: Grid) =
        [| Pos.create (pos.X + 1) pos.Y
           Pos.create (pos.X - 1) pos.Y
           Pos.create pos.X (pos.Y + 1)
           Pos.create pos.X (pos.Y - 1) |]
        |> Array.filter (fun p -> inBounds p grid)
