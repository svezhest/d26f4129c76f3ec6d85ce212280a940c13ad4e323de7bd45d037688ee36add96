#include "get_size.hpp"
#include <algorithm>
#include <cctype>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

namespace cls_06 {

size_t typeSize(const std::string &type) {
    if (type == "char") {
        return 1;
    }
    if (type == "short") {
        return 2;
    }
    if (type == "int" || type == "float") {
        return 4;
    }
    if (type == "double" || type == "long") {
        return 8;
    }
    return 0;
}

size_t typeAlign(const std::string &type) {
    if (type == "char") {
        return 1;
    }
    if (type == "short") {
        return 2;
    }
    if (type == "int" || type == "float") {
        return 4;
    }
    if (type == "double" || type == "long") {
        return 8;
    }
    return 1;
}

struct Field {
    size_t size;
    size_t alignment;
};

size_t GetSize(const std::string &struct_definition) {
    size_t start = struct_definition.find('{');
    size_t end = struct_definition.find_last_of('}');
    if (start == std::string::npos || end == std::string::npos ||
        start >= end) {
        return 1;
    }

    std::string body = struct_definition.substr(start + 1, end - start - 1);

    std::vector<Field> fields;

    std::istringstream stream(body);
    std::string line;
    std::regex ws_regex("\\s+");
    while (std::getline(stream, line, ';')) {
        line = std::regex_replace(line, std::regex("^\\s+|\\s+$"), "");
        if (line.empty()) {
            continue;
        }

        size_t alignas_pos = line.find("alignas");
        size_t alignas_value = 0;

        std::string type;

        if (alignas_pos != std::string::npos) {
            std::smatch match;
            std::regex alignas_regex(R"(alignas\s*\(\s*(\d+)\s*\))");
            if (std::regex_search(line, match, alignas_regex)) {
                alignas_value = std::stoull(match[1].str());
                line = std::regex_replace(line, alignas_regex, "");
                line = std::regex_replace(line, std::regex("^\\s+|\\s+$"), "");
            }
        }

        std::istringstream line_stream(line);
        line_stream >> type;

        if (type.empty()) {
            continue;
        }

        size_t field_size = typeSize(type);
        size_t field_align = alignas_value ? alignas_value : typeAlign(type);

        fields.push_back({field_size, field_align});
    }

    if (fields.empty()) {
        return 1;
    }

    size_t offset = 0;
    size_t max_align = 1;

    for (const auto &field : fields) {
        max_align = std::max(max_align, field.alignment);
        offset =
            (offset + field.alignment - 1) / field.alignment * field.alignment;
        offset += field.size;
    }

    size_t size = ((offset + max_align - 1) / max_align) * max_align;
    return size;
}

} // namespace cls_06
