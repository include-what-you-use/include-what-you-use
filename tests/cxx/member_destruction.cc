//===--- member_destruction.cc - test input file for iwyu -----------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// Tests scanning templated destructor of a class member.

#include "tests/cxx/direct.h"

// This test verifies that IWYU instantiates and traverses the SmartPtr
// destructor. However, if one test case already causes the instantiation,
// another one cannot verify it anymore. The second template parameter has been
// added to make the instantiations different so that the test cases do not
// interfere with each other.
template <typename T, typename>
struct SmartPtr {
  ~SmartPtr() {
    (void)sizeof(T);  // Makes sure that the type is complete.
    delete p;
  }

  T* p;
};

// In the test cases below, the completeness of IndirectClass is not strictly
// required by the language, but IWYU suggest it so that users can define
// variables of S* classes.

// Ctor and dtor are to be implicitly generated. The complete type is desirable.
// IWYU: IndirectClass is...*indirect.h
struct S1 {
  // IWYU: IndirectClass needs a declaration
  SmartPtr<IndirectClass, S1> sp;
};

// Dtor is to be implicitly generated. The complete type is desirable.
// IWYU: IndirectClass is...*indirect.h
struct S2 {
  S2();
  // IWYU: IndirectClass needs a declaration
  SmartPtr<IndirectClass, S2> sp;
};

// The implicitly generated ctor would still require member type destructor
// instantiation due to C++14 [class.base.init]p10. The complete type is
// desirable.
// IWYU: IndirectClass is...*indirect.h
struct S3 {
  ~S3();
  // IWYU: IndirectClass needs a declaration
  SmartPtr<IndirectClass, S3> sp;
};

// The ctor and dtor are to be defined in an implementation file. The complete
// type is not necessary here.
struct S4 {
  S4();
  ~S4();
  // IWYU: IndirectClass needs a declaration
  SmartPtr<IndirectClass, S4> sp;
};

// The complete type is required in non-delegating constructors (see
// C++14 [class.base.init]p10).
struct S5 {
  // IWYU: IndirectClass is...*indirect.h
  S5() {
  }
  // IWYU: IndirectClass is...*indirect.h
  S5(int) {
  }
  S5(char*);
  S5(char* p, int) : S5(p) {
  }
  // IWYU: IndirectClass is...*indirect.h
  S5(int*) : sp() {
  }
  // TODO: IWYU: IndirectClass is...*indirect.h
  S5(float*) : sp{} {
  }
  ~S5();
  // IWYU: IndirectClass needs a declaration
  SmartPtr<IndirectClass, S5> sp;
};

/**** IWYU_SUMMARY

tests/cxx/member_destruction.cc should add these lines:
#include "tests/cxx/indirect.h"

tests/cxx/member_destruction.cc should remove these lines:
- #include "tests/cxx/direct.h"  // lines XX-XX

The full include-list for tests/cxx/member_destruction.cc:
#include "tests/cxx/indirect.h"  // for IndirectClass

***** IWYU_SUMMARY */
