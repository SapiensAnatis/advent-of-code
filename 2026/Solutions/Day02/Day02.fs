module Solutions.Day02

open System

let private waypoints = "roygbv"

type private FindWaypointResult =
    { distanceTravelled: int
      newIndex: int }

let private findNearestWaypoint (startIndex: int) (targetColor: char) : FindWaypointResult =
    let result = waypoints.IndexOf(targetColor, startIndex + 1)

    if result <> -1 then
        { distanceTravelled = result - startIndex
          newIndex = result }
    else
        // Wrap string around
        let remainingDistance = waypoints.Length - startIndex
        let fromStart = waypoints.IndexOf(targetColor, 0)

        assert (fromStart <> -1)

        { distanceTravelled = remainingDistance + fromStart
          newIndex = fromStart }

type private ProgramState =
    { currentPosition: int
      totalDistance: int }

let private runProgram (program: string) : int64 =
    let startPosition = waypoints.IndexOf('r')

    let state =
        { currentPosition = startPosition
          totalDistance = 0 }

    let finalState =
        (state, program)
        ||> Seq.fold (fun state targetColor ->
            let result = findNearestWaypoint state.currentPosition targetColor

            { currentPosition = result.newIndex
              totalDistance = state.totalDistance + result.distanceTravelled })

    finalState.totalDistance

let part1 (lines: string[]) : int64 =
    let program = lines.[0]

    runProgram program

// Given roygbv, produces rvbgyo to maximise differences between points
// This is not a direct reverse of the string because the robot has to start on r, so r is always the best first letter
let private part2WaypointsSortKey =
    string waypoints[0] + (waypoints[1..].ToCharArray() |> Array.rev |> String)

let part2 (lines: string[]) : int64 =
    let program = lines.[0]

    let optimisedProgram =
        program.ToCharArray()
        |> Array.sortBy part2WaypointsSortKey.IndexOf
        |> fun chars -> String chars

    runProgram optimisedProgram
