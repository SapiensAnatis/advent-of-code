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
let rec part1Impl (input: Input) (state: Part1State) =
    if state.Text.Length < input.PasswordStart + input.PasswordLength then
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

        part1Impl input newState
    else
        state.Text.Substring(input.PasswordStart - 1, input.PasswordLength)


let part1 (lines: string[]) : string =
    let input = parseInput lines

    part1Impl
        input
        { CursorPosition = 0
          CopySize = 1
          Text = input.Seed }


let part2 (_lines: string[]) : int64 = failwith "Not implemented"
