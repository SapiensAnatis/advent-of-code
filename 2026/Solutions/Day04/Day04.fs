module Solutions.Day04

[<TailCall>]
let rec private testColumn (barcode: string) (stripLength: int) (offset: int) (expectedChar: char) =
    if offset > barcode.Length - 1 then
        true
    else if barcode[offset] = '?' || barcode[offset] = expectedChar then
        testColumn barcode stripLength (offset + stripLength) expectedChar
    else if expectedChar = '?' then
        // Lock in value of ? in strip
        testColumn barcode stripLength (offset + stripLength) barcode[offset]
    else
        false

let private isValidStripLength (barcode: string) (stripLength: int) =
    let mutable i = 0

    while i < stripLength && testColumn barcode stripLength i '?' do
        i <- i + 1

    i = stripLength

[<TailCall>]
let rec private findStripLengthImpl (barcode: string) (stripLength: int) =
    if isValidStripLength barcode stripLength then
        int64 stripLength
    else
        findStripLengthImpl barcode (stripLength + 1)

let private findStripLength (barcode: string) = findStripLengthImpl barcode 1

let part1 (lines: string[]) : int64 = lines |> Array.sumBy findStripLength

let part2 (lines: string[]) : int64 =
    lines |> String.concat "" |> findStripLength
