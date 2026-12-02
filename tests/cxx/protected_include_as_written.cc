//===--- protected_include_as_written.cc - test input file for iwyu -------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I . \
//            -Xiwyu --mapping_file=tests/cxx/protected_include_as_written.imp \
//            -Xiwyu --check_also=tests/cxx/protected_include_as_written-d1.h

// Tests that the #includes protected by an export pragma, by a mapping
// to the includer or by an always_keep pragma are kept as they are
// written.  -d1.h #includes its headers relative to its own directory,
// while IWYU would spell them "tests/cxx/...": it must not ask -d1.h to
// add them again.  This file still gets the "tests/cxx/..." spelling.

#include "tests/cxx/protected_include_as_written-d1.h"

ProtectedExported exported;
ProtectedMapped mapped;
// IWYU: ProtectedKept is...*protected_include_as_written-i2.h
ProtectedKept kept;

/**** IWYU_SUMMARY

tests/cxx/protected_include_as_written.cc should add these lines:
#include "tests/cxx/protected_include_as_written-i2.h"

tests/cxx/protected_include_as_written.cc should remove these lines:

The full include-list for tests/cxx/protected_include_as_written.cc:
#include "tests/cxx/protected_include_as_written-d1.h"  // for ProtectedExported, ProtectedMapped
#include "tests/cxx/protected_include_as_written-i2.h"  // for ProtectedKept

***** IWYU_SUMMARY */
