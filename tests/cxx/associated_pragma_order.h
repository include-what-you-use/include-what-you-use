//===--- associated_pragma_order.h - test input file for iwyu -------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#include "tests/cxx/associated_pragma_order-d1.h"  // IWYU pragma: associated

// IWYU wants indirect.h in -d1.h, so it isn't needed here.
inline void UseInHeader() {
  // IWYU: IndirectClass is...*indirect.h
  IndirectClass local;
  UseInD1();
}

/**** IWYU_SUMMARY

(tests/cxx/associated_pragma_order.h has correct #includes/fwd-decls)

***** IWYU_SUMMARY */
