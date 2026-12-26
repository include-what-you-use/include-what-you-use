//===--- provided_functions-i2.h - test input file for iwyu ---------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

struct Indirect {
  friend bool operator<(const Indirect&, const Indirect&) {
    return false;
  }
};

void swap(Indirect&, Indirect&);

bool operator==(const Indirect&, const Indirect&);
bool operator==(const Indirect&, int);
bool operator==(int, const Indirect&);

void TakeByValue(Indirect);

class Unrelated {};

template <typename T>
void TplFnTakingByRef(const T&) {
}
template <typename T>
void TplFnTakingByForwardingRef(T&&) {
}
template <typename T>
void TplFnTakingByValue(T) {
}
template <typename T>
void TplFnTakingAnyAndIndirect(T, Indirect) {
}

void TakeIntAndEllipsis(int, ...);
void TakeIndirectAndEllipsis(Indirect, ...);

using ProvidingAlias2 = Indirect;

void FnHavingDefArg(int, const Indirect& = ProvidingAlias2{});

void FnWithMappingWithParams(Indirect);
void FnWithMappingWithoutParams(Indirect);

class ClassWithDtor {
 public:
  ~ClassWithDtor();
};

void TakeByValueClassWithDtor(ClassWithDtor);
