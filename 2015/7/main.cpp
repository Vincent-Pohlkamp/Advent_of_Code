#include "../../general/read_input.h"

#include <cctype>
#include <cstdint>
#include <cstdio>

#include <charconv>
#include <sstream>
#include <string>
#include <vector>

namespace advent_of_code {
	enum class operators : uint8_t {
		assign = 0,
		lshift,
		rshift,
		and_,
		or_,
		not_,
	};

	struct struct_puzzle {
		advent_of_code::operators op;
		bool solved = false, param2 = false, param_defined[2] = {false, false};
		uint64_t data_in = 0, data_in2 = 0, data_out = 0;
		std::string name_in, name_in2, name_out;
	};

	std::string part1(const std::vector<std::string>& input) {
		size_t count = 0;
		std::vector<advent_of_code::struct_puzzle> puzzle_struct_vector;
		for (const std::string& s : input) {
			std::istringstream stream = std::istringstream(s);
			std::vector<std::string> s_vector;
			std::string s_temp;
			advent_of_code::struct_puzzle puzzle_struct;

			while (stream >> s_temp) {
				s_vector.push_back(s_temp);
			}

			if (s_vector.empty()) {
				continue;
			}

			puzzle_struct.name_out = s_vector.back();

			//already fill in entries that have value asignment
			if (s_vector.size() == 3) {
				puzzle_struct.op = advent_of_code::operators::assign;
				s_temp = s_vector.front();
				if ((bool)isdigit((unsigned char)s_temp.front())) {
					std::from_chars(s_temp.data(), s_temp.data() + s_temp.size(), puzzle_struct.data_out);
					puzzle_struct.param_defined[0] = true;
					puzzle_struct.solved = true;
				}
				puzzle_struct.name_in = s_temp;
			}
			else {
				if (s_vector.front() == "NOT") {
					puzzle_struct.op = advent_of_code::operators::not_;
					puzzle_struct.name_in = s_vector.at(1);
				}
				else {
					s_temp = s_vector.at(1);
					if (s_temp == "AND") {
						puzzle_struct.op = advent_of_code::operators::and_;
					}
					else if (s_temp == "OR") {
						puzzle_struct.op = advent_of_code::operators::or_;
					}
					else if (s_temp == "LSHIFT") {
						puzzle_struct.op = advent_of_code::operators::lshift;
					}
					else if (s_temp == "RSHIFT") {
						puzzle_struct.op = advent_of_code::operators::rshift;
					}
					puzzle_struct.param2 = true;
					puzzle_struct.name_in = s_vector.front();
					puzzle_struct.name_in2 = s_vector.at(2);

					//already fill in LSHIFT/RSHIFT and AND/OR with numeric argument
					if ((bool)isdigit((unsigned char)s_vector.front().front())) {
						puzzle_struct.param_defined[0] = true;
						std::from_chars(s_vector.front().data(), s_vector.front().data() + s_vector.front().size(), puzzle_struct.data_in);
					}
					if ((bool)isdigit((unsigned char)s_vector.at(2).front())) {
						puzzle_struct.param_defined[1] = true;
						std::from_chars(s_vector.at(2).data(), s_vector.at(2).data() + s_vector.at(2).size(), puzzle_struct.data_in2);
					}
				}
			}

			puzzle_struct_vector.push_back(puzzle_struct);
		}

		//add data_out of defined variables to data_in or data_in2 of other variables
		for (const advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
			if (s.solved) {
				for (advent_of_code::struct_puzzle& s2 : puzzle_struct_vector) {
					if (s.name_out == s2.name_in) {
						s2.data_in = s.data_out;
						s2.param_defined[0] = true;
					}
					if (s.name_out == s2.name_in2) {
						s2.data_in2 = s.data_out;
						s2.param_defined[1] = true;
					}
				}
			}
		}

		//
		for (size_t i = 0; i < puzzle_struct_vector.size(); i++) {
			for (size_t j = 0; j < puzzle_struct_vector.size(); j++) {
				advent_of_code::struct_puzzle& ref = puzzle_struct_vector.at(j);
				if (ref.solved) {
					continue;
				}

				bool calc_result = false;

				//1 argument and solved
				if (!ref.param2 && ref.param_defined[0]) {
					calc_result = true;
				}
				//2 arguments and both solved
				if (ref.param2 && ref.param_defined[0] && ref.param_defined[1]) {//and, or with names
					calc_result = true;
				}

				if (calc_result) {
					switch (ref.op) {
						case advent_of_code::operators::assign:
							ref.data_out = ref.data_in & UINT16_MAX;
							break;
						case advent_of_code::operators::lshift:
							ref.data_out = (ref.data_in << ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::rshift:
							ref.data_out = (ref.data_in >> ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::and_:
							ref.data_out = (ref.data_in & ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::or_:
							ref.data_out = (ref.data_in | ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::not_:
							ref.data_out = (~ref.data_in) & UINT16_MAX;
							break;
					}
					ref.solved = true;
					for (advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
						if (ref.name_out == s.name_in) {
							s.data_in = ref.data_out;
							s.param_defined[0] = true;
						}
						if (ref.name_out == s.name_in2) {
							s.data_in2 = ref.data_out;
							s.param_defined[1] = true;
						}
					}
				}
			}
		}

		for (const advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
			if (s.name_out == "a") {
				count = s.data_out;
				break;
			}
		}

		return std::to_string(count & UINT16_MAX);
	};

	std::string part2(const std::vector<std::string>& input, const std::string& answer_1) {
		size_t count = 0;
		std::vector<advent_of_code::struct_puzzle> puzzle_struct_vector;
		for (const std::string& s : input) {
			std::istringstream stream = std::istringstream(s);
			std::vector<std::string> s_vector;
			std::string s_temp;
			advent_of_code::struct_puzzle puzzle_struct;

			while (stream >> s_temp) {
				s_vector.push_back(s_temp);
			}

			if (s_vector.empty()) {
				continue;
			}

			puzzle_struct.name_out = s_vector.back();

			//already fill in entries that have value asignment
			if (s_vector.size() == 3) {
				puzzle_struct.op = advent_of_code::operators::assign;
				s_temp = s_vector.front();
				if ((bool)isdigit((unsigned char)s_temp.front())) {
					std::from_chars(s_temp.data(), s_temp.data() + s_temp.size(), puzzle_struct.data_out);
					puzzle_struct.param_defined[0] = true;
					puzzle_struct.solved = true;
				}
				puzzle_struct.name_in = s_temp;
				//part 2
				if (puzzle_struct.name_out == "b") {
					std::from_chars(answer_1.data(), answer_1.data() + answer_1.size(), puzzle_struct.data_out);
				}
			}
			else {
				if (s_vector.front() == "NOT") {
					puzzle_struct.op = advent_of_code::operators::not_;
					puzzle_struct.name_in = s_vector.at(1);
				}
				else {
					s_temp = s_vector.at(1);
					if (s_temp == "AND") {
						puzzle_struct.op = advent_of_code::operators::and_;
					}
					else if (s_temp == "OR") {
						puzzle_struct.op = advent_of_code::operators::or_;
					}
					else if (s_temp == "LSHIFT") {
						puzzle_struct.op = advent_of_code::operators::lshift;
					}
					else if (s_temp == "RSHIFT") {
						puzzle_struct.op = advent_of_code::operators::rshift;
					}
					puzzle_struct.param2 = true;
					puzzle_struct.name_in = s_vector.front();
					puzzle_struct.name_in2 = s_vector.at(2);

					//already fill in LSHIFT/RSHIFT and AND/OR with numeric argument
					if ((bool)isdigit((unsigned char)s_vector.front().front())) {
						puzzle_struct.param_defined[0] = true;
						std::from_chars(s_vector.front().data(), s_vector.front().data() + s_vector.front().size(), puzzle_struct.data_in);
					}
					if ((bool)isdigit((unsigned char)s_vector.at(2).front())) {
						puzzle_struct.param_defined[1] = true;
						std::from_chars(s_vector.at(2).data(), s_vector.at(2).data() + s_vector.at(2).size(), puzzle_struct.data_in2);
					}
				}
			}

			puzzle_struct_vector.push_back(puzzle_struct);
		}

		//add data_out of defined variables to data_in or data_in2 of other variables
		for (const advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
			if (s.solved) {
				for (advent_of_code::struct_puzzle& s2 : puzzle_struct_vector) {
					if (s.name_out == s2.name_in) {
						s2.data_in = s.data_out;
						s2.param_defined[0] = true;
					}
					if (s.name_out == s2.name_in2) {
						s2.data_in2 = s.data_out;
						s2.param_defined[1] = true;
					}
				}
			}
		}

		//
		for (size_t i = 0; i < puzzle_struct_vector.size(); i++) {
			for (size_t j = 0; j < puzzle_struct_vector.size(); j++) {
				advent_of_code::struct_puzzle& ref = puzzle_struct_vector.at(j);
				if (ref.solved) {
					continue;
				}

				bool calc_result = false;

				//1 argument and solved
				if (!ref.param2 && ref.param_defined[0]) {
					calc_result = true;
				}
				//2 arguments and both solved
				if (ref.param2 && ref.param_defined[0] && ref.param_defined[1]) {//and, or with names
					calc_result = true;
				}

				if (calc_result) {
					switch (ref.op) {
						case advent_of_code::operators::assign:
							ref.data_out = ref.data_in & UINT16_MAX;
							break;
						case advent_of_code::operators::lshift:
							ref.data_out = (ref.data_in << ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::rshift:
							ref.data_out = (ref.data_in >> ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::and_:
							ref.data_out = (ref.data_in & ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::or_:
							ref.data_out = (ref.data_in | ref.data_in2) & UINT16_MAX;
							break;
						case advent_of_code::operators::not_:
							ref.data_out = (~ref.data_in) & UINT16_MAX;
							break;
					}
					ref.solved = true;
					for (advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
						if (ref.name_out == s.name_in) {
							s.data_in = ref.data_out;
							s.param_defined[0] = true;
						}
						if (ref.name_out == s.name_in2) {
							s.data_in2 = ref.data_out;
							s.param_defined[1] = true;
						}
					}
				}
			}
		}

		for (const advent_of_code::struct_puzzle& s : puzzle_struct_vector) {
			if (s.name_out == "a") {
				count = s.data_out;
				break;
			}
		}

		return std::to_string(count & UINT16_MAX);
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

	answer_2 = advent_of_code::part2(input, answer_1);
	printf("part 2: %s\n", answer_2.c_str());

	printf("press any key to continue...\n\n");
	(void)getchar();
	return 0;
}
