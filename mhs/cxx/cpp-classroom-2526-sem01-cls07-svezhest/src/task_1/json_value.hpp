#pragma once
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace cls07 {

class JsonValue {
  public:
    using ListType = std::vector<JsonValue>;
    using StringType = std::string;
    JsonValue();
    JsonValue(bool b);
    JsonValue(int i);
    JsonValue(char c);
    JsonValue(const std::string &s);
    JsonValue(const char *s);
    JsonValue(const ListType &lst);
    JsonValue(const JsonValue &other);

    JsonValue &operator=(bool b);
    JsonValue &operator=(int i);
    JsonValue &operator=(char c);
    JsonValue &operator=(const std::string &s);
    JsonValue &operator=(const char *s);
    JsonValue &operator=(const ListType &lst);
    JsonValue &operator=(const JsonValue &other);

    bool IsNull() const;
    bool IsBool() const;
    bool IsInt() const;
    bool IsString() const;
    bool IsArray() const;

    bool &GetBool();
    int &GetInt();
    std::string &GetString();
    ListType &GetArray();

    bool GetBool() const;
    int GetInt() const;
    const std::string &GetString() const;
    const ListType &GetArray() const;

    void SetNull();
    void Append(const JsonValue &value);
    JsonValue &operator[](size_t index);
    const JsonValue &operator[](size_t index) const;

  private:
    std::variant<std::nullptr_t, bool, int, std::string, ListType> data_;
};

} // namespace cls07