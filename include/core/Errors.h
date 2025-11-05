#ifndef ERRORS_H
#define ERRORS_H

#include <stdexcept>

struct ShellError : std::runtime_error { using runtime_error::runtime_error; };
struct SyntaxError : ShellError { using ShellError::ShellError; };
struct SemanticError : ShellError { using ShellError::ShellError; };
struct RuntimeErr : ShellError { using ShellError::ShellError; };

#endif // ERRORS_H
