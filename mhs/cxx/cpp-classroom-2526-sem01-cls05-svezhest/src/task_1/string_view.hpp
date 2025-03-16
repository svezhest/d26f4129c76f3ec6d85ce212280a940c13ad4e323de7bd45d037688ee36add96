#pragma once
#include <cstddef>
#include <string>

class StringView {
  public:
    static constexpr size_t npos = static_cast<size_t>(-1);

    StringView();
    StringView(const char *str);
    StringView(const std::string &str);
    StringView(const char *data, size_t size);

    StringView &operator=(const char *str);
    StringView &operator=(const std::string &str);
    StringView &operator=(const StringView &other);

    const char *data() const;
    size_t size() const;
    bool empty() const;

    char &operator[](size_t pos) const;

    StringView substr(size_t pos = 0, size_t end = npos) const;

    size_t find(char ch, size_t pos = 0) const;
    size_t find(const StringView &sv, size_t pos = 0) const;

    bool startsWith(char ch) const;
    bool startsWith(const StringView &sv) const;
    bool endsWith(char ch) const;
    bool endsWith(const StringView &sv) const;

    size_t findFirstOf(char ch, size_t pos = 0) const;
    size_t findFirstOf(const StringView &sv, size_t pos = 0) const;
    size_t findFirstNotOf(char ch, size_t pos = 0) const;
    size_t findFirstNotOf(const StringView &sv, size_t pos = 0) const;

    void removePrefix(size_t n);

  private:
    const char *m_data = nullptr;
    size_t m_size = 0;
};
