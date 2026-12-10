module Solutions.Day08

open System

type Input =
    { Seed: string
      PasswordStart: int
      PasswordLength: int }

let parseInput (lines: string[]) =
    let fields =
        lines
        |> Array.choose (fun l ->
            match l.Split(": ", 2) with
            | [| k; v |] -> Some(k, v)
            | _ -> None)
        |> Map.ofArray


    { Seed = fields["Seed"]
      PasswordStart = int fields["Password start"]
      PasswordLength = int fields["Password length"] }

type Part1State =
    { CursorPosition: int
      CopySize: int
      Text: string }

[<TailCall>]
let rec generateStringImpl (size: int) (state: Part1State) =
    if state.Text.Length < size then
        let toCopy =
            state.Text
            |> Seq.skip state.CursorPosition
            |> Seq.take state.CopySize
            |> Seq.rev
            |> String.Concat

        let newState =
            { CursorPosition = state.CursorPosition + 1
              CopySize = state.CopySize + 1
              Text = state.Text + toCopy }

        generateStringImpl size newState
    else
        state.Text

let generateString (size: int) (seed: string) =
    let state =
        { CursorPosition = 0
          CopySize = 1
          Text = seed }

    generateStringImpl size state

let part1 (lines: string[]) : string =
    let input = parseInput lines

    generateString (input.PasswordStart + input.PasswordLength) input.Seed
    |> _.Substring(input.PasswordStart - 1, input.PasswordLength)

[<TailCall>]
let rec reduce (input: Input) (pos: int64) =
    let seedLength = int64 input.Seed.Length
    let getStringLength n = seedLength + n * (n + 1L) / 2L

    if pos > seedLength then
        let g = float (2L * (pos - seedLength))
        let mutable stepNumber = max 1L (int64 (sqrt g))

        // The step number n that creates data at position p must satisfy
        // L(n-1) < p <= L(n)

        while getStringLength (stepNumber - 1L) >= pos do
            stepNumber <- stepNumber - 1L

        while getStringLength stepNumber < pos do
            stepNumber <- stepNumber + 1L

        let offsetIntoChunk = pos - getStringLength (stepNumber - 1L)

        // Because the chunk is copied from n .. 2n - 1, but is reversed, the data in a
        // copied chunk at offset x came from 2n - x in the source
        let newPos = 2L * stepNumber - offsetIntoChunk

        reduce input newPos
    else
        pos


let part2 (lines: string[]) : string =
    let input = parseInput lines

    let mutable targetIndex = int64 input.PasswordStart + 100000000000000L

    let indexes =
        [| for pos in targetIndex .. targetIndex + (int64 input.PasswordLength - 1L) do
               int (reduce input pos) |]

    indexes |> Array.map (fun i -> input.Seed[i - 1]) |> String.Concat
