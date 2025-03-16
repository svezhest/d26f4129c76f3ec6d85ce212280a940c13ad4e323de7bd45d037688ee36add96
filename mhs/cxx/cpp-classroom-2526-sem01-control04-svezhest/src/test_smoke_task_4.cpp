#include "solution.hpp"
#include "solution.hpp"

#include <sstream>

#include "simple_test.h"


using control_04::TskvLogger;
using control_04::Observable;


class ComplexButton : public Observable<std::string, int, std::string> {
public: 
    using Base = Observable<std::string, int, std::string>;
public:
    ComplexButton(): Base(Base::KeysSetType{"message", "count", "details"}) {}
    void click(const std::string& s1, int i, const std::string& s2) { notify(s1, i, s2); }
};


TEST(tskv_log, basic) {
    std::stringstream ss;

    TskvLogger<std::string, int, std::string> logger(ss);
    ComplexButton button;
    button.addSubscriber(&logger);

    button.click("Hello", 42, "Bye");
    EXPECT_EQ(ss.str(), "message=Hello\tcount=42\tdetails=Bye\n");
}


TESTING_MAIN()
