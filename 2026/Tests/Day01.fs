module Tests.Day01

open Xunit
open Library
open Solutions

[<Fact>]
let Example () =
    let lines = Library.readExampleLines 1
    Assert.Equal(186276L, Day01.part1 lines)
