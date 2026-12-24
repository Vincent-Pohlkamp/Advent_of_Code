#include "../../general/read_input.h"

#include <cstdint>
#include <cstdio>

#include <string>
#include <unordered_set>
#include <vector>

namespace advent_of_code {
	struct coordinate {
		int32_t x = 0;
		int32_t y = 0;

		std::uint64_t operator()(const coordinate& c) const {
			return ((uint64_t)c.x << 32) | ((uint64_t)c.y);
		}

		bool operator==(const coordinate& c) const {
			return x == c.x && y == c.y;
		}
	};

	std::string part1(const std::vector<std::string>& input) {
		coordinate coord = {0, 0};
		size_t houses = 0;
		std::unordered_set<advent_of_code::coordinate, advent_of_code::coordinate> coord_set;

		if (coord_set.insert(coord).second) {
			houses++;
		}

		for (const char& c : input.front()) {
			switch (c) {
				case '^':
					coord.y++;
					break;
				case '>':
					coord.x++;
					break;
				case 'v':
					coord.y--;
					break;
				case '<':
					coord.x--;
					break;
				default:
					break;
			}

			if (coord_set.insert(coord).second) {
				houses++;
			}
		}

		return std::to_string(houses);
	};

	std::string part2(const std::vector<std::string>& input) {
		coordinate coord = {0, 0}, coord2 = {0, 0};
		size_t houses = 0;
		std::unordered_set<advent_of_code::coordinate, advent_of_code::coordinate> coord_set;

		if (coord_set.insert(coord).second) {
			houses++;
		}

		for (size_t i = 0; i < input.front().size() - 1; i += 2) {
			const char c = input.front().at(i), c2 = input.front().at(i + 1);
			switch (c) {
				case '^':
					coord.y++;
					break;
				case '>':
					coord.x++;
					break;
				case 'v':
					coord.y--;
					break;
				case '<':
					coord.x--;
					break;
				default:
					break;
			}

			if (coord_set.insert(coord).second) {
				houses++;
			}

			switch (c2) {
				case '^':
					coord2.y++;
					break;
				case '>':
					coord2.x++;
					break;
				case 'v':
					coord2.y--;
					break;
				case '<':
					coord2.x--;
					break;
				default:
					break;
			}

			if (coord_set.insert(coord2).second) {
				houses++;
			}
		}

		return std::to_string(houses);
	};
}//namespace advent_of_code

int main(void) {
	std::vector<std::string> input;
	std::string answer_1, answer_2;
	const int result = advent_of_code::read_input(input);
	if (result != 0) {
		return -1;
	}

	answer_1 = advent_of_code::part1(input);
	printf("part 1: %s\n", answer_1.c_str());

	answer_2 = advent_of_code::part2(input);
	printf("part 2: %s\n", answer_2.c_str());

	printf("press any key to continue...\n\n");
	(void)getchar();
	return 0;
}
