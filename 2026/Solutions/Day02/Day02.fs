module Solutions.Day02

let private waypoints = "roygbv"

type FindWaypointResult =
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


type State =
    { currentPosition: int
      totalDistance: int }

let part1 (lines: string[]) : int64 =
    let program = lines.[0]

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


let part2 (_lines: string[]) : int64 = failwith "Not implemented"
