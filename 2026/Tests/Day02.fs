namespace Tests

open Xunit
open Library
open Solutions

type Day02() =
    [<Theory>]
    [<InlineData("obbvb", 16)>]
    [<InlineData("roygbv", 11)>]
    [<InlineData("vbgyor", 30)>]
    [<InlineData("vvvvvv", 35)>]
    member _.``Part 1 example``(program: string, expected: int64) =
        let lines = [| program |]
        Assert.Equal(expected, Day02.part1 lines)

    [<Theory>]
    [<InlineData("rybryb", 32)>]
    [<InlineData("vrvbvg", 33)>]
    [<InlineData("groovyyoyo", 55)>]
    [<InlineData("roygbvroygbvroygbv", 103)>]
    member _.``Part 2 example``(program: string, expected: int64) =
        let lines = [| program |]
        Assert.Equal(expected, Day02.part2 lines)
