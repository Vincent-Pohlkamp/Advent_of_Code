#include "../../general/read_input.h"

#include <cstdint>
#include <cstdio>

#include <string>
#include <string_view>
#include <vector>

namespace advent_of_code{
	std::string part1(const std::vector<std::string>& input){
		size_t result = 0, number_of_char = 0;

		for (const std::string& s : input) {
			if (s.empty()) {
				continue;
			}

			size_t line_char = s.size() - 2;// first and last char are always '\"'
			number_of_char += s.size();
			for (size_t i = 1; i < s.size() - 1; i++) {
				const char c[2] = {s.at(i), s.at(i + 1)};
				if (c[0] == '\\') {
					if ((c[1] == '\\') || (c[1] == '\"')) {
						line_char--;
						i++;
					}
					else if (c[1] == 'x') {
						line_char -= 3;
						i += 3;
					}
				}
			}
			result += line_char;
		}

		return std::to_string(number_of_char - result);
	};

	std::string part2(const std::vector<std::string>& input){
		size_t result = 0, number_of_char = 0;

		for (const std::string& s : input) {
			if (s.empty()) {
				continue;
			}

			size_t line_char = s.size() + 2 + 2;// first and last char are always '\"' + extra '\"'
			number_of_char += s.size();
			for (size_t i = 1; i < s.size() - 1; i++) {
				const char c = s.at(i);
				if ((c == '\\') || (c == '\"')) {
					line_char++;
				}
			}
			result += line_char;
		}

		return std::to_string(result - number_of_char);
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
	printf("part 1: %s\n", answer_1.c_str() );

	answer_2 = advent_of_code::part2(input);
	printf("part 2: %s\n", answer_2.c_str() );

	printf("press any key to continue...\n\n");
	(void)getchar();
	return 0;
}
