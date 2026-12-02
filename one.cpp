#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <array>
#include <vector>
#include <algorithm>

namespace Day1
{
    template<typename T>
    int base_solution(std::ifstream &stream, const T& comp)
    {
            stream.clear();
            stream.seekg(0);

            std::unordered_map<int, int> idCounts;
            for (std::array<char, 16> chars; stream.getline(&chars[0], 16);)
            {
                std::string numstr(chars.begin(), chars.end());
                const int id = std::stoi(numstr);
                if (idCounts.count(id)) {
                    idCounts[id]++;
                } else {
                    idCounts[id] = 1;
                }
            }

            std::vector<std::pair<int, int>> idCountsVector{};
            idCountsVector.reserve(idCounts.size());
            for (auto [key, val] : idCounts)
            {
                idCountsVector.push_back({key, val});
            }

            std::sort(idCountsVector.begin(), idCountsVector.end(), [&comp] (auto first, auto second) {
                return comp(first.second, second.second);
            });

            return idCountsVector[0].first * idCountsVector[1].first * idCountsVector[2].first;
    }

    namespace Part1 {
        int solution(std::ifstream &stream)
        {
            return base_solution(stream,  std::greater<int>());
        }
    }
    namespace Part2 {
        int solution(std::ifstream &stream)
        {
            return base_solution(stream,  std::less<int>());
        }
    }
};

int main(int, char**){
    std::ifstream stream { RES_DIR "/input_day1.txt" };
    std::cout << "Day 1: Part 1: " << Day1::Part1::solution(stream) << ", Part 2: " << Day1::Part2::solution(stream) << std::endl;
}
