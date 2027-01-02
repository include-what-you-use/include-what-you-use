//===--- associated_pragma_cycle.cc - test input file for iwyu ------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// Tests headers that mark each other as associated: IWYU warns about them, and
// both must #include what they use, as neither is always #included first.

// IWYU~: tests/cxx/associated_pragma_cycle.* and its associated headers form a cycle

#include "tests/cxx/associated_pragma_cycle.h"

/**** IWYU_SUMMARY

(tests/cxx/associated_pragma_cycle.cc has correct #includes/fwd-decls)

***** IWYU_SUMMARY */
