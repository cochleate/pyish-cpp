#pragma once

#include "pycpp/exceptions.h"

namespace pycpp {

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

#define PYCPP_EXCEPTION_IMPL(name, base) \
inline name::name(const std::string& msg) \
    : base(msg.empty() ? #name : msg) {}

PYCPP_EXCEPTION_IMPL(ArithmeticError, Exception)
PYCPP_EXCEPTION_IMPL(AssertionError, Exception)
PYCPP_EXCEPTION_IMPL(AttributeError, Exception)
PYCPP_EXCEPTION_IMPL(BufferError, Exception)
PYCPP_EXCEPTION_IMPL(EOFError, Exception)
PYCPP_EXCEPTION_IMPL(ImportError, Exception)
PYCPP_EXCEPTION_IMPL(LookupError, Exception)
PYCPP_EXCEPTION_IMPL(MemoryError, Exception)
PYCPP_EXCEPTION_IMPL(NameError, Exception)
PYCPP_EXCEPTION_IMPL(OSError, Exception)
PYCPP_EXCEPTION_IMPL(ReferenceError, Exception)
PYCPP_EXCEPTION_IMPL(RuntimeError, Exception)
PYCPP_EXCEPTION_IMPL(StopAsyncIteration, Exception)
PYCPP_EXCEPTION_IMPL(StopIteration, Exception)
PYCPP_EXCEPTION_IMPL(SyntaxError, Exception)
PYCPP_EXCEPTION_IMPL(SystemError, Exception)
PYCPP_EXCEPTION_IMPL(TypeError, Exception)
PYCPP_EXCEPTION_IMPL(ValueError, Exception)
PYCPP_EXCEPTION_IMPL(Warning, Exception)

PYCPP_EXCEPTION_IMPL(FloatingPointError, ArithmeticError)
PYCPP_EXCEPTION_IMPL(OverflowError, ArithmeticError)
PYCPP_EXCEPTION_IMPL(ZeroDivisionError, ArithmeticError)

PYCPP_EXCEPTION_IMPL(ModuleNotFoundError, ImportError)

PYCPP_EXCEPTION_IMPL(IndexError, LookupError)
PYCPP_EXCEPTION_IMPL(KeyError, LookupError)

PYCPP_EXCEPTION_IMPL(UnboundLocalError, NameError)

PYCPP_EXCEPTION_IMPL(BlockingIOError, OSError)
PYCPP_EXCEPTION_IMPL(ChildProcessError, OSError)
PYCPP_EXCEPTION_IMPL(ConnectionError, OSError)
PYCPP_EXCEPTION_IMPL(FileExistsError, OSError)
PYCPP_EXCEPTION_IMPL(FileNotFoundError, OSError)
PYCPP_EXCEPTION_IMPL(InterruptedError, OSError)
PYCPP_EXCEPTION_IMPL(IsADirectoryError, OSError)
PYCPP_EXCEPTION_IMPL(NotADirectoryError, OSError)
PYCPP_EXCEPTION_IMPL(PermissionError, OSError)
PYCPP_EXCEPTION_IMPL(ProcessLookupError, OSError)
PYCPP_EXCEPTION_IMPL(TimeoutError, OSError)

PYCPP_EXCEPTION_IMPL(BrokenPipeError, ConnectionError)
PYCPP_EXCEPTION_IMPL(ConnectionAbortedError, ConnectionError)
PYCPP_EXCEPTION_IMPL(ConnectionRefusedError, ConnectionError)
PYCPP_EXCEPTION_IMPL(ConnectionResetError, ConnectionError)

PYCPP_EXCEPTION_IMPL(NotImplementedError, RuntimeError)
PYCPP_EXCEPTION_IMPL(RecursionError, RuntimeError)

PYCPP_EXCEPTION_IMPL(IndentationError, SyntaxError)
PYCPP_EXCEPTION_IMPL(TabError, IndentationError)

PYCPP_EXCEPTION_IMPL(UnicodeError, ValueError)
PYCPP_EXCEPTION_IMPL(UnicodeDecodeError, UnicodeError)
PYCPP_EXCEPTION_IMPL(UnicodeEncodeError, UnicodeError)
PYCPP_EXCEPTION_IMPL(UnicodeTranslateError, UnicodeError)

PYCPP_EXCEPTION_IMPL(BytesWarning, Warning)
PYCPP_EXCEPTION_IMPL(DeprecationWarning, Warning)
PYCPP_EXCEPTION_IMPL(EncodingWarning, Warning)
PYCPP_EXCEPTION_IMPL(FutureWarning, Warning)
PYCPP_EXCEPTION_IMPL(ImportWarning, Warning)
PYCPP_EXCEPTION_IMPL(PendingDeprecationWarning, Warning)
PYCPP_EXCEPTION_IMPL(ResourceWarning, Warning)
PYCPP_EXCEPTION_IMPL(RuntimeWarning, Warning)
PYCPP_EXCEPTION_IMPL(SyntaxWarning, Warning)
PYCPP_EXCEPTION_IMPL(UnicodeWarning, Warning)
PYCPP_EXCEPTION_IMPL(UserWarning, Warning)

#undef PYCPP_EXCEPTION_IMPL

} // namespace pycpp
