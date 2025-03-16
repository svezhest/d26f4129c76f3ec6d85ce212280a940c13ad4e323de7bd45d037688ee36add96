#pragma once

#include <iostream>
#include <sstream>
#include <string>
#include <cctype>
#include <vector>

static inline std::string trim_copy(const std::string &s) {
	size_t start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
	size_t end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
	return s.substr(start, end - start);
}

static inline std::vector<std::string> split_string(const std::string &s, char delim) {
    std::vector<std::string> parts;
    std::stringstream ss(s);
    std::string part;
    while (std::getline(ss, part, delim)) {
        if (!part.empty()) {
            parts.push_back(part);
        }
    }
    return parts;
}

static inline std::vector<std::string> split_lines(const std::string &s) {
    return split_string(s, '\n');
}

static inline std::string run_solution_with_input(int (*entry)(), const std::string &input) {
	std::streambuf *cin_backup = std::cin.rdbuf();
	std::streambuf *cout_backup = std::cout.rdbuf();

	std::istringstream in(input);
	std::ostringstream out;
	std::cin.rdbuf(in.rdbuf());
	std::cout.rdbuf(out.rdbuf());

	entry();

	std::cin.rdbuf(cin_backup);
	std::cout.rdbuf(cout_backup);

	return out.str();
}