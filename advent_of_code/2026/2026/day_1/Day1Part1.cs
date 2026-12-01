public class Day1Part1 {
    public static void Start() {
        Dictionary<int, int> idToOccorounces = [];
        foreach (var line in File.ReadAllLines("large_input.txt")) {
            int currentNumber = int.Parse(line);
            if (!idToOccorounces.ContainsKey(currentNumber)) {
                idToOccorounces[currentNumber] = 0;
            }
            idToOccorounces[currentNumber]++;
        }

        SortedDictionary<int, List<int>> OccourencesToId = [];
        foreach (var id in idToOccorounces.Keys) {
            int occourences = idToOccorounces[id];
            if (!OccourencesToId.ContainsKey(occourences)) {
                OccourencesToId[occourences] = [];
            }
            OccourencesToId[occourences].Add(id);
        }

        int product = 1;
        int i = 0;
        foreach (var occourences in OccourencesToId.Keys.Reverse()) {
            if (i == 3) break;
            foreach (var id in OccourencesToId[occourences]) {
                if (i == 3) break;
                product *= id;
                i++;
            }
        }
        Console.WriteLine(product);
    }    
}