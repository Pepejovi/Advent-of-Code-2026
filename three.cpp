#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <iterator>

struct Tree {
    int x, y;
};

bool operator==(const Tree& left, const Tree& right)
{
    return left.x == right.x && left.y == right.y;
}

namespace Part1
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

        struct Line {
            Tree left, right;
            int length;
        };

        std::vector<Tree> trees;
        std::unordered_map<int, std::vector<Line>> linesMap;

        int x = 0;
        int y = 0;

        const std::vector<char> data { std::istreambuf_iterator<char> { stream }, std::istreambuf_iterator<char>{} };

        for (const auto pt : data)
        {
            if (pt == '\n') {
                auto &lines = linesMap.insert({y, {}}).first->second;

                for (auto left = trees.begin(); left < trees.end()-1; left++)
                {
                    for (auto right = left + 1; right != trees.end(); right++)
                    {
                        lines.emplace_back(*left, *right, (right->x - left->x));
                    }
                }
                y++;
                x = 0;
                trees.clear();
            } else {
                if (pt == '#') {
                    trees.emplace_back(x, y);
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

namespace Part2
{
    int solution(std::ifstream &stream)
    {
        stream.clear();
        stream.seekg(0);

        const std::vector<char> data { std::istreambuf_iterator<char>{stream}, std::istreambuf_iterator<char>{} };

        std::unordered_map<int, std::unordered_map<int, bool>> treesByRowAndColumn;

        // std::vector<Tree> trees;
        int x = 0, y = 0;
        for (const auto &c : data) {
            if (c == '\n') {
                y++;
                x = 0;
            } else {
                if (c == '#') {
                    // trees.emplace_back(x, y);
                    treesByRowAndColumn[y][x] = true;
                }
                x++;
            }
        }

        struct Vec2 {
            int x, y;
        };

        int count = 0;

        for (const auto [topLeftRowIdx, topLeftRow] : treesByRowAndColumn)
        {
            for (const auto [topLeftColIdx, _] : topLeftRow)
            {
                const Tree topLeft { .x = topLeftColIdx, .y = topLeftRowIdx };

                for (const auto [topRightRowIdx, topRightRow] : treesByRowAndColumn)
                {
                    for (const auto [topRightColIdx, _] : topRightRow)
                    {
                        if (topRightColIdx > topLeftColIdx && topRightRowIdx >= topLeftRowIdx) {
                            const Tree topRight { .x = topRightColIdx, .y = topRightRowIdx };

                            const Vec2 delta {
                                .x = -(topRight.y - topLeft.y),
                                .y = (topRight.x - topLeft.x)
                            };
                            const Tree bottomRight { .x = topRight.x + delta.x, .y = topRight.y + delta.y };
                            const Tree bottomLeft { .x = topLeft.x + delta.x, .y = topLeft.y + delta.y };

                            if (treesByRowAndColumn.contains(bottomRight.y) && treesByRowAndColumn[bottomRight.y].contains(bottomRight.x))
                            {
                                if (treesByRowAndColumn.contains(bottomLeft.y) && treesByRowAndColumn[bottomLeft.y].contains(bottomLeft.x))
                                {
                                    count++;
                                }
                            }
                        }
                    }
                }
            }
        }

        return count;
    }
}

int main()
{
    std::ifstream stream { RES_DIR "/input_day3.txt" };
    std::ifstream test_stream { RES_DIR "/input_test.txt" };
    std::cout << "Day 1, Part 1: " << Part1::solution(stream) << " (371), Part 2: " << Part2::solution(stream) << " (1907)" << std::endl;
}