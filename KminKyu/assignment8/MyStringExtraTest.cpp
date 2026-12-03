#include <gtest/gtest.h>
#include <climits>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "MyString.h"

namespace {
    std::string to_std_string(const MyString &sequence) {
        std::ostringstream stream;
        stream << sequence;
        return stream.str();
    }

    void expect_same(const MyString &actual, const std::string &expected) {
        EXPECT_EQ(expected, to_std_string(actual));
        EXPECT_EQ(static_cast<int>(expected.size()), actual.length());
        EXPECT_EQ(expected.empty(), actual.isEmpty());
        EXPECT_EQ('\0', actual[actual.length()]);
        EXPECT_GE(actual.getCapacity(), actual.length());
        EXPECT_EQ(0, actual.getCapacity() % 8);
    }

    int clamp_pos(const std::string &text, const int pos) {
        if (pos < 0) {
            return 0;
        }
        const int size = static_cast<int>(text.size());
        return pos > size ? size : pos;
    }

    std::size_t to_len(const int len) {
        return len < 0 ? std::string::npos : static_cast<std::size_t>(len);
    }

    std::string make_text(const int length, const char start = 'a') {
        std::string text;
        for (int index = 0; index < length; ++index) {
            text += static_cast<char>(start + index % 26);
        }
        return text;
    }
} // namespace

// ---------------------------------------------------------------------
// integerToString (0 이상 정수)
// ---------------------------------------------------------------------

TEST(MyStringIntegerToString, SingleAndMultipleDigits) {
    for (int value = 0; value <= 9; ++value) {
        expect_same(MyString::integerToString(value), std::to_string(value));
    }

    const int values[] = {10, 11, 19, 20, 99, 100, 101, 123, 999, 1000, 1024, 19980123, 20250907, 1234567890, INT_MAX};
    for (const int value : values) {
        expect_same(MyString::integerToString(value), std::to_string(value));
    }
}

// ---------------------------------------------------------------------
// trim (' ' 앞뒤 공백 제거) & split
// ---------------------------------------------------------------------

TEST(MyStringTrimAndSplit, RemovesSpacesAndSplitsTokens) {
    const std::pair<const char *, const char *> cases[] = {
        {"abc", "abc"},
        {"  abc", "abc"},
        {"abc  ", "abc"},
        {"  abc  ", "abc"},
        {" a", "a"},
        {"a ", "a"},
        {"a", "a"},
        {"  Jenny Anh  ", "Jenny Anh"},
        {"a   b", "a   b"},
    };
    for (const auto &[input, expected] : cases) {
        MyString string(input);
        string.trim();
        expect_same(string, expected);
    }

    const char *emptyCases[] = {"", " ", "   ", "        ", "                "};
    for (const char *input : emptyCases) {
        MyString string(input);
        string.trim();
        expect_same(string, "");
    }

    MyString self("  abc  ");
    EXPECT_EQ(&self, &self.trim());

    // split(char delim) 검증
    const MyString line("ShortTermEdu  S00004   Adam CAD MECA 010-3738-5465");
    MyArrayList<MyString> parts = line.split(' ');
    ASSERT_EQ(6, parts.getSize());
    expect_same(parts.at(0), "ShortTermEdu");
    expect_same(parts.at(1), "S00004");
    expect_same(parts.at(2), "Adam");
    expect_same(parts.at(5), "010-3738-5465");

    // split(int splitSize, char delim) 검증
    const MyString delimited("alpha,beta,gamma,");
    MyArrayList<MyString> sizedParts = delimited.split(4, ',');
    ASSERT_EQ(3, sizedParts.getSize());
    expect_same(sizedParts.at(0), "alpha");
    expect_same(sizedParts.at(1), "beta");
    expect_same(sizedParts.at(2), "gamma");
}

// ---------------------------------------------------------------------
// erase 경계값 (ASan 버퍼 초과 읽기 검증)
// ---------------------------------------------------------------------

TEST(MyStringEraseBoundary, EveryLengthEveryPositionEveryCount) {
    for (int length = 0; length <= 32; ++length) {
        const std::string base = make_text(length);
        for (int pos = -1; pos <= length + 1; ++pos) {
            const int counts[] = {-1, 0, 1, 2, length - pos, length, length + 5};
            for (const int count : counts) {
                MyString actual(base.c_str());
                std::string expected = base;
                expected.erase(static_cast<std::size_t>(clamp_pos(base, pos)), to_len(count));
                actual.erase(pos, count);
                expect_same(actual, expected);
                if (HasFailure()) {
                    FAIL() << "length: " << length << ", pos: " << pos << ", count: " << count;
                }
            }
        }
    }
}

// ---------------------------------------------------------------------
// 비교: 한글(UTF-8) 등 128 이상의 바이트
// ---------------------------------------------------------------------

TEST(MyStringCompareNonAscii, MatchesStdString) {
    const char *words[] = {"", "a", "a가", "가", "나", "가나다", "한글", "한글입니다", "abc", "abd", "é", "e", "z", "ñ"};
    for (const char *left : words) {
        for (const char *right : words) {
            const MyString a(left);
            const MyString b(right);
            const std::string sa = left;
            const std::string sb = right;

            EXPECT_EQ(sa == sb, a == b);
            EXPECT_EQ(sa != sb, a != b);
            EXPECT_EQ(sa < sb, a < b);
            EXPECT_EQ(sa <= sb, a <= b);
            EXPECT_EQ(sa > sb, a > b);
            EXPECT_EQ(sa >= sb, a >= b);

            EXPECT_EQ(sa < sb, a < right);
            EXPECT_EQ(sa <= sb, a <= right);
            EXPECT_EQ(sa > sb, a > right);
            EXPECT_EQ(sa >= sb, a >= right);
        }
    }
}

// ---------------------------------------------------------------------
// moved-from(이동 당한) 객체: 소멸·재대입·append·clear 안전성
// ---------------------------------------------------------------------

TEST(MyStringMovedFrom, SafeReuseAndReassignment) {
    MyString source("hello world, this is long enough to grow");
    MyString target(std::move(source));
    expect_same(target, "hello world, this is long enough to grow");
    EXPECT_EQ(0, source.length());
    EXPECT_TRUE(source.isEmpty());

    source.append('x');
    source += "yz";
    source.append(MyString("!"));
    expect_same(source, "xyz!");

    MyString s2("abc");
    MyString m2(std::move(s2));
    s2 = m2;
    expect_same(s2, "abc");

    MyString self("abc");
    MyString &alias = self;
    self = std::move(alias);
    expect_same(self, "abc");
}

// ---------------------------------------------------------------------
// nullptr 방어 및 자기 참조 인자
// ---------------------------------------------------------------------

TEST(MyStringNullptrAndSelfReference, SafeHandling) {
    const char *null = nullptr;
    MyString string("abc");
    string.append(null);
    string += null;
    string.insert(1, null);
    string.replace(0, 2, null);
    expect_same(string, "abc");

    EXPECT_EQ(-1, string.find(null));
    EXPECT_FALSE(string == null);
    EXPECT_TRUE(string != null);
    EXPECT_TRUE(string > null);

    MyString ins("abcd");
    ins.insert(2, ins);
    expect_same(ins, "ababcdcd");

    MyString rep("abcdef");
    rep.replace(1, 2, rep);
    expect_same(rep, "aabcdefdef");
}

// ---------------------------------------------------------------------
// stoi / changeAlphabetToInt 경계값
// ---------------------------------------------------------------------

TEST(MyStringStoiExtra, ClampingAndAlphabetConversion) {
    EXPECT_EQ(123, stoi(MyString("ab123"), 2));
    EXPECT_EQ(0, stoi(MyString("123"), 100));
    EXPECT_EQ(123, stoi(MyString("123"), -5));
    EXPECT_EQ(10, stoi(MyString("129"), 0, 8));
    EXPECT_EQ(1, stoi(MyString("12"), 0, 2));
    EXPECT_EQ(5, stoi(MyString("101"), 0, 1));
    EXPECT_EQ(35, stoi(MyString("z"), 0, 100));

    EXPECT_EQ(0, changeAlphabetToInt('0'));
    EXPECT_EQ(9, changeAlphabetToInt('9'));
    EXPECT_EQ(10, changeAlphabetToInt('a'));
    EXPECT_EQ(10, changeAlphabetToInt('A'));
    EXPECT_EQ(35, changeAlphabetToInt('z'));
    EXPECT_EQ(35, changeAlphabetToInt('Z'));
    EXPECT_EQ(-1, changeAlphabetToInt('-'));
    EXPECT_EQ(-1, changeAlphabetToInt('@'));
}

// ---------------------------------------------------------------------
// std::string 과 무작위 연산 비교 (차분 테스트)
// ---------------------------------------------------------------------

TEST(MyStringDifferential, RandomOperationsMatchStdString) {
    std::mt19937 generator(20261119);
    auto random_text = [&generator](const int maxLength) {
        std::string text;
        const int length = static_cast<int>(generator() % (maxLength + 1));
        for (int index = 0; index < length; ++index) {
            text += static_cast<char>('a' + generator() % 3);
        }
        return text;
    };

    for (int round = 0; round < 10000; ++round) {
        const std::string original = random_text(24);
        const int op = static_cast<int>(generator() % 8);
        const int pos = static_cast<int>(generator() % 40) - 6;
        const int len = static_cast<int>(generator() % 40) - 4;
        const std::string sub = random_text(14);

        MyString actual(original.c_str());
        std::string expected = original;

        switch (op) {
            case 0:
                expected.insert(static_cast<std::size_t>(clamp_pos(original, pos)), sub);
                actual.insert(pos, sub.c_str());
                break;
            case 1:
                expected.insert(static_cast<std::size_t>(clamp_pos(original, pos)), sub);
                actual.insert(pos, MyString(sub.c_str()));
                break;
            case 2:
                expected.replace(static_cast<std::size_t>(clamp_pos(original, pos)), to_len(len), sub);
                actual.replace(pos, len, sub.c_str());
                break;
            case 3:
                expected.replace(static_cast<std::size_t>(clamp_pos(original, pos)), to_len(len), sub);
                actual.replace(pos, len, MyString(sub.c_str()));
                break;
            case 4:
                expected.erase(static_cast<std::size_t>(clamp_pos(original, pos)), to_len(len));
                actual.erase(pos, len);
                break;
            case 5:
                expected += sub;
                actual += sub.c_str();
                break;
            case 6:
                expected += original;
                actual += actual;
                break;
            default: {
                const std::size_t found = original.find(sub, static_cast<std::size_t>(clamp_pos(original, pos)));
                const int expectedIndex = found == std::string::npos ? -1 : static_cast<int>(found);
                EXPECT_EQ(expectedIndex, actual.find(sub.c_str(), pos));
                EXPECT_EQ(expectedIndex, actual.find(MyString(sub.c_str()), pos));
                break;
            }
        }
        expect_same(actual, expected);
        if (HasFailure()) {
            return;
        }
    }
}
