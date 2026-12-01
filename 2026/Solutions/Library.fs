module Library

open System
open System.IO

let private readLines day file =
    File.ReadAllLines(Path.Combine(AppContext.BaseDirectory, $"Day{day:D2}", file))

let readExampleLines day = readLines day "example.txt"
let readInputLines day = readLines day "input.txt"
