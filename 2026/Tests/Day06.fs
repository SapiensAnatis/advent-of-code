namespace Tests

open Xunit
open Library
open Solutions

type Day06() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 6
        Assert.Equal(6L, Day06.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 6
        Assert.Equal(0L, Day06.part2 lines)
