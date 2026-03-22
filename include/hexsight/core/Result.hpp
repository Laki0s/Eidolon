#pragma once

#include <optional>
#include <stdexcept>
#include <utility>

#include "hexsight/core/Error.hpp"

namespace hs::core {

template <typename T>
class Result {
  public:
    static Result success(T value) {
        return Result(std::move(value));
    }

    static Result failure(Error error) {
        return Result(std::move(error));
    }

    [[nodiscard]] bool has_value() const {
        return value_.has_value();
    }

    [[nodiscard]] explicit operator bool() const {
        return has_value();
    }

    [[nodiscard]] T& value() {
        if (!value_) {
            throw std::logic_error("attempted to access an empty Result value");
        }

        return *value_;
    }

    [[nodiscard]] const T& value() const {
        if (!value_) {
            throw std::logic_error("attempted to access an empty Result value");
        }

        return *value_;
    }

    [[nodiscard]] const Error& error() const {
        if (!error_) {
            throw std::logic_error("attempted to access an empty Result error");
        }

        return *error_;
    }

  private:
    explicit Result(T value) : value_(std::move(value)) {}
    explicit Result(Error error) : error_(std::move(error)) {}

    std::optional<T> value_;
    std::optional<Error> error_;
};

}  // namespace hs::core
