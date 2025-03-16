#include "solution.hpp"
#include "solution.hpp"

#include <sstream>
#include <type_traits>

#include "simple_test.h"

using control_04::SimpleLogger;
using control_04::Observable;


static_assert(!std::is_convertible_v<decltype((std::cout)), SimpleLogger<std::string>>);
static_assert(std::is_constructible_v<SimpleLogger<std::string>, decltype((std::cout))>);


class StringButton : public Observable<std::string> {
public:
    void click(const std::string& message) { notify(message); }  // Генерация события при нажатии с параметрами
};


class StringPlusButton : public Observable<std::string, std::vector<int>> {
public:
    void click(const std::string& message, const std::vector<int>& data) { notify(message, data); }
};


class DummyLoggable {};

std::ostream& operator<<(std::ostream& os, const DummyLoggable&) {
    return os << "DummyLoggable";
}

TEST(logger, basic_subscriber) {
    std::stringstream ss;

    SimpleLogger<std::string> logger(ss);
    StringButton button;
    button.addSubscriber(&logger);

    button.click("Hello");
    EXPECT_EQ(ss.str(), "Hello\n");

    button.click("More");
    EXPECT_EQ(ss.str(), "Hello\nMore\n");
}

TEST(logger, remove_subscriber) {
    std::stringstream ss;

    SimpleLogger<std::string> logger(ss);
    StringButton button;
    button.addSubscriber(&logger);

    button.click("Hello");
    EXPECT_EQ(ss.str(), "Hello\n");
    button.removeSubscriber(&logger);

    button.click("More");
    EXPECT_EQ(ss.str(), "Hello\n");
}


TEST(logger, multiple_loggers) {
    std::stringstream ss1;
    SimpleLogger<std::string> logger1(ss1);

    std::stringstream ss2;
    SimpleLogger<std::string> logger2(ss2);

    StringButton button;
    button.addSubscriber(&logger1);

    button.click("Hello");
    EXPECT_EQ(ss1.str(), "Hello\n");

    button.addSubscriber(&logger2);
    button.click("More");
    EXPECT_EQ(ss1.str(), "Hello\nMore\n");
    EXPECT_EQ(ss2.str(), "More\n");
}


TEST(logger, custom_loggable) {
    std::stringstream ss;
    SimpleLogger<DummyLoggable> logger(ss);

    Observable<DummyLoggable> button;
    button.addSubscriber(&logger);

    button.notify(DummyLoggable{});
    EXPECT_EQ(ss.str(), "DummyLoggable\n");
}

TEST(logger, simple_log_only_first_element) {
    std::stringstream ss;

    SimpleLogger<std::string, std::vector<int>> logger(ss);
    StringPlusButton button;
    button.addSubscriber(&logger);

    button.click("Hello", {});
    EXPECT_EQ(ss.str(), "Hello\n");

    button.click("More", {1, 2, 3});
    EXPECT_EQ(ss.str(), "Hello\nMore\n");
}

TESTING_MAIN()
