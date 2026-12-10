namespace Tests

open Xunit
open Library
open Solutions

type Day07() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 7
        Assert.Equal(Pos.create 10185 13797, Day07.part1 lines)

    [<Fact(Skip = "Not implemented")>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 7
        Assert.Equal(Pos.create -1 -1, Day07.part2 lines)
