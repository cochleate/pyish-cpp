#pragma once

#include "pyish/exceptions.h"

namespace pyish {

inline BaseException::BaseException(const std::string& msg)
    : std::runtime_error(msg.empty() ? "BaseException" : msg) {}

inline BaseExceptionGroup::BaseExceptionGroup(const std::string& msg)
    : BaseException(msg.empty() ? "BaseExceptionGroup" : msg) {}

inline Exception::Exception(const std::string& msg)
    : BaseException(msg.empty() ? "Exception" : msg) {}

inline GeneratorExit::GeneratorExit(const std::string& msg)
    : BaseException(msg.empty() ? "GeneratorExit" : msg) {}

inline KeyboardInterrupt::KeyboardInterrupt(const std::string& msg)
    : BaseException(msg.empty() ? "KeyboardInterrupt" : msg) {}

inline SystemExit::SystemExit(const std::string& msg)
    : BaseException(msg.empty() ? "SystemExit" : msg) {}

inline ExceptionGroup::ExceptionGroup(const std::string& msg)
    : Exception(msg.empty() ? "ExceptionGroup" : msg) {}

#define PYISH_EXCEPTION_IMPL(name, base) \
inline name::name(const std::string& msg) \
    : base(msg.empty() ? #name : msg) {}

PYISH_EXCEPTION_IMPL(ArithmeticError, Exception)
PYISH_EXCEPTION_IMPL(AssertionError, Exception)
PYISH_EXCEPTION_IMPL(AttributeError, Exception)
PYISH_EXCEPTION_IMPL(BufferError, Exception)
PYISH_EXCEPTION_IMPL(EOFError, Exception)
PYISH_EXCEPTION_IMPL(ImportError, Exception)
PYISH_EXCEPTION_IMPL(LookupError, Exception)
PYISH_EXCEPTION_IMPL(MemoryError, Exception)
PYISH_EXCEPTION_IMPL(NameError, Exception)
PYISH_EXCEPTION_IMPL(OSError, Exception)
PYISH_EXCEPTION_IMPL(ReferenceError, Exception)
PYISH_EXCEPTION_IMPL(RuntimeError, Exception)
PYISH_EXCEPTION_IMPL(StopAsyncIteration, Exception)
PYISH_EXCEPTION_IMPL(StopIteration, Exception)
PYISH_EXCEPTION_IMPL(SyntaxError, Exception)
PYISH_EXCEPTION_IMPL(SystemError, Exception)
PYISH_EXCEPTION_IMPL(TypeError, Exception)
PYISH_EXCEPTION_IMPL(ValueError, Exception)
PYISH_EXCEPTION_IMPL(Warning, Exception)

PYISH_EXCEPTION_IMPL(FloatingPointError, ArithmeticError)
PYISH_EXCEPTION_IMPL(OverflowError, ArithmeticError)
PYISH_EXCEPTION_IMPL(ZeroDivisionError, ArithmeticError)

PYISH_EXCEPTION_IMPL(ModuleNotFoundError, ImportError)

PYISH_EXCEPTION_IMPL(IndexError, LookupError)
PYISH_EXCEPTION_IMPL(KeyError, LookupError)

PYISH_EXCEPTION_IMPL(UnboundLocalError, NameError)

PYISH_EXCEPTION_IMPL(BlockingIOError, OSError)
PYISH_EXCEPTION_IMPL(ChildProcessError, OSError)
PYISH_EXCEPTION_IMPL(ConnectionError, OSError)
PYISH_EXCEPTION_IMPL(FileExistsError, OSError)
PYISH_EXCEPTION_IMPL(FileNotFoundError, OSError)
PYISH_EXCEPTION_IMPL(InterruptedError, OSError)
PYISH_EXCEPTION_IMPL(IsADirectoryError, OSError)
PYISH_EXCEPTION_IMPL(NotADirectoryError, OSError)
PYISH_EXCEPTION_IMPL(PermissionError, OSError)
PYISH_EXCEPTION_IMPL(ProcessLookupError, OSError)
PYISH_EXCEPTION_IMPL(TimeoutError, OSError)

PYISH_EXCEPTION_IMPL(BrokenPipeError, ConnectionError)
PYISH_EXCEPTION_IMPL(ConnectionAbortedError, ConnectionError)
PYISH_EXCEPTION_IMPL(ConnectionRefusedError, ConnectionError)
PYISH_EXCEPTION_IMPL(ConnectionResetError, ConnectionError)

PYISH_EXCEPTION_IMPL(NotImplementedError, RuntimeError)
PYISH_EXCEPTION_IMPL(RecursionError, RuntimeError)

PYISH_EXCEPTION_IMPL(IndentationError, SyntaxError)
PYISH_EXCEPTION_IMPL(TabError, IndentationError)

PYISH_EXCEPTION_IMPL(UnicodeError, ValueError)
PYISH_EXCEPTION_IMPL(UnicodeDecodeError, UnicodeError)
PYISH_EXCEPTION_IMPL(UnicodeEncodeError, UnicodeError)
PYISH_EXCEPTION_IMPL(UnicodeTranslateError, UnicodeError)

PYISH_EXCEPTION_IMPL(BytesWarning, Warning)
PYISH_EXCEPTION_IMPL(DeprecationWarning, Warning)
PYISH_EXCEPTION_IMPL(EncodingWarning, Warning)
PYISH_EXCEPTION_IMPL(FutureWarning, Warning)
PYISH_EXCEPTION_IMPL(ImportWarning, Warning)
PYISH_EXCEPTION_IMPL(PendingDeprecationWarning, Warning)
PYISH_EXCEPTION_IMPL(ResourceWarning, Warning)
PYISH_EXCEPTION_IMPL(RuntimeWarning, Warning)
PYISH_EXCEPTION_IMPL(SyntaxWarning, Warning)
PYISH_EXCEPTION_IMPL(UnicodeWarning, Warning)
PYISH_EXCEPTION_IMPL(UserWarning, Warning)

#undef PYISH_EXCEPTION_IMPL

} // namespace pyish
