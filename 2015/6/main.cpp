#include "../../general/read_input.h"

#include <cstdio>

#include <charconv>
#include <sstream>
#include <string>
#include <vector>

namespace advent_of_code {
	std::string part1(const std::vector<std::string>& input) {
		bool light[1000][1000] = {};
		size_t result = 0;

		for (const std::string& s : input) {
			size_t corners[4] = {}, index = 0, comma[2] = {};
			bool on = false, toggle = false;
			std::istringstream stream = std::istringstream(s);
			std::vector<std::string> s_vector;
			std::string s_temp;
			while (stream >> s_temp) {
				s_vector.push_back(s_temp);
			}

			if (s_vector.empty()) {
				continue;
			}

			if (s_vector.front() == "toggle") {
				toggle = true;
			}
			else if (s_vector.at(1) == "on") {
				on = true;
			}

			index = s_vector.size() - 2 - 1;

			comma[0] = s_vector.at(index).find(',');
			comma[1] = s_vector.back().find(',');

			std::from_chars(s_vector.at(index).data(), s_vector.at(index).data() + comma[0], corners[0]);
			std::from_chars(s_vector.at(index).data() + comma[0] + 1, s_vector.at(index).data() + s_vector.at(index).size(), corners[1]);
			std::from_chars(s_vector.back().data(), s_vector.back().data() + comma[1], corners[2]);
			std::from_chars(s_vector.back().data() + comma[1] + 1, s_vector.back().data() + s_vector.back().size(), corners[3]);

			for (size_t i = corners[0]; i <= corners[2]; i++) {
				for (size_t j = corners[1]; j <= corners[3]; j++) {
					light[i][j] = toggle ? !light[i][j] : on;
				}
			}
		}

		for (size_t i = 0; i < 1000; i++) {
			for (size_t j = 0; j < 1000; j++) {
				if (light[i][j]) {
					result++;
				}
			}
		}

		return std::to_string(result);
	};

	std::string part2(const std::vector<std::string>& input) {
		size_t light[1000][1000] = {};
		size_t result = 0;

		for (const std::string& s : input) {
			size_t corners[4] = {}, index = 0, comma[2] = {};
			bool on = false, toggle = false;
			std::istringstream stream = std::istringstream(s);
			std::vector<std::string> s_vector;
			std::string s_temp;
			while (stream >> s_temp) {
				s_vector.push_back(s_temp);
			}

			if (s_vector.empty()) {
				continue;
			}

			if (s_vector.front() == "toggle") {
				toggle = true;
			}
			else if (s_vector.at(1) == "on") {
				on = true;
			}

			index = s_vector.size() - 2 - 1;

			comma[0] = s_vector.at(index).find(',');
			comma[1] = s_vector.back().find(',');

			std::from_chars(s_vector.at(index).data(), s_vector.at(index).data() + comma[0], corners[0]);
			std::from_chars(s_vector.at(index).data() + comma[0] + 1, s_vector.at(index).data() + s_vector.at(index).size(), corners[1]);
			std::from_chars(s_vector.back().data(), s_vector.back().data() + comma[1], corners[2]);
			std::from_chars(s_vector.back().data() + comma[1] + 1, s_vector.back().data() + s_vector.back().size(), corners[3]);

			for (size_t i = corners[0]; i <= corners[2]; i++) {
				for (size_t j = corners[1]; j <= corners[3]; j++) {
					if (toggle) {
						light[i][j] += 2;
					}
					else if (on) {
						light[i][j]++;
					}
					else if (light[i][j] > 0) {
						light[i][j]--;
					}
				}
			}
		}

		for (size_t i = 0; i < 1000; i++) {
			for (size_t j = 0; j < 1000; j++) {
				result += light[i][j];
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
