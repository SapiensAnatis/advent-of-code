namespace Tests

open Xunit
open Library
open Solutions

type Day03() =
    [<Theory>]
    [<InlineData(1, 1)>]
    [<InlineData(2, 1)>]
    [<InlineData(3, 1)>]
    [<InlineData(4, 1)>]
    [<InlineData(5, 2)>]
    [<InlineData(6, 2)>]
    [<InlineData(7, 2)>]
    [<InlineData(8, 2)>]
    [<InlineData(9, 5)>]
    [<InlineData(10, 30)>]
    member _.``Part 1 example`` (exampleNumber: int) (expectedSquares: int) =
        let lines = readNumberedExampleLines 3 exampleNumber
        Assert.Equal(expectedSquares, Day03.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 3
        Assert.Equal(0L, Day03.part2 lines)
