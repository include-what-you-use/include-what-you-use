//===--- specialization_provider.cc - test input --------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I . -std=c++11

#include "tests/cxx/specialization_provider-d1.h"

// A providing first path must not suppress the later unprovided requirement.
// IWYU: Box is...*specialization_provider-i4.h
// IWYU: Root is...*specialization_provider-i1.h
// IWYU: Payload is...*specialization_provider-i5.h
// IWYU: Provided is...*specialization_provider-i2.h
// IWYU: NonProvided is...*specialization_provider-i3.h
// IWYU: Payload needs a declaration
Root<Provided, NonProvided, Payload> forward;

// Reversing the paths must preserve the same requirement.
// IWYU: Box is...*specialization_provider-i4.h
// IWYU: Root is...*specialization_provider-i1.h
// IWYU: Payload is...*specialization_provider-i5.h
// IWYU: Provided is...*specialization_provider-i2.h
// IWYU: NonProvided is...*specialization_provider-i3.h
// IWYU: Payload needs a declaration
Root<NonProvided, Provided, Payload> reverse;

// Function instantiation has its own traversal and enclosing-cache scope.
void Fn() {
  // IWYU: Provided is...*specialization_provider-i2.h
  // IWYU: NonProvided is...*specialization_provider-i3.h
  // IWYU: Payload needs a declaration
  // IWYU: Box is...*specialization_provider-i4.h
  // IWYU: Payload is...*specialization_provider-i5.h
  // IWYU: UseInBody() is...*specialization_provider-i1.h
  UseInBody<Provided, NonProvided, Payload>();
}

// Expansion and spelling files differ, but provision follows the alias header.
// IWYU: Box is...*specialization_provider-i4.h
// IWYU: RepeatedRoot is...*specialization_provider-i1.h
// IWYU: Payload is...*specialization_provider-i5.h
// IWYU: ProvidedByMacro is...*specialization_provider-i2.h
// IWYU: NonProvidedByMacro is...*specialization_provider-i3.h
// IWYU: Payload needs a declaration
RepeatedRoot<ProvidedByMacro, NonProvidedByMacro, Payload> macro;

// Any Box diagnostic here is unexpected, even though earlier callers need it.
// IWYU: Provided is...*specialization_provider-i2.h
// IWYU: ProvidedByMacro is...*specialization_provider-i2.h
// IWYU: Payload is...*specialization_provider-i5.h
// IWYU: RepeatedRoot is...*specialization_provider-i1.h
// IWYU: Payload needs a declaration
RepeatedRoot<Provided, ProvidedByMacro, Payload> all_provided;

/**** IWYU_SUMMARY

tests/cxx/specialization_provider.cc should add these lines:
#include "tests/cxx/specialization_provider-i1.h"
#include "tests/cxx/specialization_provider-i2.h"
#include "tests/cxx/specialization_provider-i3.h"
#include "tests/cxx/specialization_provider-i4.h"
#include "tests/cxx/specialization_provider-i5.h"

tests/cxx/specialization_provider.cc should remove these lines:
- #include "tests/cxx/specialization_provider-d1.h"  // lines XX-XX

The full include-list for tests/cxx/specialization_provider.cc:
#include "tests/cxx/specialization_provider-i1.h"  // for RepeatedRoot, Root, UseInBody
#include "tests/cxx/specialization_provider-i2.h"  // for Provided, ProvidedByMacro
#include "tests/cxx/specialization_provider-i3.h"  // for NonProvided, NonProvidedByMacro
#include "tests/cxx/specialization_provider-i4.h"  // for Box
#include "tests/cxx/specialization_provider-i5.h"  // for Payload

***** IWYU_SUMMARY */
