namespace Tests

open Xunit
open Library
open Solutions

type Day02() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 2
        Assert.Equal(0L, Day02.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 2
        Assert.Equal(0L, Day02.part2 lines)
