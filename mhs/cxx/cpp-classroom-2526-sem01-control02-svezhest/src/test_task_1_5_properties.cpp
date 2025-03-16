#include "expression.hpp"
#include "expression.hpp"

#include <type_traits>


static_assert(!std::is_copy_constructible_v<Mul>);
static_assert(!std::is_copy_assignable_v<Mul>);
static_assert(!std::is_copy_constructible_v<Add>);
static_assert(!std::is_copy_assignable_v<Add>);


int main() {
    return 0;
}
