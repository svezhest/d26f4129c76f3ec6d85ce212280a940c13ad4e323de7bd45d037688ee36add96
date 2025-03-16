#include "expression.hpp"

void Context::setVar(std::string const &name, int64_t value) {
    variables[name] = value;
}

int64_t Context::getVar(std::string const &name) const {
    if (!varIsSet(name)) {
        throw std::runtime_error("Variable '" + name + "' is undefined");
    }
    return variables.at(name);
}

bool Context::varIsSet(std::string const &name) const {
    return variables.find(name) != variables.end();
}

Val::Val(int64_t value) : value(value) {}

void Val::print(std::ostream &out) const { out << value; }

int64_t Val::eval() const { return value; }

int64_t Val::eval(Context const &context) const { return value; }

Add::Add(Expression *left, Expression *right) : left(left), right(right) {}

void Add::print(std::ostream &out) const {
    out << '(';
    left->print(out);
    out << " + ";
    right->print(out);
    out << ')';
}

int64_t Add::eval() const { return left->eval() + right->eval(); }

int64_t Add::eval(Context const &context) const {
    return left->eval(context) + right->eval(context);
}

Add::~Add() {
    delete left;
    delete right;
}

Mul::Mul(Expression *left, Expression *right) : left(left), right(right) {}

void Mul::print(std::ostream &out) const {
    left->print(out);
    out << " * ";
    right->print(out);
}

int64_t Mul::eval() const { return left->eval() * right->eval(); }

int64_t Mul::eval(Context const &context) const {
    return left->eval(context) * right->eval(context);
}

Mul::~Mul() {
    delete left;
    delete right;
}

Var::Var(std::string const &name) : name(name) {}

void Var::print(std::ostream &out) const { out << name; }

int64_t Var::eval() const {
    throw std::runtime_error("You must provide context to evaluate variables");
}

int64_t Var::eval(Context const &context) const { return context.getVar(name); }

Expression *Val::simplified(Context const &context) const {
    return new Val(value);
}

template <typename Op, typename Func>
Expression *simplifyBinaryOperation(Expression *left, Expression *right,
                                    Context const &context, Func op_func) {
    Expression *left_simplified = left->simplified(context);
    Expression *right_simplified = right->simplified(context);

    if (dynamic_cast<Val const *>(left_simplified) &&
        dynamic_cast<Val const *>(right_simplified)) {
        int64_t result =
            op_func(left_simplified->eval(), right_simplified->eval());
        delete left_simplified;
        delete right_simplified;
        return new Val(result);
    }

    return new Op(left_simplified, right_simplified);
}

Expression *Add::simplified(Context const &context) const {
    return simplifyBinaryOperation<Add>(
        left, right, context, [](int64_t a, int64_t b) { return a + b; });
}

Expression *Mul::simplified(Context const &context) const {
    return simplifyBinaryOperation<Mul>(
        left, right, context, [](int64_t a, int64_t b) { return a * b; });
}

Expression *Var::simplified(Context const &context) const {
    if (context.varIsSet(name)) {
        return new Val(context.getVar(name));
    }
    return new Var(name);
}
