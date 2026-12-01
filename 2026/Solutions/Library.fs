module Library

open System
open System.IO

let private readLines day file =
    File.ReadAllLines(Path.Combine(AppContext.BaseDirectory, sprintf "Day%02d" day, file))

let readExampleLines day = readLines day "example.txt"
let readInputLines day = readLines day "input.txt"


