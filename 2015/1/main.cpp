#include "../../general/read_input.h"

#include <cstdint>
#include <cstdio>

#include <string>
#include <vector>

namespace advent_of_code {
	std::string part1(const std::vector<std::string>& input) {
		int32_t floor = 0;
		for (const char& c : input.front() ) {
			if (c == '(') {
				floor++;
			}
			else if (c == ')') {
				floor--;
			}
		}
		return std::to_string(floor);
	};

	std::string part2(const std::vector<std::string>& input) {
		int32_t floor = 0;
		size_t step = 1;
		for (const char& c : input.front() ) {
			if (c == '(') {
				floor++;
			}
			else if (c == ')') {
				floor--;
			}
			if (floor == -1) {
				break;
			}
			step++;
		}
		return std::to_string(step);
	};
}//namespace advent_of_code

int main(void) {
	std::vector<std::string> input;
	std::string answer_1, answer_2;
	const int result = advent_of_code::read_input(input);
	if (result != 0) {
		return result;
	}

	answer_1 = advent_of_code::part1(input);
	printf("part 1: %s\n", answer_1.c_str());

	answer_2 = advent_of_code::part2(input);
	printf("part 2: %s\n", answer_2.c_str());

	printf("press any key to continue...\n\n");
	(void)getchar();
	return 0;
}
