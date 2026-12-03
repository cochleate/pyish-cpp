#pragma once

#include <stdexcept>
#include <string>

namespace pyish {

class BaseException : public std::runtime_error {
public:
    explicit BaseException(const std::string& msg = "");
};

class BaseExceptionGroup : public BaseException {
public:
    explicit BaseExceptionGroup(const std::string& msg = "");
};

class Exception : public BaseException {
public:
    explicit Exception(const std::string& msg = "");
};

class GeneratorExit : public BaseException {
public:
    explicit GeneratorExit(const std::string& msg = "");
};

class KeyboardInterrupt : public BaseException {
public:
    explicit KeyboardInterrupt(const std::string& msg = "");
};

class SystemExit : public BaseException {
public:
    explicit SystemExit(const std::string& msg = "");
};

class ExceptionGroup : public Exception {
public:
    explicit ExceptionGroup(const std::string& msg = "");
};

#define PYISH_EXCEPTION_CLASS(name, base) \
class name : public base { \
public: \
    explicit name(const std::string& msg = ""); \
};

PYISH_EXCEPTION_CLASS(ArithmeticError, Exception)
PYISH_EXCEPTION_CLASS(AssertionError, Exception)
PYISH_EXCEPTION_CLASS(AttributeError, Exception)
PYISH_EXCEPTION_CLASS(BufferError, Exception)
PYISH_EXCEPTION_CLASS(EOFError, Exception)
PYISH_EXCEPTION_CLASS(ImportError, Exception)
PYISH_EXCEPTION_CLASS(LookupError, Exception)
PYISH_EXCEPTION_CLASS(MemoryError, Exception)
PYISH_EXCEPTION_CLASS(NameError, Exception)
PYISH_EXCEPTION_CLASS(OSError, Exception)
PYISH_EXCEPTION_CLASS(ReferenceError, Exception)
PYISH_EXCEPTION_CLASS(RuntimeError, Exception)
PYISH_EXCEPTION_CLASS(StopAsyncIteration, Exception)
PYISH_EXCEPTION_CLASS(StopIteration, Exception)
PYISH_EXCEPTION_CLASS(SyntaxError, Exception)
PYISH_EXCEPTION_CLASS(SystemError, Exception)
PYISH_EXCEPTION_CLASS(TypeError, Exception)
PYISH_EXCEPTION_CLASS(ValueError, Exception)
PYISH_EXCEPTION_CLASS(Warning, Exception)

PYISH_EXCEPTION_CLASS(FloatingPointError, ArithmeticError)
PYISH_EXCEPTION_CLASS(OverflowError, ArithmeticError)
PYISH_EXCEPTION_CLASS(ZeroDivisionError, ArithmeticError)

PYISH_EXCEPTION_CLASS(ModuleNotFoundError, ImportError)

PYISH_EXCEPTION_CLASS(IndexError, LookupError)
PYISH_EXCEPTION_CLASS(KeyError, LookupError)

PYISH_EXCEPTION_CLASS(UnboundLocalError, NameError)

PYISH_EXCEPTION_CLASS(BlockingIOError, OSError)
PYISH_EXCEPTION_CLASS(ChildProcessError, OSError)
PYISH_EXCEPTION_CLASS(ConnectionError, OSError)
PYISH_EXCEPTION_CLASS(FileExistsError, OSError)
PYISH_EXCEPTION_CLASS(FileNotFoundError, OSError)
PYISH_EXCEPTION_CLASS(InterruptedError, OSError)
PYISH_EXCEPTION_CLASS(IsADirectoryError, OSError)
PYISH_EXCEPTION_CLASS(NotADirectoryError, OSError)
PYISH_EXCEPTION_CLASS(PermissionError, OSError)
PYISH_EXCEPTION_CLASS(ProcessLookupError, OSError)
PYISH_EXCEPTION_CLASS(TimeoutError, OSError)

PYISH_EXCEPTION_CLASS(BrokenPipeError, ConnectionError)
PYISH_EXCEPTION_CLASS(ConnectionAbortedError, ConnectionError)
PYISH_EXCEPTION_CLASS(ConnectionRefusedError, ConnectionError)
PYISH_EXCEPTION_CLASS(ConnectionResetError, ConnectionError)

PYISH_EXCEPTION_CLASS(NotImplementedError, RuntimeError)
PYISH_EXCEPTION_CLASS(RecursionError, RuntimeError)

PYISH_EXCEPTION_CLASS(IndentationError, SyntaxError)
PYISH_EXCEPTION_CLASS(TabError, IndentationError)

PYISH_EXCEPTION_CLASS(UnicodeError, ValueError)
PYISH_EXCEPTION_CLASS(UnicodeDecodeError, UnicodeError)
PYISH_EXCEPTION_CLASS(UnicodeEncodeError, UnicodeError)
PYISH_EXCEPTION_CLASS(UnicodeTranslateError, UnicodeError)

PYISH_EXCEPTION_CLASS(BytesWarning, Warning)
PYISH_EXCEPTION_CLASS(DeprecationWarning, Warning)
PYISH_EXCEPTION_CLASS(EncodingWarning, Warning)
PYISH_EXCEPTION_CLASS(FutureWarning, Warning)
PYISH_EXCEPTION_CLASS(ImportWarning, Warning)
PYISH_EXCEPTION_CLASS(PendingDeprecationWarning, Warning)
PYISH_EXCEPTION_CLASS(ResourceWarning, Warning)
PYISH_EXCEPTION_CLASS(RuntimeWarning, Warning)
PYISH_EXCEPTION_CLASS(SyntaxWarning, Warning)
PYISH_EXCEPTION_CLASS(UnicodeWarning, Warning)
PYISH_EXCEPTION_CLASS(UserWarning, Warning)

#undef PYISH_EXCEPTION_CLASS

using EnvironmentError = OSError;
using IOError = OSError;

} // namespace pyish

#include "pyish/exceptions.tpp"
