#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <iterator>

namespace Day1
{
    int solution(std::ifstream &stream)
    {
        /*
            Find pairs in a line
                Store in std::set<std::pair<Coords>>

            For each pair
                Get distance between points
                Check the lines at y = pair.y + std::max(1, distance)
                    For each line, if 'x' on coords matches, this is a rectangle. +1 count
        */

        struct Corner {
            int x, y;
        };

        struct Line {
            Corner left, right;
            int length;
        };

        std::vector<Corner> corners;
        std::unordered_map<int, std::vector<Line>> linesMap;

        int x = 0;
        int y = 0;

        const std::vector<char> data { std::istreambuf_iterator<char> { stream }, std::istreambuf_iterator<char>{} };

        for (const auto pt : data)
        {
            if (pt == '\n') {
                auto &lines = linesMap.insert({y, {}}).first->second;

                for (auto left = corners.begin(); left < corners.end()-1; left++)
                {
                    for (auto right = left + 1; right != corners.end(); right++)
                    {
                        lines.emplace_back(*left, *right, (right->x - left->x));
                    }
                }
                y++;
                x = 0;
                corners.clear();
            } else {
                if (pt == '#') {
                    corners.emplace_back(x, y);
                }
                x++;
            }
        }


        int count = 0;
        for (const auto [row, lines] : linesMap)
        {
            for (const auto &topLine : lines)
            {
                const auto nextRow = row + topLine.length;
                if (nextRow >= linesMap.size()) {
                    continue;
                }

                const auto bottomLines = linesMap[nextRow];
                if (bottomLines.empty()) {
                    continue;
                }

                for (const auto &bottomLine : bottomLines)
                {
                    if (bottomLine.left.x == topLine.left.x && bottomLine.right.x == topLine.right.x) {
                        count++;
                    }
                }
            }
        }
        return count;
    }
};

int main()
{
    std::ifstream stream { RES_DIR "/input_day3.txt" };
    std::cout << "Day 1, Part 1: " << Day1::solution(stream) << " (371), Part 2: " << std::endl;
}