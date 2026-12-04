#include <algorithm>
#include <complex>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <functional>
#include <ios>
#include <iterator>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

void part1(std::vector<std::string_view> data) {
    std::unordered_map<std::string_view, std::size_t> counts;

    for(const auto sv: data) {
        counts[sv] += 1;
    }

    std::vector<std::pair<std::string_view, std::size_t>> items(counts.begin(), counts.end());
    std::ranges::sort(items, std::greater{}, &std::pair<std::string_view, std::size_t>::second);

    auto answer = 1;
    for (const auto& [key, count] : items | std::views::take(3)) {
        answer *= std::stoul(std::string(key));
    }

    std::println("Part 1: {}", answer);
}

void part2(std::vector<std::string_view> data) {
    std::unordered_map<std::string_view, std::size_t> counts;

    for(const auto sv: data) {
        counts[sv] += 1;
    }

    std::vector<std::pair<std::string_view, std::size_t>> items(counts.begin(), counts.end());
    std::ranges::sort(items, std::less{}, &std::pair<std::string_view, std::size_t>::second);

    auto answer = 1;
    for (const auto& [key, count] : items | std::views::take(3)) {
        answer *= std::stoul(std::string(key));
    }

    std::println("Part 1: {}", answer);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::println("Please provide an input file");
        std::exit(1);
    }

    std::filesystem::path path(argv[1]);
    if (!std::filesystem::exists(path)) {
        std::println("Provided path {} doesn't exist", path.string());
        std::exit(1);
    }

    std::ifstream input_stream(argv[1], std::ios::binary);
    std::string input(std::filesystem::file_size(path), '\0');
    input_stream.read(input.data(), static_cast<std::streamsize>(input.size()));
    std::println("Working on day1: {}", argv[1]);


    std::vector<std::string_view>lines;

    for (auto part : input | std::views::split('\n')
                           | std::views::filter([](const auto& p){return !p.empty();}))
    {
        lines.emplace_back(part.begin(), part.end());
    }

    part1(lines);
    part2(lines);

    return 0;
}
