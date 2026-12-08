#include <algorithm>
#include <filesystem>
#include <fstream>
#include <ios>
#include <print>

struct Counter {
    static constexpr std::string seq{"roygbv"};

    std::size_t pos = 0;

    long process_distance(std::string instructions) {
        long answer = 0;
        for(const auto& ch : instructions) {
            for(auto n = seq[(pos + 1) % seq.size()]; n != ch; n = seq[++pos % seq.size()]) {
                answer += 1;
            }
        }
        return answer;
    }
};

std::string maximize_order(std::string input) {
    static constexpr std::string seq = "roygbv";

    auto res = input;
    auto sort_fn = [](char lh, char rh) {
        static constexpr std::string prio = "oygbvr";
        auto il = prio.find(lh);
        auto ir = prio.find(rh);
        return il > ir;
    };
    std::sort(res.begin(), res.end(), sort_fn);

    return res;
}

void part1(std::string input) {
    Counter counter{};

    auto dist = counter.process_distance(input);

    std::println("Part 1: {}", dist);
}

void part2(std::string input) {
    auto maxxed = maximize_order(input);

    Counter counter{};
    auto dist = counter.process_distance(maxxed);

    std::println("Part 2: {}", dist);
}

int main(int argc, char *argv[]) {
    std::println("Day2");
    if (argc < 2) {
        std::println("Please provide an input file");
        std::exit(1);
    }

    std::filesystem::path path{argv[1]};

    if(!std::filesystem::exists(path)) {
        std::println(stderr, "{} doesn't exist", path.string());
        std::exit(1);
    }

    std::ifstream input_stream(path);
    std::string input(std::filesystem::file_size(path), '\0');
    input_stream.read(input.data(), static_cast<std::streamsize>(input.size()));
    std::string ws{" \r\n   \0"};

    input.erase(input.find_last_not_of(ws) + 1);
    input.erase(0, input.find_first_not_of(ws));


    part1(input);
    part2(input);
}
