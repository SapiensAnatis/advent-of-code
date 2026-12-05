module Solutions.Day05

open System
open System.Collections.Generic

type MicrowaveInstruction =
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

let private executeInstruction (start: int) (instruction: MicrowaveInstruction) =
    let result =
        match instruction with
        | Append number -> start * 10 + number
        | Multiply multiplier -> start * multiplier
        | Divide divisor -> start / divisor
        | Replace(before, after) -> string start |> _.Replace(string before, string after) |> int
        | OctalConversion -> Convert.ToString(start, 8) |> int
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

    let memo = Dictionary<int, Set<int>>()

    let rec go start =
        let mutable reachable = Set.empty

        for instruction in instructions do
            let result = executeInstruction start instruction

            printfn "Execution of %A on %d = %d" instruction start result

            // TO FIX:
            //
            // we need to detect cycles

            if result <> start then
                reachable <- reachable.Add result

                let newlyReachable =
                    match memo.TryGetValue result with
                    | true, cached ->
                        printfn "Reached cached number %d" result
                        cached
                    | false, _ ->
                        printfn "%d is uncached" result
                        let uncached = go result
                        memo[result] <- uncached
                        printfn "Computed %A as reachable from %d" uncached start
                        uncached

                reachable <- reachable + newlyReachable

        memo[start] <- reachable

        printfn "Returning reachable numbers %A" reachable
        reachable

    let oneButtonSolutions =
        instructions
        |> Array.choose (fun button ->
            match button with
            | Append number -> Some number
            | Replace(0, number) -> Some number
            | _ -> None)
        |> Set

    let mutable result = Set.empty

    for start in oneButtonSolutions do
        result <- result |> Set.union (go start)

    result |> Set.union oneButtonSolutions |> Seq.sum |> int64
