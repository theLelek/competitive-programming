using System.Collections.Immutable;

namespace _2026.day_2;

public class Day2Part2 {
    private const string FilePath = "large_input.txt";
    private static readonly ImmutableList<char> Waypoints = ['r', 'o', 'y', 'g', 'b', 'v'];

    public static void Start() {
        String content = File.ReadAllText(FilePath).Trim();
        Dictionary<char, int> letterToOccourences = [];
        foreach (char c in content) {
            if (!letterToOccourences.ContainsKey(c)) {
                letterToOccourences[c] = 0;
            }
            letterToOccourences[c]++;
        }

        int currentWaypointIndex = 0; // begins on red
        int distanceSum = 0;
        while (true) {
            bool hasFurthest = false;
            for (int i = 0; i < Waypoints.Count; i++) {
                int currentFurthestWayPointIndex = currentWaypointIndex - i;
                if (currentFurthestWayPointIndex < 0) currentFurthestWayPointIndex += Waypoints.Count;

                char currentFurthestWaypoint = Waypoints[currentFurthestWayPointIndex];
                if (letterToOccourences.ContainsKey(currentFurthestWaypoint) && letterToOccourences[currentFurthestWaypoint] > 0) {
                    distanceSum += Waypoints.Count - i;
                    hasFurthest = true;
                    letterToOccourences[Waypoints[currentFurthestWayPointIndex]]--;
                    currentWaypointIndex += Waypoints.Count - i;
                    if (currentWaypointIndex >= Waypoints.Count) currentWaypointIndex -= Waypoints.Count;
                    break;
                }
            }
            if (!hasFurthest) {
                break;
            }
        }
        Console.WriteLine(distanceSum);
    }
}