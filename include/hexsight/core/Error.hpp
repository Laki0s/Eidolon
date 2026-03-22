#pragma once

#include <string>

namespace hs::core {

enum class ErrorCode {
    InvalidArgument,
    FileNotFound,
    FileEmpty,
    IoError,
    InvalidFormat,
    UnsupportedFormat,
    InconsistentHeaders,
    OutOfRange
};

struct Error {
    ErrorCode code;
    std::string message;
};

inline std::string to_string(ErrorCode code) {
    switch (code) {
    case ErrorCode::InvalidArgument:
        return "invalid_argument";
    case ErrorCode::FileNotFound:
        return "file_not_found";
    case ErrorCode::FileEmpty:
        return "file_empty";
    case ErrorCode::IoError:
        return "io_error";
    case ErrorCode::InvalidFormat:
        return "invalid_format";
    case ErrorCode::UnsupportedFormat:
        return "unsupported_format";
    case ErrorCode::InconsistentHeaders:
        return "inconsistent_headers";
    case ErrorCode::OutOfRange:
        return "out_of_range";
    }

    return "unknown_error";
}

}  // namespace hs::core
