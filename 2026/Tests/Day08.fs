namespace Tests

open Xunit
open Library
open Solutions

type Day08() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = readExampleLines 8
        Assert.Equal("dceacbed", Day08.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 8
        Assert.Equal("edebcaac", Day08.part2 lines)
