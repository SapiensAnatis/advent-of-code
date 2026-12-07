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

        let result =
            Day06.part2Parameterized
                lines
                [ Day06.LightId 1, Pos.create 11 20
                  Day06.LightId 2, Pos.create 10 22
                  Day06.LightId 3, Pos.create 12 20 ]
                (Day06.LightId 7)

        Assert.Equal(Pos.create 12 22, result)
