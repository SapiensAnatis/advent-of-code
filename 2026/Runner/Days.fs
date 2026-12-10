module Days

open Solutions

let solutions =
    Map [
        01, [| Day01.part1 >> string; Day01.part2 >> string |]
        02, [| Day02.part1 >> string; Day02.part2 >> string |]
        03, [| Day03.part1 >> string; Day03.part2 >> string |]
        04, [| Day04.part1 >> string; Day04.part2 >> string |]
        05, [| Day05.part1 >> string; Day05.part2 >> string |]
        06, [| Day06.part1 >> string; Day06.part2 >> string |]
        07, [| Day07.part1 >> string; Day07.part2 >> string |]
        08, [| Day08.part1 >> string; Day08.part2 >> string |]
        09, [| Day09.part1 >> string; Day09.part2 >> string |]
    ]
