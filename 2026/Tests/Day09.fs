namespace Tests

open Xunit
open Library
open Solutions

type Day09() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 9
        Assert.Equal(1853455L, Day09.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 9
        Assert.Equal(2663193L, Day09.part2 lines)
