#include "read_input.h"


#include <cstdint>
#include <cstdio>

#include <string>
#include <vector>

namespace advent_of_code {
	int read_input(std::vector<std::string>& input) {
		FILE* file1 = std::fopen("input.txt", "r");
		int c = 0;

		if (!file1) {
			printf("failed to open input.txt\r\n\r\n");
			return -1;
		}

		input.push_back(std::string() );
		while ( (c = fgetc(file1) ) != EOF) {
			if (c == '\n' && !input.back().empty()) {
				input.push_back(std::string() );
			}
			else {
				input.back().push_back( (char)c);
			}
		}

		if (std::fclose(file1) != 0) {
			printf("failed to close input.txt");
			return -2;
		}

		return 0;
	}
}//namespace advent_of_code
