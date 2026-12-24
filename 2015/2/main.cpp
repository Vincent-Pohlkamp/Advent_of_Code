#include "../../general/read_input.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>

#include <charconv>
#include <string>
#include <string_view>
#include <vector>

namespace advent_of_code {
	std::string part1(const std::vector<std::string>& input) {
		size_t area = 0;
		for (const std::string& s : input) {
			size_t dimensions[3] = {}, area_temp[3] = {};
			const size_t x[2] = {s.find_first_of('x'), s.find_last_of('x')};
			const char* p = s.data();
			std::from_chars(p, p + x[0], dimensions[0]);
			std::from_chars(p + x[0] + 1, p + x[1], dimensions[1]);
			std::from_chars(p + x[1] + 1, p + s.size(), dimensions[2]);
			area_temp[0] = dimensions[0] * dimensions[1];
			area_temp[1] = dimensions[0] * dimensions[2];
			area_temp[2] = dimensions[1] * dimensions[2];
			area += 2 * (area_temp[0] + area_temp[1] + area_temp[2]);
			area += std::min({area_temp[0], area_temp[1], area_temp[2]});
		}
		return std::to_string(area);
	};

	std::string part2(const std::vector<std::string>& input) {
		size_t area = 0;
		for (const std::string& s : input) {
			size_t dimensions[3] = {}, area_temp = 0;
			const size_t x[2] = {s.find_first_of('x'), s.find_last_of('x')};
			const char* p = s.data();
			std::from_chars(p, p + x[0], dimensions[0]);
			std::from_chars(p + x[0] + 1, p + x[1], dimensions[1]);
			std::from_chars(p + x[1] + 1, p + s.size(), dimensions[2]);
			area_temp = dimensions[0] + dimensions[1] + dimensions[2];
			area += 2 * (area_temp - std::max({dimensions[0], dimensions[1], dimensions[2]}));
			area += dimensions[0] * dimensions[1] * dimensions[2];
		}
		return std::to_string(area);
	};
}//namespace advent_of_code

int main(void) {
	std::vector<std::string> input;
	std::string answer_1, answer_2;
	int result = advent_of_code::read_input(input);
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
