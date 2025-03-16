#include "expression.hpp"
#include "expression.hpp"

#include <type_traits>


static_assert(std::is_abstract_v<Expression>);
static_assert(std::is_constructible_v<Val, int64_t>);
static_assert(!std::is_convertible_v<int64_t, Val>);

int main() {
    return 0;
}
