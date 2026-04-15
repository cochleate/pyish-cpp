#pragma once

#include <stdexcept>
#include <string>

namespace pycpp {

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

#define PYCPP_EXCEPTION_CLASS(name, base) \
class name : public base { \
public: \
    explicit name(const std::string& msg = ""); \
};

PYCPP_EXCEPTION_CLASS(ArithmeticError, Exception)
PYCPP_EXCEPTION_CLASS(AssertionError, Exception)
PYCPP_EXCEPTION_CLASS(AttributeError, Exception)
PYCPP_EXCEPTION_CLASS(BufferError, Exception)
PYCPP_EXCEPTION_CLASS(EOFError, Exception)
PYCPP_EXCEPTION_CLASS(ImportError, Exception)
PYCPP_EXCEPTION_CLASS(LookupError, Exception)
PYCPP_EXCEPTION_CLASS(MemoryError, Exception)
PYCPP_EXCEPTION_CLASS(NameError, Exception)
PYCPP_EXCEPTION_CLASS(OSError, Exception)
PYCPP_EXCEPTION_CLASS(ReferenceError, Exception)
PYCPP_EXCEPTION_CLASS(RuntimeError, Exception)
PYCPP_EXCEPTION_CLASS(StopAsyncIteration, Exception)
PYCPP_EXCEPTION_CLASS(StopIteration, Exception)
PYCPP_EXCEPTION_CLASS(SyntaxError, Exception)
PYCPP_EXCEPTION_CLASS(SystemError, Exception)
PYCPP_EXCEPTION_CLASS(TypeError, Exception)
PYCPP_EXCEPTION_CLASS(ValueError, Exception)
PYCPP_EXCEPTION_CLASS(Warning, Exception)

PYCPP_EXCEPTION_CLASS(FloatingPointError, ArithmeticError)
PYCPP_EXCEPTION_CLASS(OverflowError, ArithmeticError)
PYCPP_EXCEPTION_CLASS(ZeroDivisionError, ArithmeticError)

PYCPP_EXCEPTION_CLASS(ModuleNotFoundError, ImportError)

PYCPP_EXCEPTION_CLASS(IndexError, LookupError)
PYCPP_EXCEPTION_CLASS(KeyError, LookupError)

PYCPP_EXCEPTION_CLASS(UnboundLocalError, NameError)

PYCPP_EXCEPTION_CLASS(BlockingIOError, OSError)
PYCPP_EXCEPTION_CLASS(ChildProcessError, OSError)
PYCPP_EXCEPTION_CLASS(ConnectionError, OSError)
PYCPP_EXCEPTION_CLASS(FileExistsError, OSError)
PYCPP_EXCEPTION_CLASS(FileNotFoundError, OSError)
PYCPP_EXCEPTION_CLASS(InterruptedError, OSError)
PYCPP_EXCEPTION_CLASS(IsADirectoryError, OSError)
PYCPP_EXCEPTION_CLASS(NotADirectoryError, OSError)
PYCPP_EXCEPTION_CLASS(PermissionError, OSError)
PYCPP_EXCEPTION_CLASS(ProcessLookupError, OSError)
PYCPP_EXCEPTION_CLASS(TimeoutError, OSError)

PYCPP_EXCEPTION_CLASS(BrokenPipeError, ConnectionError)
PYCPP_EXCEPTION_CLASS(ConnectionAbortedError, ConnectionError)
PYCPP_EXCEPTION_CLASS(ConnectionRefusedError, ConnectionError)
PYCPP_EXCEPTION_CLASS(ConnectionResetError, ConnectionError)

PYCPP_EXCEPTION_CLASS(NotImplementedError, RuntimeError)
PYCPP_EXCEPTION_CLASS(RecursionError, RuntimeError)

PYCPP_EXCEPTION_CLASS(IndentationError, SyntaxError)
PYCPP_EXCEPTION_CLASS(TabError, IndentationError)

PYCPP_EXCEPTION_CLASS(UnicodeError, ValueError)
PYCPP_EXCEPTION_CLASS(UnicodeDecodeError, UnicodeError)
PYCPP_EXCEPTION_CLASS(UnicodeEncodeError, UnicodeError)
PYCPP_EXCEPTION_CLASS(UnicodeTranslateError, UnicodeError)

PYCPP_EXCEPTION_CLASS(BytesWarning, Warning)
PYCPP_EXCEPTION_CLASS(DeprecationWarning, Warning)
PYCPP_EXCEPTION_CLASS(EncodingWarning, Warning)
PYCPP_EXCEPTION_CLASS(FutureWarning, Warning)
PYCPP_EXCEPTION_CLASS(ImportWarning, Warning)
PYCPP_EXCEPTION_CLASS(PendingDeprecationWarning, Warning)
PYCPP_EXCEPTION_CLASS(ResourceWarning, Warning)
PYCPP_EXCEPTION_CLASS(RuntimeWarning, Warning)
PYCPP_EXCEPTION_CLASS(SyntaxWarning, Warning)
PYCPP_EXCEPTION_CLASS(UnicodeWarning, Warning)
PYCPP_EXCEPTION_CLASS(UserWarning, Warning)

#undef PYCPP_EXCEPTION_CLASS

using EnvironmentError = OSError;
using IOError = OSError;

} // namespace pycpp

#include "pycpp/exceptions.tpp"
