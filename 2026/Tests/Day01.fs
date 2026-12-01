namespace Tests

open Xunit
open Library
open Solutions

type Day01() =
    [<Fact>]
    member _.``Part 1 example``() =
        let lines = Library.readExampleLines 1
        Assert.Equal(186276L, Day01.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = Library.readExampleLines 1
        Assert.Equal(193050L, Day01.part2 lines)
