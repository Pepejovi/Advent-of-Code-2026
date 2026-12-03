#include <fstream>
#include <iostream>
#include <array>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <set>

std::unordered_map<char, int> waypoint_distances {
    { 'r', 0},
    { 'o', 1},
    { 'y', 2},
    { 'g', 3},
    { 'b', 4},
    { 'v', 5}
};

int distance_compute(char left, char right)
{
    int left_dist = waypoint_distances[left];
    int right_dist = waypoint_distances[right];

    if (right_dist > left_dist) {
        return (right_dist - left_dist);
    } else {
        return (waypoint_distances.size() - left_dist) + right_dist;
    }
}

namespace Part1
{
    int solution(std::ifstream &stream)
    {
        stream.clear();
        stream.seekg(0);

        int distance = 0;
        auto last_char = 'r';

        for (char next_char; stream.get(next_char);)
        {
            distance += distance_compute(last_char, next_char);
            last_char = next_char;
        }

        return distance;
    }
}

namespace Part2
{
    int solution(std::ifstream &stream)
    {
        stream.clear();
        stream.seekg(0);

        std::unordered_map<char, int> waypoint_count {{'r', 1}};
        for (char next; stream.get(next);)
        {
            waypoint_count[next]++;
        }

        std::set<char> used_waypoints;
        for (const auto &[key, _] : waypoint_count) {
            used_waypoints.insert(key);
        }

        /*
            Calculate digits for repeated waypoints first

            e.g. r -> rybryb
            available: 3r 2y 2b

            r -> r -> r = 6 * 2
            y -> y = 6 * 1
            b -> b = 6 * 1

            total = 6*2 + 6 + 6 => 24
        */

        int traveled = 0;
        for (const auto [waypoint, count] : waypoint_count)
        {
            if (count >= 2) {
                traveled += (count - 1) * 6;
            }
        }


        /*
            Then calculate the step to go from unique digit to unique digit
            Starting at 'r', for each unique key
                available = 'ryb'
                curr = 'r'
                next = highest distance available from 'curr'
                remove next from available
        */

        // Find most expensive available waypoint from used, add travel cost, move current to the waypoint
        std::set<char> available_waypoints = used_waypoints;
        available_waypoints.erase('r');
        char current = 'r';
        for (int i = 0; i < used_waypoints.size(); i++)
        {
            char next;
            int highest_distance = 0;
            for (const auto used : available_waypoints)
            {
                auto d = distance_compute(current, used);
                if (d > highest_distance) {
                    next = used;
                    highest_distance = d;
                }
            }
            traveled += highest_distance;
            available_waypoints.erase(next);
            current = next;
        }

        return traveled;
    }
}

int main()
{
    std::ifstream stream { RES_DIR "/input_day2.txt" };
    std::cout << "Part 1: " << Part1::solution(stream) << " (3604), Part 2: " << Part2::solution(stream) << " (5965)" << std::endl;
}