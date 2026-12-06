module Solutions.Day05

open System
open System.Collections.Generic

type private MicrowaveInstruction =
    | Append of number: int
    | Multiply of multiplier: int
    | Divide of divisor: int
    | Replace of before: int * after: int
    | OctalConversion
    | Backspace

let private (|Prefix|_|) (prefix: char) (s: string) =
    if s.StartsWith prefix then Some(s.Substring 1) else None

let private parseToken (token: string) =
    match token.Trim('[', ']') with
    | "oct" -> OctalConversion
    | "bksp" -> Backspace
    | Prefix '*' n -> Multiply(int n)
    | Prefix '/' n -> Divide(int n)
    | s when s.Contains "->" ->
        let parts = s.Split "->"
        Replace(int parts[0], int parts[1])
    | n -> Append(int n)

let private parseInput (line: string) =
    line.Split(' ', StringSplitOptions.RemoveEmptyEntries) |> Array.map parseToken

let private executeReplace (input: int) (fromDigit: int) (toDigit: int) =
    assert (fromDigit >= 0 && fromDigit < 10)
    assert (toDigit >= 0 && toDigit < 10)

    if input = 0 then
        if fromDigit = 0 then toDigit else 0
    else
        let mutable dividing = input
        let mutable result = 0
        let mutable place = 1

        while dividing > 0 do
            let digit = dividing % 10
            let toAdd = if digit = fromDigit then toDigit else digit
            result <- result + toAdd * place
            place <- place * 10
            dividing <- dividing / 10

        result

let private executeOctal (input: int) =
    let mutable dividing = input
    let mutable result = 0
    let mutable place = 1

    while dividing > 0 do
        let digit = dividing % 8
        result <- result + digit * place
        place <- place * 10
        dividing <- dividing / 8

    result


let private executeInstruction (start: int) (instruction: MicrowaveInstruction) =
    let result =
        match instruction with
        | Append number -> start * 10 + number
        | Multiply multiplier -> start * multiplier
        | Divide divisor -> start / divisor
        | Replace(before, after) -> executeReplace start before after
        | OctalConversion -> executeOctal start
        | Backspace -> start / 10

    if result <= 9999 then result else start

let part1 (lines: string[]) : int64 =
    let instructions = parseInput lines[0]

    // All solutions must start with an append or a replace from 0, every other instruction is a no-op
    let oneButtonSolutions =
        instructions
        |> Array.choose (fun button ->
            match button with
            | Append number -> Some number
            | Replace(0, number) -> Some number
            | _ -> None)
        |> Set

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
    |> Seq.sum
    |> int64


let part2 (lines: string[]) : int64 =
    let instructions = parseInput lines[0]

    let oneButtonSolutions =
        instructions
        |> Array.choose (fun button ->
            match button with
            | Append number -> Some number
            | Replace(0, number) -> Some number
            | _ -> None)

    let visited = Array.zeroCreate 10_000 // fast as hell hash set
    let pending = Stack<int>()

    let inline addVisited number =
        if visited[number] = false then
            visited[number] <- true
            true
        else
            false

    for start in oneButtonSolutions do
        if addVisited start then
            pending.Push start

    while pending.Count <> 0 do
        let toVisit = pending.Pop()

        for instruction in instructions do
            let result = executeInstruction toVisit instruction

            if addVisited result then
                pending.Push result

    visited
    |> Seq.mapi (fun idx element -> if element then idx else 0)
    |> Seq.sumBy int64
