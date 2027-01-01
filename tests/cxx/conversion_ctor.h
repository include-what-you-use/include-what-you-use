//===--- conversion_ctor.h - test input file for iwyu ---------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#include "tests/cxx/direct.h"

// IWYU: IndirectClass needs a declaration
char Bar(IndirectClass);  // this checks if IndirectClass has an implicit
                          // conversion constructor, which misfires because
                          // there's an implicit move constructor.

// The patch to issue #89 fixes this by having iwyu_ast_util.cc's
// HasImplicitConversionCtor not treat implicit move constructors as
// implicit conversion constructors.

/**** IWYU_SUMMARY

tests/cxx/conversion_ctor.h should add these lines:
class IndirectClass;

tests/cxx/conversion_ctor.h should remove these lines:
- #include "tests/cxx/direct.h"  // lines XX-XX

The full include-list for tests/cxx/conversion_ctor.h:
class IndirectClass;

***** IWYU_SUMMARY */
