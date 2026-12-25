//===--- derived_function_tpl_args.cc - test input file for iwyu ----------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// IWYU_ARGS: -I .

// Tests calls to a templated function, especially ones where the
// calls do not specify the template args explicitly, but instead
// have them derived from the function arguments (including return
// type).  clang desugars the template types in this case, and we
// make some effort to undo this work and get back to what the
// template args 'logically' are.

#include "tests/cxx/derived_function_tpl_args-d1.h"

template<typename T> void Fn(T t) {
  T dummy;
  (void)dummy;
}

template<typename T> void FnWithPtr(T* t) {
  T dummy;
  (void)dummy;
}

template<typename T> void FnWithReference(const T& t) {
  T dummy;
  (void)dummy;
}

template <typename T>
void FnWithForwardingReference(T&& t) {
  (void)sizeof(t);
}

template<typename T> struct TplClass {
  T t;
};

template <typename>
// IWYU: IndirectClass needs a declaration
using IndirectClassPtr = IndirectClass*;

using size_t = decltype(sizeof(0));
struct UseFirstArg {};
struct UseSecondArg {};
struct UseBothArgs {};

template <typename T1, typename T2>
void* operator new(size_t, const T1& t1, const T2&, UseFirstArg) noexcept {
  (void)sizeof(t1);
  T2* p = nullptr;
  return p;
}

template <typename T1, typename T2>
void* operator new(size_t, const T1&, const T2&, UseSecondArg) noexcept {
  T1* p = nullptr;
  T2 t2;
  return p;
}

template <typename T1, typename T2>
void* operator new(size_t, const T1& t1, const T2& t2, UseBothArgs) noexcept {
  (void)sizeof(t1);
  (void)sizeof(t2);
  return nullptr;
}

int main() {
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  IndirectClass ic;
  // IWYU: IndirectClass needs a declaration
  IndirectClass* ic_ptr = 0;

  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  Fn(ic);
  Fn(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithReference(ic);
  FnWithReference(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(ic);
  FnWithForwardingReference(ic_ptr);

  // Do it again, to make sure that the template cache is working properly.
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  Fn(ic);
  Fn(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithReference(ic);
  FnWithReference(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(ic);
  FnWithForwardingReference(ic_ptr);

  // Now try again, but with a typedef.
  // IWYU: IndirectClass needs a declaration
  typedef IndirectClass LocalClass;
  // IWYU: IndirectClass needs a declaration
  typedef IndirectClass* LocalClassPtr;
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  LocalClass lc;
  LocalClass* lc_ptr = 0;
  LocalClassPtr lc_ptr2 = 0;
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  Fn(lc);
  Fn(lc_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(lc_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(lc_ptr2);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithReference(lc);
  FnWithReference(lc_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(lc);
  FnWithForwardingReference(lc_ptr);
  // IWYU: ProvidingTypedef is...*derived_function_tpl_args-i1.h
  ProvidingTypedef pt;
  // IWYU: ProvidingTypedef is...*derived_function_tpl_args-i1.h
  ProvidingTypedef* pt_ptr = 0;
  // IWYU: ProvidingPtrTypedef is...*derived_function_tpl_args-i1.h
  ProvidingPtrTypedef pt_ptr2 = 0;
  Fn(pt);
  Fn(pt_ptr);
  FnWithPtr(pt_ptr);
  FnWithPtr(pt_ptr2);
  FnWithReference(pt);
  FnWithReference(pt_ptr);
  FnWithForwardingReference(pt);
  FnWithForwardingReference(pt_ptr);

  // And try again, but with namespaces.  This makes sure we don't
  // get tripped up by ElaboratedType's.
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  ns::NsClass ns_ic;
  // IWYU: ns::NsClass needs a declaration
  ns::NsClass* ns_ic_ptr = 0;

  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  Fn(ns_ic);
  Fn(ns_ic_ptr);
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(ns_ic_ptr);
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  FnWithReference(ns_ic);
  FnWithReference(ns_ic_ptr);
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(ns_ic);
  FnWithForwardingReference(ns_ic_ptr);

  // Handle the case where the sugaring is due to default template args.
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  // IWYU: IndirectClass needs a declaration
  IndirectTplClass<IndirectClass> itc;
  // We need the full type for IndirectTplClass because it has a default arg.
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  // IWYU: IndirectClass needs a declaration
  IndirectTplClass<IndirectClass>* itc_ptr;
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  Fn(itc);
  Fn(itc_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(itc_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithReference(itc);
  FnWithReference(itc_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(itc);
  FnWithForwardingReference(itc_ptr);

  // If we have the args explicitly, we're responsible for them.
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  // IWYU: IndirectClass needs a declaration
  // IWYU: ns::NsClass needs a declaration
  IndirectTplClass<IndirectClass, ns::NsClass> itc2;
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  // IWYU: IndirectClass needs a declaration
  // IWYU: ns::NsClass needs a declaration
  IndirectTplClass<IndirectClass, ns::NsClass>* itc2_ptr;
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  Fn(itc2);
  Fn(itc2_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(itc2_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithReference(itc2);
  FnWithReference(itc2_ptr);
  // IWYU: IndirectTplClass is...*derived_function_tpl_args-i1.h
  FnWithForwardingReference(itc2);
  FnWithForwardingReference(itc2_ptr);

  // If we specify explicit template args, those should override everything.
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr<LocalClass>(ic_ptr);
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithReference<LocalClass>(ic);
  // IWYU: ProvidingTypedef is...*derived_function_tpl_args-i1.h
  FnWithPtr<ProvidingTypedef>(ic_ptr);
  // IWYU: ProvidingTypedef is...*derived_function_tpl_args-i1.h
  FnWithReference<ProvidingTypedef>(ic);

  // Test that IndirectClass type is not hidden by NsClass.
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  FnWithPtr(IndirectClassPtr<decltype(ns_ic)>{});

  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  new (ic, ns_ic, UseFirstArg{}) int;
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  new (ic, ns_ic, UseSecondArg{}) int;
  // IWYU: IndirectClass is...*derived_function_tpl_args-i1.h
  // IWYU: ns::NsClass is...*derived_function_tpl_args-i1.h
  new (ic, ns_ic, UseBothArgs{}) int;
}

/**** IWYU_SUMMARY

tests/cxx/derived_function_tpl_args.cc should add these lines:
#include "tests/cxx/derived_function_tpl_args-i1.h"

tests/cxx/derived_function_tpl_args.cc should remove these lines:
- #include "tests/cxx/derived_function_tpl_args-d1.h"  // lines XX-XX

The full include-list for tests/cxx/derived_function_tpl_args.cc:
#include "tests/cxx/derived_function_tpl_args-i1.h"  // for IndirectClass, IndirectTplClass, NsClass, ProvidingPtrTypedef, ProvidingTypedef

***** IWYU_SUMMARY */
