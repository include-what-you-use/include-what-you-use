//===--- specialization_provider-i3.h - test input ------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

#pragma once

#include "tests/cxx/specialization_provider-i1.h"

template <class T>
using NonProvided = ArgumentThenQualifier<T, T::template Nested>;

DEFINE_QUALIFIER(NonProvidedByMacro)
