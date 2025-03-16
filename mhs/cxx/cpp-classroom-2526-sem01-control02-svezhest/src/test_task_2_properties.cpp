#include "expression.hpp"
#include "expression.hpp"

#include <type_traits>
#include <string>


static_assert(std::is_constructible_v<Var, std::string>);
static_assert(!std::is_convertible_v<std::string, Var>);

int main() {
    return 0;
}
