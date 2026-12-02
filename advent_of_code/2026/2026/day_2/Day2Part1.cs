using System.Collections.Immutable;

namespace _2026.day_2;

public class Day2Part1 {

    private const string FilePath = "large_input.txt";
    private static readonly ImmutableList<int> Waypoints = ['r', 'o', 'y', 'g', 'b', 'v', 'r', 'o', 'y', 'g', 'b', 'v'];
    
    public static void Start() {
        String content = File.ReadAllText(FilePath).Trim();
        int currentIndex = 0;
        int distanceTraveled = 0;
        foreach (char c in content) {
            int indexOfNextWaypoint = Waypoints.FindIndex(currentIndex + 1, waypoint => waypoint == c);
            int currentDistanceTraveled = indexOfNextWaypoint - currentIndex;
            distanceTraveled += currentDistanceTraveled;
            currentIndex = Waypoints.FindIndex(waypoint => waypoint == c);
        }

        Console.WriteLine(distanceTraveled);
    }
}