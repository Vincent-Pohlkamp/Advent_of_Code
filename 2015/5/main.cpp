#include "../../general/read_input.h"

#include <cstdio>

#include <algorithm>
#include <string>
#include <vector>

namespace advent_of_code {
	std::string part1(const std::vector<std::string>& input) {
		constexpr static const char vowels[] = {'a', 'e', 'i', 'o', 'u'};
		constexpr static const char* naughty_strings[] = {"ab", "cd", "pq", "xy"};
		size_t result = 0;
		for (const std::string& s : input) {
			bool double_letter = false, vowels_present = false, naughty = false;
			size_t vowel_count = 0;
			for (size_t i = 0; i < s.size() - 1; i++) {
				if (s.empty()) {
					break;
				}

				const char c = s.at(i), c2 = s.at(i + 1);
				if (c == c2) {
					double_letter = true;
				}
			}

			for (const char& v : vowels) {
				vowel_count += std::count(s.begin(), s.end(), v);
			}
			if (vowel_count >= 3) {
				vowels_present = true;
			}

			for (const char* str : naughty_strings) {
				if (s.find(str) != std::string::npos) {
					naughty = true;
				}
			}

			if (double_letter && vowels_present && !naughty) {
				result++;
			}
		}

		return std::to_string(result);
	};

	std::string part2(const std::vector<std::string>& input) {
		size_t result = 0;
		for (const std::string& s : input) {
			bool repeat_letter = false, repeat_pair = false;
			for (size_t i = 0; i < s.size() - 2; i++) {
				if (s.empty() || (repeat_letter && repeat_pair)) {
					break;
				}

				const char c[3] = {s.at(i), s.at(i + 1), s.at(i + 2)};
				if (c[0] == c[2]) {
					repeat_letter = true;
				}

				if (s.find(s.substr(i, 2), i + 2) != std::string::npos) {
					repeat_pair = true;;
				}
			}

			if (repeat_letter && repeat_pair) {
				result++;
			}
		}

		return std::to_string(result);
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
