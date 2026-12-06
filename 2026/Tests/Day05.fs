namespace Tests

open Xunit
open Library
open Solutions

type Day05() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 5
        Assert.Equal(4268L, Day05.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 5
        Assert.Equal(35332647L, Day05.part2 lines)
