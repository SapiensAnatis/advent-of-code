module Solutions.Day02

open System

let private waypoints = "roygbv"

type private FindWaypointResult =
    { DistanceTravelled: int
      CurrentPosition: int }

let private findNearestWaypoint (startIndex: int) (targetColor: char) : FindWaypointResult =
    let colorIndex = waypoints.IndexOf targetColor

    if colorIndex > startIndex then
        { DistanceTravelled = colorIndex - startIndex
          CurrentPosition = colorIndex }
    else
        // Wrap string around
        let remainingDistance = waypoints.Length - startIndex

        { DistanceTravelled = remainingDistance + colorIndex
          CurrentPosition = colorIndex }

let private runProgram (program: string) : int64 =
    let startPosition = waypoints.IndexOf 'r'

    let state =
        { CurrentPosition = startPosition
          DistanceTravelled = 0 }

    let finalState =
        (state, program)
        ||> Seq.fold (fun state targetColor ->
            let result = findNearestWaypoint state.CurrentPosition targetColor

            { CurrentPosition = result.CurrentPosition
              DistanceTravelled = state.DistanceTravelled + result.DistanceTravelled })

    finalState.DistanceTravelled

let part1 (lines: string[]) : int64 = runProgram lines[0]

// Given roygbv, produces rvbgyo to maximise differences between points
// This is not a direct reverse of the string because the robot has to start on r, so
// r is always the best first letter
let private part2WaypointsSortKey =
    string waypoints[0]
    + (waypoints |> Seq.skip 1 |> Seq.rev |> Seq.toArray |> String)

let part2 (lines: string[]) : int64 =
    lines[0]
    |> Seq.sortBy part2WaypointsSortKey.IndexOf
    |> Seq.toArray
    |> String
    |> runProgram
