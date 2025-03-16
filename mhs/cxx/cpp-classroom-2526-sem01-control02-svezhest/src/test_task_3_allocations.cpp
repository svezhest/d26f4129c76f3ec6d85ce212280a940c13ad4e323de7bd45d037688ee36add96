#include "expression.hpp"
#include "expression.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>

#include "custom_new_delete.hpp"
#include "simple_test.h"

using std::stringstream;
using std::string;

void assertWithThrow(bool condition, string const& msg) {
    if (!condition) {
        throw std::runtime_error(msg);
    }
}

string printToString(const Expression* e) {
    stringstream ss;
    e->print(ss);
    return ss.str();
}

string makeSimplifiedWithCtxString(const string& expressionRepr, const string& ctxRepr) {
    stringstream ss{};
    ss << "simplified(<ctx>) mismatch with ctx=" << ctxRepr << ", expr=" << expressionRepr;
    return ss.str();
}

string makeSimplifiedWithCtxString(const Expression* expression, const string& ctxRepr) {
    return makeSimplifiedWithCtxString("print()=" + printToString(expression), ctxRepr);
}

TEST(task_3, count_allocations) {
    {
        Expression* sum = new Add(
            new Val(10),
            new Add(
                new Val(20),
                new Var("x")
            )
        );

        Context ctx;
        ctx.setVar("x", 2);

        MethodsCounterHolder h;
        Expression* simplified = sum->simplified(ctx);
        // все выражение сворачивается до значений, ничего промежуточного не создается
        EXPECT_EQ(5UL, GetRegisteredNewCalls<Val>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Var>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Add>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Mul>());

        delete sum;
        delete simplified;

    }

    {
        Expression* sum = new Add(
            new Val(10),
            new Add(
                new Val(20),
                new Var("x")
            )
        );

        MethodsCounterHolder h;
        Expression* simplified = sum->simplified({});
        // ровно по исходному числу склонированных сущностей, больше — избыточно
        EXPECT_EQ(2UL, GetRegisteredNewCalls<Val>());
        EXPECT_EQ(1UL, GetRegisteredNewCalls<Var>());
        EXPECT_EQ(2UL, GetRegisteredNewCalls<Add>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Mul>());

        delete sum;
        delete simplified;
    }

    {
        Expression* sum = new Add(
            new Var("y"),
            new Add(
                new Val(20),
                new Var("x")
            )
        );

        Context ctx;
        ctx.setVar("x", 2);

        MethodsCounterHolder h;
        Expression* simplified = sum->simplified(ctx);
        // эффективно сворачивается правая ветка выражения
        EXPECT_EQ(3UL, GetRegisteredNewCalls<Val>());
        EXPECT_EQ(1UL, GetRegisteredNewCalls<Var>());
        EXPECT_EQ(1UL, GetRegisteredNewCalls<Add>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Mul>());

        delete sum;
        delete simplified;
    }

    {
        Expression* mul = new Mul(
            new Var("y"),
            new Mul(
                new Val(20),
                new Var("x")
            )
        );

        Context ctx;
        ctx.setVar("x", 2);

        MethodsCounterHolder h;
        Expression* simplified = mul->simplified(ctx);
        // эффективно сворачивается левая ветка выражения
        EXPECT_EQ(3UL, GetRegisteredNewCalls<Val>());
        EXPECT_EQ(1UL, GetRegisteredNewCalls<Var>());
        EXPECT_EQ(0UL, GetRegisteredNewCalls<Add>());
        EXPECT_EQ(1UL, GetRegisteredNewCalls<Mul>());

        delete mul;
        delete simplified;
    }
}

TESTING_MAIN()
