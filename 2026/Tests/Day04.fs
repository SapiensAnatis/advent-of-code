namespace Tests

open Xunit
open Library
open Solutions

type Day04() =
    [<Theory>]
    [<InlineData("rgbrgbrgbr", 3L)>]
    [<InlineData("?rv", 2L)>]
    [<InlineData("o??v???y", 5L)>]
    [<InlineData("??bg?v??", 4L)>]
    [<InlineData("??b?????", 1L)>]
    [<InlineData("???", 1L)>]
    member _.``Part 1 example`` (barcode: string) (expectedLength: int64) =
        let lines = [| barcode |]
        Assert.Equal(expectedLength, Day04.part1 lines)

    [<Fact>]
    member _.``Part 2 example``() =
        let lines = readExampleLines 4
        Assert.Equal(0L, Day04.part2 lines)
