module Solutions.Day05

open System
open System.Collections

type MicrowaveInstruction =
    | Append of number: int
    | Multiply of multiplier: int
    | Divide of divisor: int
    | Replace of before: int * after: int
    | OctalConversion
    | Backspace

let (|Prefix|_|) (prefix: char) (s: string) =
    if s.StartsWith prefix then Some(s.Substring 1) else None

let parseToken (token: string) =
    match token.Trim('[', ']') with
    | "oct" -> OctalConversion
    | "bksp" -> Backspace
    | Prefix '*' n -> Multiply(int n)
    | Prefix '/' n -> Divide(int n)
    | s when s.Contains "->" ->
        let parts = s.Split "->"
        Replace(int parts[0], int parts[1])
    | n -> Append(int n)

let parseInput (line: string) =
    line.Split(' ', StringSplitOptions.RemoveEmptyEntries) |> Array.map parseToken

let executeInstruction (start: int) (instruction: MicrowaveInstruction) =
    match instruction with
    | Append number -> start * 10 + number
    | Multiply multiplier -> start * multiplier
    | Divide divisor -> start / divisor
    | Replace(before, after) -> string start |> _.Replace(string before, string after) |> int
    | OctalConversion -> Convert.ToString(start, 8) |> int
    | Backspace -> start / 10

let part1 (lines: string[]) : int64 =
    let instructions = parseInput lines[0]

    printfn "%A" instructions

    // All solutions must start with an append
    let oneButtonSolutions =
        instructions
        |> Array.choose (fun button ->
            match button with
            | Append number -> Some number
            | _ -> None)
        |> Set

    printfn "%A" oneButtonSolutions

    // Pressing backspace as the second number just brings us back to 0, which doesn't contribute to the result
    let validSecondInstructions =
        instructions |> Array.filter (fun button -> not button.IsBackspace)

    let twoButtonSolutions =
        oneButtonSolutions
        |> Seq.allPairs validSecondInstructions
        |> Seq.map (fun (ins, num) -> executeInstruction num ins)
        |> Set

    let threeButtonSolutions =
        twoButtonSolutions
        |> Seq.allPairs instructions
        |> Seq.map (fun (ins, num) -> executeInstruction num ins)
        |> Set

    Set.unionMany [ oneButtonSolutions; twoButtonSolutions; threeButtonSolutions ]
    |> Seq.map (fun num ->
        // printfn "%d" num
        num)
    |> Seq.sum
    |> int64

let part2 (_lines: string[]) : int64 = failwith "Not implemented"
