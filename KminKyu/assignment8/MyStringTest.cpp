#include <gtest/gtest.h>
#include <istream>
#include <sstream>
#include <stdexcept>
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

    // MyString 과 std::string 의 내용/길이/비어있음 여부가 모두 같은지,
    // 그리고 '\0' 종료와 capacity 규칙(8의 배수, 길이 이상. 배열은 capacity + 1 칸)이 지켜지는지 확인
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
        if (pos > size) {
            return size;
        }
        return pos;
    }

    int expected_find(const std::string &text, const std::string &pattern, const int start) {
        const std::size_t found = text.find(pattern, static_cast<std::size_t>(clamp_pos(text, start)));
        return found == std::string::npos ? -1 : static_cast<int>(found);
    }

    std::string expected_substr(const std::string &text, const int pos, const int len) {
        const int size = static_cast<int>(text.size());
        if (len <= 0) {
            return "";
        }
        if (pos >= 0) {
            return pos >= size ? "" : text.substr(static_cast<std::size_t>(pos), static_cast<std::size_t>(len));
        }
        const int last = size + pos;
        if (last < 0) {
            return "";
        }
        const int first = (last - len + 1 < 0) ? 0 : last - len + 1;
        return text.substr(static_cast<std::size_t>(first), static_cast<std::size_t>(last - first + 1));
    }

    std::string expected_insert(std::string text, const int pos, const std::string &sub) {
        text.insert(static_cast<std::size_t>(clamp_pos(text, pos)), sub);
        return text;
    }

    std::string expected_replace(std::string text, const int pos, const int len, const std::string &sub) {
        text.replace(static_cast<std::size_t>(clamp_pos(text, pos)), static_cast<std::size_t>(len), sub);
        return text;
    }

    std::string expected_erase(std::string text, const int pos, const int cnt) {
        text.erase(static_cast<std::size_t>(clamp_pos(text, pos)), static_cast<std::size_t>(cnt));
        return text;
    }

    void expect_find_same(const char *text, const char *pattern, const int start) {
        const int expected = expected_find(text, pattern, start);
        const MyString string(text);

        EXPECT_EQ(expected, string.find(MyString(pattern), start))
            << "[MyString] text: \"" << text << "\", pattern: \"" << pattern << "\", start: " << start;
        EXPECT_EQ(expected, string.find(pattern, start))
            << "[char array] text: \"" << text << "\", pattern: \"" << pattern << "\", start: " << start;
    }

    void expect_compare_same(const char *left, const char *right) {
        const MyString a(left);
        const MyString b(right);
        const std::string sa = left;
        const std::string sb = right;
        const std::string trace = std::string("left: \"") + left + "\", right: \"" + right + "\"";

        EXPECT_EQ(sa == sb, a == b) << trace;
        EXPECT_EQ(sa != sb, a != b) << trace;
        EXPECT_EQ(sa < sb, a < b) << trace;
        EXPECT_EQ(sa <= sb, a <= b) << trace;
        EXPECT_EQ(sa > sb, a > b) << trace;
        EXPECT_EQ(sa >= sb, a >= b) << trace;

        EXPECT_EQ(sa == sb, a == right) << trace;
        EXPECT_EQ(sa != sb, a != right) << trace;
        EXPECT_EQ(sa < sb, a < right) << trace;
        EXPECT_EQ(sa <= sb, a <= right) << trace;
        EXPECT_EQ(sa > sb, a > right) << trace;
        EXPECT_EQ(sa >= sb, a >= right) << trace;
    }

    std::string read_word(std::istream &stream) {
        std::string word;
        stream >> word;
        return word;
    }

    std::string read_line(std::istream &stream, const char delim = '\n') {
        std::string line;
        std::getline(stream, line, delim);
        return line;
    }

    std::streamoff position_of(std::istream &stream) {
        const std::ios_base::iostate saved = stream.rdstate();
        stream.clear();
        const std::streamoff position = stream.tellg();
        stream.clear(saved);
        return position;
    }

    class StreamPair {
    public:
        explicit StreamPair(const std::string &text)
            : mine(text), ref(text) {
        }

        std::string word(MyString &target) {
            mine >> target;
            const std::string expected = read_word(ref);
            if (!ref.fail()) {
                expect_same(target, expected);
            }
            expect_same_stream();
            return expected;
        }

        std::string word() {
            MyString target;
            return word(target);
        }

        std::string line(MyString &target, const char delim = '\n') {
            ::getline(mine, target, delim);
            const std::string expected = read_line(ref, delim);
            if (!ref.fail()) {
                expect_same(target, expected);
            }
            expect_same_stream();
            return expected;
        }

        std::string line(const char delim = '\n') {
            MyString target;
            return line(target, delim);
        }

        void get() {
            mine.get();
            ref.get();
        }

        void ignore_line() {
            mine.ignore(1000, '\n');
            ref.ignore(1000, '\n');
        }

        void expect_same_stream() {
            if (!ref.fail()) {
                EXPECT_EQ(position_of(ref), position_of(mine));
            }
        }

        std::istringstream mine;
        std::istringstream ref;
    };

    std::vector<std::string> collect_words_of_mystring(const std::string &text, const std::size_t count) {
        std::istringstream stream(text);
        MyString word;
        std::vector<std::string> words;
        for (std::size_t index = 0; index < count; ++index) {
            stream >> word;
            words.push_back(to_std_string(word));
        }
        return words;
    }

    std::vector<std::string> collect_words_of_std(const std::string &text) {
        std::istringstream stream(text);
        std::vector<std::string> words;
        std::string word;
        while (stream >> word) {
            words.push_back(word);
        }
        return words;
    }

    std::vector<std::string> collect_lines_of_mystring(const std::string &text, const std::size_t count) {
        std::istringstream stream(text);
        MyString line;
        std::vector<std::string> lines;
        for (std::size_t index = 0; index < count; ++index) {
            ::getline(stream, line);
            lines.push_back(to_std_string(line));
        }
        return lines;
    }

    std::vector<std::string> collect_lines_of_std(const std::string &text) {
        std::istringstream stream(text);
        std::vector<std::string> lines;
        std::string line;
        while (std::getline(stream, line)) {
            lines.push_back(line);
        }
        return lines;
    }

    const char *const SAMPLES[] = {"", "a", "abc", "hello", "1234567", "12345678", "abcdefghijklmnop"};
    const char *const SUBS[] = {"", "X", "XYZ", "0123456789abcdef"};
} // namespace

// =====================================================================
// 생성자 / 소멸자 / capacity
// =====================================================================

TEST(MyStringConstructor, DefaultCreatesEmptyString) {
    const MyString string;
    expect_same(string, "");
    EXPECT_EQ(8, string.getCapacity());
}

TEST(MyStringConstructor, FromCharArray) {
    expect_same(MyString("hello"), "hello");
    expect_same(MyString(""), "");
    const std::string text(1000, 'x');
    expect_same(MyString(text.c_str()), text);
}

TEST(MyStringConstructor, CopyCopiesContentAndIsDeepCopy) {
    MyString original("abc");
    MyString copied(original);
    copied[0] = 'X';
    expect_same(original, "abc");
    expect_same(copied, "Xbc");

    const std::string longText(100, 'q');
    const MyString longOrig(longText.c_str());
    const MyString longCopy(longOrig);
    expect_same(longCopy, longText);

    const MyString implicit = "implicit";
    expect_same(implicit, "implicit");
}

TEST(MyStringCapacity, GrowthClearAndReuse) {
    EXPECT_EQ(8, MyString("1234567").getCapacity());
    EXPECT_EQ(8, MyString("12345678").getCapacity());
    EXPECT_EQ(16, MyString("123456789").getCapacity());

    std::string text;
    for (int length = 0; length <= 100; ++length) {
        SCOPED_TRACE("length: " + std::to_string(length));
        const MyString string(text.c_str());
        expect_same(string, text);
        text += static_cast<char>('a' + length % 26);
    }

    MyString growing;
    std::string ref;
    int previous = growing.getCapacity();
    for (int index = 0; index < 300; ++index) {
        growing.append('a');
        ref += 'a';
        const int current = growing.getCapacity();
        if (current != previous) {
            EXPECT_EQ(previous * 2, current) << "length: " << growing.length();
            previous = current;
        }
    }
    expect_same(growing, ref);

    const int capBeforeClear = growing.getCapacity();
    growing.clear();
    expect_same(growing, "");
    EXPECT_EQ(capBeforeClear, growing.getCapacity());
    growing.append("again");
    expect_same(growing, "again");
}

// =====================================================================
// length / empty / operator= / 이동 연산
// =====================================================================

TEST(MyStringLengthAndEmpty, BasicChecks) {
    EXPECT_EQ(3, MyString("abc").length());
    EXPECT_TRUE(MyString().isEmpty());
    EXPECT_FALSE(MyString("a").isEmpty());

    MyString s("abc");
    s.erase(0, 3);
    EXPECT_TRUE(s.isEmpty());
}

TEST(MyStringAssignment, CopyCStringSelfAndChaining) {
    MyString a("source");
    MyString b("target");
    b = a;
    expect_same(b, "source");
    b[1] = 'X';
    expect_same(a, "source");
    expect_same(b, "sXurce");

    const std::string longText(100, 'z');
    MyString longSrc(longText.c_str());
    MyString shortDst("ab");
    shortDst = longSrc;
    expect_same(shortDst, longText);

    MyString &ref = a;
    a = ref;
    expect_same(a, "source");

    MyString c1, c2, c3;
    c3 = c2 = c1 = "chain";
    expect_same(c1, "chain");
    expect_same(c2, "chain");
    expect_same(c3, "chain");

    MyString &ret = (c1 = "abc");
    EXPECT_EQ(&c1, &ret);
    c1 = "";
    expect_same(c1, "");
}

TEST(MyStringMove, ConstructorAssignmentAndReuse) {
    MyString source("hello");
    const MyString destination(std::move(source));
    expect_same(destination, "hello");
    EXPECT_EQ(0, source.length());

    MyString src2("hello");
    MyString dst2("old content that is long");
    dst2 = std::move(src2);
    expect_same(dst2, "hello");
    EXPECT_EQ(0, src2.length());

    src2 = "again";
    src2.append("!");
    expect_same(src2, "again!");
}

// =====================================================================
// at / operator[] / operator+ / operator+= / append
// =====================================================================

TEST(MyStringElementAccess, AtAndIndexOperator) {
    MyString string("abc");
    EXPECT_EQ('a', string.at(0));
    EXPECT_EQ('c', string[2]);

    string.at(1) = 'X';
    string[2] = 'Y';
    expect_same(string, "aXY");

    EXPECT_EQ('\0', string.at(3));
    EXPECT_EQ('\0', string.at(-1));
    EXPECT_EQ('\0', string[100]);

    const MyString constStr("abc");
    EXPECT_EQ('b', constStr[1]);
    EXPECT_EQ('\0', constStr[3]);
    EXPECT_EQ('\0', constStr[-1]);
    EXPECT_EQ('\0', MyString()[0]);
}

TEST(MyStringConcat, PlusPlusEqualsAndAppend) {
    for (const char *left : SAMPLES) {
        for (const char *right : SAMPLES) {
            SCOPED_TRACE(std::string("left: \"") + left + "\", right: \"" + right + "\"");
            const MyString a(left);
            const MyString b(right);
            const std::string expected = std::string(left) + right;
            expect_same(a + b, expected);
            expect_same(a + right, expected);
        }
    }

    MyString a("a");
    MyString &returned = (a += "b");
    returned += MyString("c");
    EXPECT_EQ(&a, &returned);
    expect_same(a, "abc");

    MyString self("12345678");
    self.append(self);
    expect_same(self, "1234567812345678");
    self += self;
    expect_same(self, "12345678123456781234567812345678");
}

// =====================================================================
// 비교 연산자 (==, !=, <, <=, >, >=)
// =====================================================================

TEST(MyStringComparison, MatchesStdString) {
    const char *samples[] = {"", "a", "A", "ab", "abc", "abd", "b", "hello", "hellp", "Hello", "12345678", "123456789"};
    for (const char *left : samples) {
        for (const char *right : samples) {
            expect_compare_same(left, right);
        }
    }

    const MyString self("self");
    EXPECT_TRUE(self == self);
    EXPECT_FALSE(self != self);
    EXPECT_TRUE(self <= self);
    EXPECT_TRUE(self >= self);
}

// =====================================================================
// operator<< / operator>> / getline / EOF 상태
// =====================================================================

TEST(MyStringOutputOperator, PrintsAndChains) {
    const MyString a("abc");
    const MyString b("def");
    std::ostringstream mine;
    std::ostringstream ref;

    std::ostream &ret = (mine << a << "," << b << "!" << 42);
    ref << "abc" << "," << "def" << "!" << 42;

    EXPECT_EQ(&mine, &ret);
    EXPECT_EQ(ref.str(), mine.str());
}

TEST(MyStringInputAndGetline, MatchesStdStringAndMixesCorrectly) {
    const char *wordInputs[] = {
        "", " ", "a", "a b", "  lead", "trail  ", "tab\tseparated", "line\nbreak",
        "123456789012345", "1234567890123456", "12345678901234567890 next"
    };
    for (const char *input : wordInputs) {
        SCOPED_TRACE(std::string("input: \"") + input + "\"");
        const std::vector<std::string> expected = collect_words_of_std(input);
        EXPECT_EQ(expected, collect_words_of_mystring(input, expected.size()));
    }

    const char *lineInputs[] = {
        "", "\n", "a", "a\n", "a\nb", "a\n\nb\n", "  spaced  \n", "123456789012345\n",
        "1234567890123456\nx\n", "no newline at end"
    };
    for (const char *input : lineInputs) {
        SCOPED_TRACE(std::string("input: \"") + input + "\"");
        const std::vector<std::string> expected = collect_lines_of_std(input);
        EXPECT_EQ(expected, collect_lines_of_mystring(input, expected.size()));
    }

    StreamPair mix("first second\nthird fourth\n");
    mix.word();
    mix.line();
    mix.word();

    StreamPair custom("a,b c,d");
    custom.line(',');
    custom.word();
    custom.line(',');
}

TEST(MyStringStreamEof, StreamStatesMatchStd) {
    {
        std::istringstream in("one two three");
        MyString w;
        int count = 0;
        while (in >> w) {
            ++count;
        }
        EXPECT_EQ(3, count);
        EXPECT_FALSE(static_cast<bool>(in >> w));
        expect_same(w, "");
    }
    {
        std::istringstream in("a\nb\n");
        MyString s;
        int count = 0;
        while (getline(in, s)) {
            ++count;
        }
        EXPECT_EQ(2, count);
    }
    {
        std::istringstream in("\n");
        MyString s("old");
        ASSERT_TRUE(static_cast<bool>(getline(in, s)));
        expect_same(s, "");
        EXPECT_FALSE(static_cast<bool>(getline(in, s)));
    }
    {
        std::istringstream in("안녕 world");
        MyString a, b;
        in >> a >> b;
        expect_same(a, "안녕");
        expect_same(b, "world");
    }
}

// =====================================================================
// substr / find / insert / replace / erase / stoi
// =====================================================================

TEST(MyStringSubstr, ProfessorExamplesAndExhaustiveRanges) {
    const MyString str("0123456789");
    expect_same(str.substr(-1, 3), "789");
    expect_same(str.substr(-2, 2), "78");
    expect_same(str.substr(-5, 4), "2345");
    expect_same(str.substr(-5, 10), "012345");
    expect_same(str.substr(-15, 3), "");
    expect_same(str.substr(20, 3), "");

    const char *texts[] = {"", "a", "hello world", "123456789012345"};
    for (const char *text : texts) {
        const MyString string(text);
        const std::string ref = text;
        for (int pos = -static_cast<int>(ref.size()) - 2; pos <= static_cast<int>(ref.size()) + 2; ++pos) {
            for (int len = 0; len <= 20; ++len) {
                expect_same(string.substr(pos, len), expected_substr(ref, pos, len));
            }
        }
    }
}

TEST(MyStringFind, RabinKarpAndBoundaries) {
    const char *texts[] = {"abcabcabc", "aaaaaaaaaa", "hello world", "2026/10/12", "abababababababa"};
    const char *patterns[] = {"a", "ab", "aba", "abc", "aa", "o", "lo w", "10", "/", "zz", "ba"};
    for (const char *text : texts) {
        for (const char *pattern : patterns) {
            for (int start = -3; start <= 17; ++start) {
                expect_find_same(text, pattern, start);
            }
        }
    }

    const MyString s("hello");
    EXPECT_EQ(0, s.find(s, 0));
}

TEST(MyStringInsertReplaceErase, MatchesStdString) {
    for (const char *text : SAMPLES) {
        for (const char *sub : SUBS) {
            for (int pos = -2; pos <= 18; ++pos) {
                MyString byArr(text);
                MyString byStr(text);
                const std::string expIns = expected_insert(text, pos, sub);
                expect_same(byArr.insert(pos, sub), expIns);
                expect_same(byStr.insert(pos, MyString(sub)), expIns);

                for (int len = 0; len <= 16; len += 4) {
                    MyString repArr(text);
                    MyString repStr(text);
                    const std::string expRep = expected_replace(text, pos, len, sub);
                    expect_same(repArr.replace(pos, len, sub), expRep);
                    expect_same(repStr.replace(pos, len, MyString(sub)), expRep);
                }
            }
        }
        for (int pos = -2; pos <= 18; ++pos) {
            for (int cnt = 0; cnt <= 18; ++cnt) {
                MyString er(text);
                expect_same(er.erase(pos, cnt), expected_erase(text, pos, cnt));
            }
        }
    }
}

TEST(MyStringStoi, PdfExamplesAndBases) {
    EXPECT_EQ(10, ::stoi(MyString("123axyz"), 3, 16));
    EXPECT_EQ(171, ::stoi(MyString("123ab"), 3, 16));
    EXPECT_EQ(0, ::stoi(MyString("-123defg")));
    EXPECT_EQ(123, ::stoi(MyString("123ab456"), 0, 10));
    EXPECT_EQ(42, ::stoi(MyString("42")));
    EXPECT_EQ(5, ::stoi(MyString("101"), 0, 2));
    EXPECT_EQ(64, ::stoi(MyString("100"), 0, 8));
    EXPECT_EQ(255, ::stoi(MyString("ff"), 0, 16));
    EXPECT_EQ(35, ::stoi(MyString("z"), 0, 36));
}
