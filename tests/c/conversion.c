//===--- conversion.c - test input file for iwyu --------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// Tests that lvalue-to-rvalue conversion requires complete type in C.

#include "tests/c/direct.h"

typedef struct Indirect Alias;
typedef struct Indirect* PtrAlias;

extern struct Indirect i1, i2;
extern Alias ia;
PtrAlias ipa;

// IWYU: Indirect needs a declaration
void Fn(struct Indirect* pi1, struct Indirect* pi2) {
  // IWYU: Indirect is...*indirect.h
  (void)i1;
  // IWYU: Indirect is...*indirect.h
  (void)*pi1;
  // IWYU: Indirect is...*indirect.h
  i1 = i2;
  // IWYU: Indirect is...*indirect.h
  *pi1 = *pi2;
  // Naming and assigning pointers don't require complete type.
  (void)pi1;
  pi1 = pi2;
  // IWYU: Indirect is...*indirect.h
  (void)ia;
  (void)ipa;
  // IWYU: Indirect is...*indirect.h
  (void)*ipa;
}

/**** IWYU_SUMMARY

tests/c/conversion.c should add these lines:
#include "tests/c/indirect.h"

tests/c/conversion.c should remove these lines:
- #include "tests/c/direct.h"  // lines XX-XX

The full include-list for tests/c/conversion.c:
#include "tests/c/indirect.h"  // for Indirect

***** IWYU_SUMMARY */
