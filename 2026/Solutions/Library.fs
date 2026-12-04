module Library

open System
open System.IO

let private readLines day file =
    File.ReadAllLines(Path.Combine(AppContext.BaseDirectory, $"Day{day:D2}", file))

let readExampleLines day = readLines day "example.txt"
let readNumberedExampleLines day number = readLines day $"example{number:D2}.txt"
let readInputLines day = readLines day "input.txt"

type Grid =
    { Width: int
      Height: int
      Cells: char[] }

[<Struct>]
type Vec =
    { DX: int
      DY: int }

    static member (+)(a: Vec, b: Vec) = { DX = a.DX + b.DX; DY = a.DY + b.DY }
    static member (-)(a: Vec, b: Vec) = { DX = a.DX - b.DX; DY = a.DY - b.DY }

[<Struct>]
type Pos =
    { X: int
      Y: int }

    static member (+)(p: Pos, v: Vec) = { X = p.X + v.DX; Y = p.Y + v.DY }
    static member (-)(p: Pos, v: Vec) = { X = p.X - v.DX; Y = p.Y - v.DY }
    static member (-)(a: Pos, b: Pos) = { DX = a.X - b.X; DY = a.Y - b.Y }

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
    let private index (grid: Grid) (pos: Pos) : int = pos.Y * grid.Height + pos.X

    let ofLines (lines: string[]) : Grid =
        let height = lines.Length
        let width = if lines.Length > 0 then lines[0].Length else 0
        let cells = (String.concat "" lines).ToCharArray()

        { Width = width
          Height = height
          Cells = cells }

    let at (pos: Pos) (grid: Grid) : char =
        if pos.X < 0 || pos.Y < 0 || pos.X >= grid.Width || pos.Y >= grid.Height then
            failwith "Out of range grid access"

        let index = index grid pos
        grid.Cells[index]

    let tryAt (pos: Pos) (grid: Grid) : Option<char> =
        if pos.X < 0 || pos.Y < 0 || pos.X >= grid.Width || pos.Y >= grid.Height then
            None
        else
            let index = index grid pos
            Array.tryItem index grid.Cells

    let allPoints (grid: Grid) : seq<Pos> =
        Seq.allPairs (seq { 0 .. grid.Height - 1 }) (seq { 0 .. grid.Width - 1 })
        |> Seq.map Pos.ofTuple
