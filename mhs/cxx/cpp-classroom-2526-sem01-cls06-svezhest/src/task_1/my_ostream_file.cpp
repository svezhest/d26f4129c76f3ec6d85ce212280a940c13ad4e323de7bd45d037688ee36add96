#include "my_ostream_file.hpp"
#include <fstream>

namespace cls_06 {

my_ostream_file::my_ostream_file(const char *filename) : filename_(filename) {
    file_stream_.open(filename_, std::ios::app);
}

my_ostream_file::my_ostream_file(const std::string &filename)
    : filename_(filename) {
    file_stream_.open(filename_, std::ios::app);
}

my_ostream &my_ostream_file::operator<<(int value) {
    file_stream_ << value << std::flush;
    return *this;
}

my_ostream &my_ostream_file::operator<<(double value) {
    file_stream_ << value << std::flush;
    return *this;
}

my_ostream &my_ostream_file::operator<<(const std::string &value) {
    file_stream_ << value << std::flush;
    return *this;
}

my_ostream &my_ostream_file::operator<<(const char *value) {
    file_stream_ << value << std::flush;
    return *this;
}

my_ostream *my_ostream_file::clone() const {
    return new my_ostream_file(filename_);
}

} // namespace cls_06
