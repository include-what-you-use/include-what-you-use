//===--- iwyu_regex_test.cc - test iwyu_regex.h ---------------------------===//
//
//                     The LLVM Compiler Infrastructure
//
// This file is distributed under the University of Illinois Open Source
// License. See LICENSE.TXT for details.
//
//===----------------------------------------------------------------------===//

// Tests for the iwyu_regex module.

#include "iwyu_regex.h"

#include <string>

#include "gtest/gtest.h"

#include "llvm/ADT/StringRef.h"

namespace include_what_you_use {

using llvm::StringRef;
using std::string;

namespace {

// --- ParseRegexDialect tests ---

TEST(IwyuRegexTest, ParseRegexDialectLLVM) {
  RegexDialect dialect;
  EXPECT_TRUE(ParseRegexDialect("llvm", &dialect));
  EXPECT_EQ(RegexDialect::LLVM, dialect);
}

TEST(IwyuRegexTest, ParseRegexDialectECMAScript) {
  RegexDialect dialect;
  EXPECT_TRUE(ParseRegexDialect("ecmascript", &dialect));
  EXPECT_EQ(RegexDialect::ECMAScript, dialect);
}

TEST(IwyuRegexTest, ParseRegexDialectInvalidOrEmpty) {
  RegexDialect dialect = RegexDialect::LLVM;
  EXPECT_FALSE(ParseRegexDialect("invalid", &dialect));
  EXPECT_EQ(RegexDialect::LLVM, dialect);

  EXPECT_FALSE(ParseRegexDialect("", &dialect));
  EXPECT_EQ(RegexDialect::LLVM, dialect);
}

// --- Parameterized RegexMatch/RegexReplace tests ---
// Tests that behave identically across both dialects.

class RegexDialectTest : public ::testing::TestWithParam<RegexDialect> {
 public:
  IwyuRegex CompileDialect(StringRef pattern) {
    return IwyuRegex::Compile(GetParam(), pattern);
  }
};

TEST_P(RegexDialectTest, MatchExact) {
  EXPECT_TRUE(CompileDialect("hello").Match("hello"));
}

TEST_P(RegexDialectTest, MatchNoMatch) {
  EXPECT_FALSE(CompileDialect("world").Match("hello"));
}

TEST_P(RegexDialectTest, MatchPartialDoesNotMatch) {
  EXPECT_FALSE(CompileDialect("hello").Match("hello world"));
}

TEST_P(RegexDialectTest, MatchWildcard) {
  EXPECT_TRUE(CompileDialect("hello.*").Match("hello world"));
}

TEST_P(RegexDialectTest, MatchEmptyPattern) {
  IwyuRegex regex = CompileDialect("");
  EXPECT_TRUE(regex.Match(""));
  EXPECT_FALSE(regex.Match("hello"));
}

TEST_P(RegexDialectTest, MatchDigits) {
  IwyuRegex regex = CompileDialect("test[0-9]+");
  EXPECT_TRUE(regex.Match("test123"));
  EXPECT_FALSE(regex.Match("test"));
}

TEST_P(RegexDialectTest, ReplaceExact) {
  string result = CompileDialect("hello").Replace("hello", "world");
  EXPECT_EQ("world", result);
}

TEST_P(RegexDialectTest, ReplaceNoMatch) {
  string result = CompileDialect("xyz").Replace("hello", "abc");
  EXPECT_EQ("hello", result);
}

INSTANTIATE_TEST_SUITE_P(AllDialects,
                         RegexDialectTest,
                         ::testing::Values(RegexDialect::LLVM,
                                           RegexDialect::ECMAScript));

// --- Dialect-specific tests ---

TEST(IwyuRegexTest, RegexReplaceLLVMWithCapture) {
  IwyuRegex regex = IwyuRegex::Compile(RegexDialect::LLVM, "(hello) (world)");
  string result = regex.Replace("hello world", "\\2 \\1");
  EXPECT_EQ("world hello", result);
}

TEST(IwyuRegexTest, RegexReplaceECMAScriptWithCapture) {
  IwyuRegex regex =
      IwyuRegex::Compile(RegexDialect::ECMAScript, "(hello) (world)");
  string result = regex.Replace("hello world", "$2 $1");
  EXPECT_EQ("world hello", result);
}

// ECMAScript supports negative lookahead; LLVM does not.
// See issues #981, #935 and commits cf5388082266, a5d8408c5f2c.
// Note: std::regex ECMAScript mode follows the ES5 spec which only supports
// lookahead (?=...) and (?!...), not lookbehind (?<=...) and (?<!...).

TEST(IwyuRegexTest, ECMAScriptNegativeLookahead) {
  // Match "foo" not followed by "bar".
  IwyuRegex regex =
      IwyuRegex::Compile(RegexDialect::ECMAScript, "foo(?!bar).*");
  EXPECT_TRUE(regex.Match("foobaz"));
  EXPECT_FALSE(regex.Match("foobar"));
}

}  // namespace
}  // namespace include_what_you_use
