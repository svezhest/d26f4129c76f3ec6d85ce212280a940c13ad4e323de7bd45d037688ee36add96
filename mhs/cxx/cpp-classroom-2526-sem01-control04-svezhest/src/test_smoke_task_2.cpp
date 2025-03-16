#include "solution.hpp"
#include "solution.hpp"

#include <sstream>

#include "simple_test.h"

using control_04::IdTaggedLogger;
using control_04::Observable;
using control_04::resetIds;


class StringButton : public Observable<std::string> {
public:
    void click(const std::string& message) { notify(message); }
};

class IntButton : public Observable<int> {
public:
    void click(int value) { notify(value); }
};

TEST(event_ids, basic) {
    resetIds();

    std::stringstream ss;
    IdTaggedLogger<std::string> logger(ss);
    StringButton button;
    button.addSubscriber(&logger);

    button.click("Hello");
    EXPECT_EQ(ss.str(), "1$$$Hello\n");

    button.click("More");
    EXPECT_EQ(ss.str(), "1$$$Hello\n2$$$More\n");
}

TEST(event_ids, multiple_observers) {
    resetIds();

    std::stringstream ss1;
    IdTaggedLogger<std::string> logger1(ss1);
    StringButton button1;
    button1.addSubscriber(&logger1);

    std::stringstream ss2;
    IdTaggedLogger<std::string> logger2(ss2);
    StringButton button2;
    button2.addSubscriber(&logger2);

    button1.click("Hello");
    EXPECT_EQ(ss1.str(), "1$$$Hello\n");
    EXPECT_EQ(ss2.str(), "");

    button2.click("Qq");
    EXPECT_EQ(ss1.str(), "1$$$Hello\n");
    EXPECT_EQ(ss2.str(), "2$$$Qq\n");
}

TEST(event_ids, mismatched_observers) {
    resetIds();

    std::stringstream ss1;
    IdTaggedLogger<std::string> slogger(ss1);
    StringButton sbutton;
    sbutton.addSubscriber(&slogger);

    std::stringstream ss2;
    IdTaggedLogger<int> ilogger(ss2);
    IntButton ibutton;
    ibutton.addSubscriber(&ilogger);

    sbutton.click("Hello");
    EXPECT_EQ(ss1.str(), "1$$$Hello\n");
    EXPECT_EQ(ss2.str(), "");

    ibutton.click(42);
    EXPECT_EQ(ss1.str(), "1$$$Hello\n");
    EXPECT_EQ(ss2.str(), "2$$$42\n");
}


TESTING_MAIN()
