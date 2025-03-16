#pragma once

#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>

class Context {
  private:
    std::unordered_map<std::string, int64_t> variables;

  public:
    void setVar(std::string const &name, int64_t value);

    int64_t getVar(std::string const &name) const;

    bool varIsSet(std::string const &name) const;
};

class Expression {
  public:
    virtual ~Expression() = default;

    virtual void print(std::ostream &out) const = 0;
    virtual int64_t eval() const = 0;
    virtual int64_t eval(Context const &context) const = 0;
    virtual Expression *simplified(Context const &context) const = 0;

#ifdef WITH_MEM_CHECK
    static void *operator new(size_t size);
    static void operator delete(void *ptr) noexcept;
#endif
};

class Val : public Expression {
  private:
    int64_t value;

  public:
    explicit Val(int64_t value);

    void print(std::ostream &out) const override;
    int64_t eval() const override;
    int64_t eval(Context const &context) const override;
    Expression *simplified(Context const &context) const override;

    Val(const Val &) = delete;
    Val &operator=(const Val &) = delete;
    Val(Val &&) = delete;
    Val &operator=(Val &&) = delete;

#ifdef WITH_MEM_CHECK
    static void *operator new(size_t size);
    static void operator delete(void *ptr) noexcept;
#endif
};

class Add : public Expression {
  private:
    Expression *left;
    Expression *right;

  public:
    Add(Expression *left, Expression *right);

    void print(std::ostream &out) const override;
    int64_t eval() const override;
    int64_t eval(Context const &context) const override;
    Expression *simplified(Context const &context) const override;

    ~Add() override;

    Add(const Add &) = delete;
    Add &operator=(const Add &) = delete;
    Add(Add &&) = delete;
    Add &operator=(Add &&) = delete;

#ifdef WITH_MEM_CHECK
    static void *operator new(size_t size);
    static void operator delete(void *ptr) noexcept;
#endif
};

class Mul : public Expression {
  private:
    Expression *left;
    Expression *right;

  public:
    Mul(Expression *left, Expression *right);

    void print(std::ostream &out) const override;
    int64_t eval() const override;
    int64_t eval(Context const &context) const override;
    Expression *simplified(Context const &context) const override;

    ~Mul() override;

    Mul(const Mul &) = delete;
    Mul &operator=(const Mul &) = delete;
    Mul(Mul &&) = delete;
    Mul &operator=(Mul &&) = delete;

#ifdef WITH_MEM_CHECK
    static void *operator new(size_t size);
    static void operator delete(void *ptr) noexcept;
#endif
};

class Var : public Expression {
  private:
    std::string name;

  public:
    explicit Var(std::string const &name);

    void print(std::ostream &out) const override;
    int64_t eval() const override;
    int64_t eval(Context const &context) const override;
    Expression *simplified(Context const &context) const override;

    Var(const Var &) = delete;
    Var &operator=(const Var &) = delete;
    Var(Var &&) = delete;
    Var &operator=(Var &&) = delete;

#ifdef WITH_MEM_CHECK
    static void *operator new(size_t size);
    static void operator delete(void *ptr) noexcept;
#endif
};
