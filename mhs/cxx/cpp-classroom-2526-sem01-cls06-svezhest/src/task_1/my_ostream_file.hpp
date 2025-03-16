#pragma once
#include "my_ostream.hpp"
#include <fstream>
#include <string>

namespace cls_06 {

class my_ostream_file : public my_ostream {
  public:
    explicit my_ostream_file(const char *filename);
    explicit my_ostream_file(const std::string &filename);

    my_ostream_file(const my_ostream_file &) = delete;
    my_ostream_file &operator=(const my_ostream_file &) = delete;

    ~my_ostream_file() = default;

    my_ostream &operator<<(int value) override;
    my_ostream &operator<<(double value) override;
    my_ostream &operator<<(const std::string &value) override;
    my_ostream &operator<<(const char *value) override;

    my_ostream *clone() const override;

  private:
    std::string filename_;
    std::ofstream file_stream_;
};

} // namespace cls_06
