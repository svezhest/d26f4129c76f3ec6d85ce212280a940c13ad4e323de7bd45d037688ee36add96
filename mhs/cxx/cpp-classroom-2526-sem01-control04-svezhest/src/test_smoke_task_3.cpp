#include "solution.hpp"
#include "solution.hpp"

#include <sstream>

#include "simple_test.h"

using control_04::FullLogger;
using control_04::Observable;


class ComplexButton : public Observable<std::string, int, std::string> {
public:
    void click(const std::string& s1, int i, const std::string& s2) { notify(s1, i, s2); }
};


TEST(full_log, basic) {
    std::stringstream ss;

    FullLogger<std::string, int, std::string> logger(ss);
    ComplexButton button;
    button.addSubscriber(&logger);

    button.click("Hello", 42, "Bye");
    EXPECT_EQ(ss.str(), "Hello$$$42$$$Bye\n");
}


TESTING_MAIN()
