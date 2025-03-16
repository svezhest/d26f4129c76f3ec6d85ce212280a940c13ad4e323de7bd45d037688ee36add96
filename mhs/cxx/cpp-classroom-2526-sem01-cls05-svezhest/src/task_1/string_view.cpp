#include "string_view.hpp"
#include <algorithm>
#include <cstring>

StringView::StringView() : m_data(nullptr), m_size(0) {}

StringView::StringView(const char *str) {
    if (str) {
        m_data = str;
        m_size = std::strlen(str);
    } else {
        m_data = nullptr;
        m_size = 0;
    }
}

StringView::StringView(const std::string &str)
    : m_data(str.data()), m_size(str.size()) {}

StringView::StringView(const char *data, size_t size)
    : m_data(data), m_size(size) {}

StringView &StringView::operator=(const char *str) {
    if (str) {
        m_data = str;
        m_size = std::strlen(str);
    } else {
        m_data = nullptr;
        m_size = 0;
    }
    return *this;
}

StringView &StringView::operator=(const std::string &str) {
    m_data = str.data();
    m_size = str.size();
    return *this;
}

StringView &StringView::operator=(const StringView &other) = default;

const char *StringView::data() const { return m_data; }

size_t StringView::size() const { return m_size; }

bool StringView::empty() const { return m_size == 0; }

char &StringView::operator[](size_t pos) const {
    if (empty() && pos == 0) {
        static char null_terminator = '\0';
        return null_terminator;
    }
    return const_cast<char &>(m_data[pos]);
}

StringView StringView::substr(size_t pos, size_t end) const {
    if (pos > m_size) {
        return StringView(m_data + m_size, 0);
    }

    if (end == npos || end > m_size) {
        end = m_size;
    }

    if (end <= pos) {
        return StringView(m_data + pos, 0);
    }

    size_t actual_len = end - pos;
    return StringView(m_data + pos, actual_len);
}

size_t StringView::find(char ch, size_t pos) const {
    if (pos >= m_size) {
        return npos;
    }

    for (size_t i = pos; i < m_size; ++i) {
        if (m_data[i] == ch) {
            return i;
        }
    }

    return npos;
}

size_t StringView::find(const StringView &sv, size_t pos) const {
    if (sv.m_size == 0) {
        return pos <= m_size ? pos : npos;
    }

    if (pos + sv.m_size > m_size) {
        return npos;
    }

    for (size_t i = pos; i <= m_size - sv.m_size; ++i) {
        if (std::memcmp(m_data + i, sv.m_data, sv.m_size) == 0) {
            return i;
        }
    }

    return npos;
}

bool StringView::startsWith(char ch) const {
    return !empty() && m_data[0] == ch;
}

bool StringView::startsWith(const StringView &sv) const {
    if (sv.m_size > m_size) {
        return false;
    }

    return std::memcmp(m_data, sv.m_data, sv.m_size) == 0;
}

bool StringView::endsWith(char ch) const {
    return !empty() && m_data[m_size - 1] == ch;
}

bool StringView::endsWith(const StringView &sv) const {
    if (sv.m_size > m_size) {
        return false;
    }

    return std::memcmp(m_data + m_size - sv.m_size, sv.m_data, sv.m_size) == 0;
}

size_t StringView::findFirstOf(char ch, size_t pos) const {
    if (pos >= m_size) {
        return npos;
    }

    for (size_t i = pos; i < m_size; ++i) {
        if (m_data[i] == ch) {
            return i;
        }
    }

    return npos;
}

size_t StringView::findFirstOf(const StringView &sv, size_t pos) const {
    if (pos >= m_size) {
        return npos;
    }

    for (size_t i = pos; i < m_size; ++i) {
        for (size_t j = 0; j < sv.m_size; ++j) {
            if (m_data[i] == sv.m_data[j]) {
                return i;
            }
        }
    }

    return npos;
}

size_t StringView::findFirstNotOf(char ch, size_t pos) const {
    if (pos >= m_size) {
        return npos;
    }

    for (size_t i = pos; i < m_size; ++i) {
        if (m_data[i] != ch) {
            return i;
        }
    }

    return npos;
}

size_t StringView::findFirstNotOf(const StringView &sv, size_t pos) const {
    if (pos >= m_size) {
        return npos;
    }

    for (size_t i = pos; i < m_size; ++i) {
        bool found = false;
        for (size_t j = 0; j < sv.m_size; ++j) {
            if (m_data[i] == sv.m_data[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            return i;
        }
    }

    return npos;
}

void StringView::removePrefix(size_t n) {
    if (n >= m_size) {
        m_data = nullptr;
        m_size = 0;
    } else {
        m_data += n;
        m_size -= n;
    }
}
