#pragma once
#include "my_ostream.hpp"

namespace cls_06 {

class my_ostream_combo : public my_ostream {
  public:
    my_ostream_combo(my_ostream *stream1, my_ostream *stream2);

    ~my_ostream_combo();

    my_ostream_combo(const my_ostream_combo &other);
    my_ostream_combo &operator=(const my_ostream_combo &other);

    my_ostream &operator<<(int value) override;
    my_ostream &operator<<(double value) override;
    my_ostream &operator<<(const std::string &value) override;
    my_ostream &operator<<(const char *value) override;

    my_ostream *clone() const override;

  private:
    my_ostream *stream1_;
    my_ostream *stream2_;
};

} // namespace cls_06
