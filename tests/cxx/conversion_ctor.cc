//===--- conversion_ctor.cc - test input file for iwyu --------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -std=c++11 -I .

// The smallest repro case for issue #89:
// http://code.google.com/p/include-what-you-use/issues/detail?id=89

#include "tests/cxx/conversion_ctor.h"
#include "tests/cxx/direct.h"

// IWYU: IndirectClass is...*indirect.h
IndirectClass ic;  // this triggers generation of implicit move constructor

// IWYU: IndirectClass needs a declaration
char Foo(IndirectClass);

/**** IWYU_SUMMARY

tests/cxx/conversion_ctor.cc should add these lines:
#include "tests/cxx/indirect.h"

tests/cxx/conversion_ctor.cc should remove these lines:
- #include "tests/cxx/direct.h"  // lines XX-XX

The full include-list for tests/cxx/conversion_ctor.cc:
#include "tests/cxx/conversion_ctor.h"
#include "tests/cxx/indirect.h"  // for IndirectClass

***** IWYU_SUMMARY */
