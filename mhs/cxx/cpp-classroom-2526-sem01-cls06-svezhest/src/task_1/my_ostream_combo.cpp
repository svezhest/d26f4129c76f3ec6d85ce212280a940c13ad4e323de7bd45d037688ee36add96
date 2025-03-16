#include "my_ostream_combo.hpp"

namespace cls_06 {

my_ostream_combo::my_ostream_combo(my_ostream *stream1, my_ostream *stream2)
    : stream1_(stream1), stream2_(stream2) {}

my_ostream_combo::~my_ostream_combo() {
    delete stream1_;
    delete stream2_;
}

my_ostream_combo::my_ostream_combo(const my_ostream_combo &other)
    : stream1_(other.stream1_ ? other.stream1_->clone() : nullptr),
      stream2_(other.stream2_ ? other.stream2_->clone() : nullptr) {}

my_ostream_combo &my_ostream_combo::operator=(const my_ostream_combo &other) {
    if (this != &other) {
        delete stream1_;
        delete stream2_;
        stream1_ = other.stream1_ ? other.stream1_->clone() : nullptr;
        stream2_ = other.stream2_ ? other.stream2_->clone() : nullptr;
    }
    return *this;
}

my_ostream &my_ostream_combo::operator<<(int value) {
    if (stream1_) {
        *stream1_ << value;
    }
    if (stream2_) {
        *stream2_ << value;
    }
    return *this;
}

my_ostream &my_ostream_combo::operator<<(double value) {
    if (stream1_) {
        *stream1_ << value;
    }
    if (stream2_) {
        *stream2_ << value;
    }
    return *this;
}

my_ostream &my_ostream_combo::operator<<(const std::string &value) {
    if (stream1_) {
        *stream1_ << value;
    }
    if (stream2_) {
        *stream2_ << value;
    }
    return *this;
}

my_ostream &my_ostream_combo::operator<<(const char *value) {
    if (stream1_) {
        *stream1_ << value;
    }
    if (stream2_) {
        *stream2_ << value;
    }
    return *this;
}

my_ostream *my_ostream_combo::clone() const {
    return new my_ostream_combo(*this);
}

} // namespace cls_06