module Solutions.Day08

open System

type Input =
    { Seed: string
      PasswordStart: int64
      PasswordLength: int64 }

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
let rec getPasswordSegmentImpl (input: Input) (state: Part1State) =
    if state.Text.Length < int (input.PasswordStart + input.PasswordLength) then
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

        getPasswordSegmentImpl input newState
    else
        state.Text.Substring(int (input.PasswordStart - 1L), int input.PasswordLength)

let getPasswordSegment (input: Input) =
    getPasswordSegmentImpl
        input
        { CursorPosition = 0
          CopySize = 1
          Text = input.Seed }

let part1 (lines: string[]) : string =
    let input = parseInput lines

    getPasswordSegment input

let getPosition (input: Input) =
    // copySourceIdx = n
    // copyLength = n
    // copyDestIdx = 0.5n^2 - 0.5n + 8
    // for the copy that provides the required data, copyDestIdx + copyLength > passwordStart + passwordLength
    // 0.5n^2 - 0.5n + 8 + n > c
    // 0.5n^2 + 0.5n + 8 > c
    // n^2 + n + 16 > 2c
    // n^2 + n + 16 - 2c > 0

    let c = input.PasswordStart + input.PasswordLength
    let test n = n * n + n + 16L - 2L * c

    let disc = 8.0 * float c - 63.0

    let root = (-1.0 + Math.Sqrt disc) / 2.0

    let mutable testValue = root |> Math.Floor |> int64

    while test testValue <= 0L do
        testValue <- testValue + 1L

    testValue

let part2 (lines: string[]) : string =
    let input = parseInput lines

    let mutable n = input.PasswordStart + 100000000000000L

    while n >= 8 do
        printfn "%d" n

        let input =
            { Seed = input.Seed
              PasswordStart = n
              PasswordLength = input.PasswordLength }

        n <- getPosition input

    let input1 =
        { Seed = input.Seed
          PasswordStart = 103
          PasswordLength = 8 }

    let input2 =
        { Seed = input.Seed
          PasswordStart = 15
          PasswordLength = 8 }

    printfn "%s" (getPasswordSegment input1)
    printfn "%s" (getPasswordSegment input2)


    "b"
