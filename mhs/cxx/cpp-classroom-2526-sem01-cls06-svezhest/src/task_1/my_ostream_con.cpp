#include "my_ostream_con.hpp"
#include <iostream>

namespace cls_06 {

my_ostream &my_ostream_con::operator<<(int value) {
    std::cout << value;
    return *this;
}

my_ostream &my_ostream_con::operator<<(double value) {
    std::cout << value;
    return *this;
}

my_ostream &my_ostream_con::operator<<(const std::string &value) {
    std::cout << value;
    return *this;
}

my_ostream &my_ostream_con::operator<<(const char *value) {
    std::cout << value;
    return *this;
}

my_ostream *my_ostream_con::clone() const { return new my_ostream_con(*this); }

} // namespace cls_06
