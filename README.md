# TheLibrary

*A quiet place for characters to live, copy, and find themselves.*

Custom implementation of the `string.h` library with additions (`sprintf`, `sscanf`, and special string processing functions) in C11.

## 📦 Build

```bash
make all          # build static library lib_string.a
make clean        # clean build artifacts
```

## 🧪 Test
```bash
make test         # run unit tests (Check library)
make gcov_report  # generate coverage report (HTML)
make valgrind     # run tests with memory leak detection
```

## 📚 Implemented Functions
string.h (standard)
memchr, memcmp, memcpy, memset, strncat, strchr, strncmp, strncpy, strcspn, strerror, strlen, strpbrk, strrchr, strstr, strtok  
sprintf (partial)  
Specifiers: c, d, f, s, u, %  
Flags: -, +, (space)  
Width, precision, length: h, l  

sscanf (full)  
Full formatting support including flags, widths, modifiers, and conversion types.  

Bonus (C#-style functions)  
to_upper, to_lower, insert, trim  

## 📁 Project Structure
```text
src/
├── lib_string.h          # header file
├── lib_*.c               # implementation files
├── tests/                # unit tests
└── Makefile              # build system
```

## 🔧 Requirements
C11 standard, GCC compiler  
Google C++ Style Guide  
Structured programming, no code duplication  
Test coverage ≥ 80% per function  