#include "json_value.hpp"
#include <type_traits>

namespace cls07 {

template <typename T>
const T &get_or_throw(const std::variant<std::nullptr_t, bool, int, std::string,
                                         JsonValue::ListType> &var) {
    if (!std::holds_alternative<T>(var)) {
        throw std::bad_variant_access();
    }
    return std::get<T>(var);
}

JsonValue::JsonValue() : data_(nullptr) {}

JsonValue::JsonValue(bool b) : data_(b) {}
JsonValue &JsonValue::operator=(bool b) {
    data_ = b;
    return *this;
}

JsonValue::JsonValue(int i) : data_(i) {}
JsonValue &JsonValue::operator=(int i) {
    data_ = i;
    return *this;
}

JsonValue::JsonValue(char c) : data_(std::string(1, c)) {}
JsonValue &JsonValue::operator=(char c) {
    data_ = std::string(1, c);
    return *this;
}

JsonValue::JsonValue(const std::string &s) : data_(s) {}
JsonValue &JsonValue::operator=(const std::string &s) {
    data_ = s;
    return *this;
}

JsonValue::JsonValue(const char *s) : data_(std::string(s)) {}
JsonValue &JsonValue::operator=(const char *s) {
    data_ = std::string(s);
    return *this;
}

JsonValue::JsonValue(const ListType &lst) : data_(lst) {}
JsonValue &JsonValue::operator=(const ListType &lst) {
    data_ = lst;
    return *this;
}

JsonValue::JsonValue(const JsonValue &other) : data_(other.data_) {}

JsonValue &JsonValue::operator=(const JsonValue &other) {
    if (this != &other) {
        data_ = other.data_;
    }
    return *this;
}

bool JsonValue::IsNull() const {
    return std::holds_alternative<std::nullptr_t>(data_);
}
bool JsonValue::IsBool() const { return std::holds_alternative<bool>(data_); }
bool JsonValue::IsInt() const { return std::holds_alternative<int>(data_); }
bool JsonValue::IsString() const {
    return std::holds_alternative<std::string>(data_);
}
bool JsonValue::IsArray() const {
    return std::holds_alternative<ListType>(data_);
}

bool &JsonValue::GetBool() {
    if (!IsBool()) {
        data_ = false;
    }
    return std::get<bool>(data_);
}

int &JsonValue::GetInt() {
    if (!IsInt()) {
        data_ = 0;
    }
    return std::get<int>(data_);
}

std::string &JsonValue::GetString() {
    if (!IsString()) {
        data_ = std::string();
    }
    return std::get<std::string>(data_);
}

JsonValue::ListType &JsonValue::GetArray() {
    if (!IsArray()) {
        data_ = ListType();
    }
    return std::get<ListType>(data_);
}

bool JsonValue::GetBool() const { return get_or_throw<bool>(data_); }
int JsonValue::GetInt() const { return get_or_throw<int>(data_); }
const std::string &JsonValue::GetString() const {
    return get_or_throw<std::string>(data_);
}
const JsonValue::ListType &JsonValue::GetArray() const {
    return get_or_throw<ListType>(data_);
}

void JsonValue::SetNull() { data_ = nullptr; }

void JsonValue::Append(const JsonValue &value) {
    if (!IsArray()) {
        data_ = ListType();
    }
    std::get<ListType>(data_).push_back(value);
}

JsonValue &JsonValue::operator[](size_t index) {
    if (!IsArray()) {
        data_ = ListType();
    }
    return std::get<ListType>(data_).at(index);
}

const JsonValue &JsonValue::operator[](size_t index) const {
    if (!IsArray()) {
        throw std::bad_variant_access();
    }
    return std::get<ListType>(data_).at(index);
}

} // namespace cls07