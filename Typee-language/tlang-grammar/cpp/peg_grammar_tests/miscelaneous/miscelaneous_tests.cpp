/*
MIT License

Copyright (c) 2026 Philippe Schmouker, ph (dot) schmouker (at) gmail (dot) com

This file is part the Typee framework - dedicated to Typee language.

Permission is hereby granted,  free of charge,  to any person obtaining a copy
of this software and associated documentation files (the "Software"),  to deal
in the Software without restriction,  including without limitation the  rights
to use,  copy,  modify,  merge,  publish,  distribute, sublicense, and/or sell
copies of the Software,  and  to  permit  persons  to  whom  the  Software  is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS",  WITHOUT WARRANTY OF ANY  KIND,  EXPRESS  OR
IMPLIED,  INCLUDING  BUT  NOT  LIMITED  TO  THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT  SHALL  THE
AUTHORS  OR  COPYRIGHT  HOLDERS  BE  LIABLE  FOR  ANY CLAIM,  DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,  ARISING FROM,
OUT  OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/


//===========================================================================
#pragma warning(disable:4099)   // Notice: to avoid this type of Linker warning with VS2026
#include "gtest/gtest.h"

#include <algorithm>
#include <cctype>
#include <format>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

#include "tlang_cpp/front_end/peg_parser/fe_parser.h"     // Notice: have a look to the included paths in the project definition

#include "peg_grammar_rules/tlang_grammar_rules.h"
using namespace tlang_rules;


//===========================================================================
namespace miscelaneous_rules
{
    //=========================================================
    // Miscelaneous Rules GTest Fixture
    class MiscelaneousFixtureTest : public testing::Test
    {
    private:
        static const int MAX_CHAR_VALUE{ 127 };  // We'll deal with sole ASCII characters, and not with char '\0'.


    protected:
        static std::vector<std::string> _SHORT_RESERVED_WORDS_2;
        static std::vector<std::string> _SHORT_RESERVED_WORDS_3;
        static std::vector<std::string> _RESERVED_WORDS;
        ty_fe::FEParser _fe_parser{ "" };

        std::string _spaces{ " \n\r\t\v\f" };
        std::string _end_of_lines{ "\n\r" };
        char _ascii_chars[MAX_CHAR_VALUE];


        MiscelaneousFixtureTest()
            : testing::Test()
        {
            std::ranges::copy(std::ranges::views::iota(1, MAX_CHAR_VALUE+1), _ascii_chars);
        }

        virtual ~MiscelaneousFixtureTest()
        {}


        const bool _is_dotted_name(const std::string& str) const noexcept
        {
            if (str.empty())
                return false;

            // first, checks name presence
            auto it{ str.begin() };
            bool ok = static_cast<bool>(std::isalpha(*it)) || *it == '_';

            if (ok) {
                ++it;

                // checks for the remainder of the name
                while (it != str.end() && (static_cast<bool>(std::isalnum(*it)) || *it == '_'))
                    ++it;

                // Then, checks for maybe spaces and a succeeding dot (i.e. successive dot with n immediate first char of a name)
                while (it != str.end() && _is_space(*it))
                    ++it;
                
                if (it == str.end())
                    ok = false;
                else {
                    if (it != str.end() - 1)
                        ok = *it == '.';
                    if (ok) {
                        ++it;
                        //ok = it != str.end() && (static_cast<bool>(std::isalpha(*it)) || *it == '_');
                        const std::string str_{ it, str.end() };
                        ok = _is_name(str_);
                    }
                }
            }

            return ok;
        }


        const bool _is_name(const std::string& str) const noexcept
        {
            if (str.empty())
                return false;
            
            // tests for reserved words (not allowed as names)
            if (_is_short_reserved_word(str))
                return false;

            // well, only checks the first char of the tested string
            const char start_char{ str.front() };
            return static_cast<bool>(std::isalpha(start_char)) || start_char == '_';
            /** /
            auto it{ str.begin() };
            bool ok = static_cast<bool>(std::isalpha(*it)) || *it == '_';
            ++it;

            // checks for the remainder of the name
            while (it != str.end() && (static_cast<bool>(std::isalnum(*it)) || *it == '_'))
                ++it;

            return ok;
            /**/
        }


        const bool _is_short_reserved_word(const std::string& str) const noexcept
        {
            if (!std::isalnum(str[2]) && str[2] != '_') {
                for (const std::string rw : _SHORT_RESERVED_WORDS_2) {
                    if (rw[0] == str[0] && rw[1] == str[1])
                        return true;
                }
            }
            else if (std::ranges::find(_SHORT_RESERVED_WORDS_3, str) != _SHORT_RESERVED_WORDS_3.end()) { 
                return true;
            }

            return false;
        }


        const bool _is_reserved_word(const std::string& str) const noexcept
        {
            return std::ranges::find(_RESERVED_WORDS, str) != _RESERVED_WORDS.end();
        }


        const bool _is_space(const int c) const noexcept
        {
            return static_cast<bool>(std::isspace(c));
        }

    };

    
    std::vector<std::string> MiscelaneousFixtureTest::_SHORT_RESERVED_WORDS_2{
        "as", "if", "in", "is", "me", "or"
    };

    std::vector<std::string> MiscelaneousFixtureTest::_SHORT_RESERVED_WORDS_3{
        "all", "and", "but", "del", "for", "fwd", "map", "nop", "not", "ret", "set", "str", "try", "..."
    };

    std::vector<std::string> MiscelaneousFixtureTest::_RESERVED_WORDS{
        "abstract",
        "all",
        "and",
        "array",
        "as",
        "assert",
        "type",
        "bigint",
        "bool",
        "break",
        "but",
        "case",
        "cast",
        "char",
        "char16",
        "class",
        "complex128",
        "complex32",
        "complex64",
        "_complex_",
        "const",
        "_container_",
        "continue",
        "del",
        "else",
        "elseif",
        "elsif",
        "elif",
        "embed",
        "ensure",
        "enum",
        "except",
        "exception",
        "exclude",
        "exit",
        "false",
        "False",
        "file",
        "final",
        "finally",
        "float128",
        "float32",
        "float64",
        "_float_",
        "for",
        "forever",
        "forward",
        "fwd",
        "from",
        "hidden",
        "if",
        "implements",
        "import",
        "in",
        "int128",
        "int16",
        "int32",
        "int64",
        "int8",
        "_int_",
        "is",
        "lambda",
        "list",
        "local",
        "map",
        "me",
        "none",
        "None",
        "NONE",
        "nop",
        "pass",
        "not",
        "_numeric_",
        "operator",
        "or",
        "otherwise",
        "print",
        "private",
        "property",
        "protected",
        "public",
        "raise",
        "repeat",
        "require",
        "return",
        "ret",
        "_scalar_",
        "set",
        "slice",
        "static",
        "str",
        "str16",
        "_str_",
        "switch",
        "todo",
        "TODO",
        "true",
        "True",
        "try",
        "type",
        "uint128",
        "uint16",
        "uint32",
        "uint64",
        "uint8",
        "_uint_",
        "unnamed",
        "until",
        "vector",
        "volatile",
        "when",
        "while",
        "with"
    };

    
    //=====   AlphaChar   =====================================
    TEST_F(MiscelaneousFixtureTest, TestAlphaCharRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<AlphaChar>(test_code), static_cast<bool>(std::isalpha(c)))
                << std::format("tested code '{}' finally is not analpha char", c);
        }

        ASSERT_FALSE(_fe_parser.parse<AlphaChar>(""))
            << "end-of-file character finally is an alpha char?!?";
    }


    //=====   AlphaNumChar   ==================================
    TEST_F(MiscelaneousFixtureTest, TestAlphaNumRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<AlphaNumChar>(test_code), static_cast<bool>(std::isalnum(c)))
                << std::format("tested code '{}' finally is not an alphanum char", c);
        }

        ASSERT_FALSE(_fe_parser.parse<AlphaNumChar>(""))
            << "end-of-file character finally is an alphanum char?!?";
    }


    //=====   Comment   =======================================
    TEST_F(MiscelaneousFixtureTest, TestCommentRule)
    {
        // Notice: we just test here correct comments. Faulty
        //         ones are tested in their related unit tests.
        ASSERT_TRUE(_fe_parser.parse<Comment>("// \n"));
        ASSERT_TRUE(_fe_parser.parse<Comment>("/* \n\t*/"));
        ASSERT_TRUE(_fe_parser.parse<Comment>("todo {\n}"));
        ASSERT_TRUE(_fe_parser.parse<Comment>("TODO {\n}"));

        ASSERT_TRUE(_fe_parser.parse<Comment>("TODO {\n\t//\n}"));
        ASSERT_TRUE(_fe_parser.parse<Comment>("TODO {/* */}"));
        ASSERT_TRUE(_fe_parser.parse<Comment>("TODO {todo{}}"));


        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            ASSERT_EQ(_fe_parser.parse<Comment>(std::format("{}// \n", c)), c == '/');
            ASSERT_EQ(_fe_parser.parse<Comment>(std::format("{}/* \n\t*/", c)), c == '/');
            ASSERT_FALSE(_fe_parser.parse<Comment>(std::format("{}todo {{\n}}", c)));
            ASSERT_FALSE(_fe_parser.parse<Comment>(std::format("{}TODO {{\n}}", c)));
        }

        ASSERT_FALSE(_fe_parser.parse<Comment>(""))
            << "end-of-file character finally is a comment?!?";
    }
    

    //=====   Dot   ===========================================
    TEST_F(MiscelaneousFixtureTest, TestDotRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<Dot>(test_code), c == '.')
                << std::format("tested code '{}' finally is not a dot", c);
        }

        ASSERT_FALSE(_fe_parser.parse<Dot>(""))
            << "end-of-file character finally is a dot?!?";
    }


    //=====   DottedName   ====================================
    TEST_F(MiscelaneousFixtureTest, TestDottedNameRule)
    {
        const std::string name{ "ident" };

        ASSERT_FALSE(_fe_parser.parse<DottedName>(name));

        for (const char c : _ascii_chars) {
            ASSERT_FALSE(_fe_parser.parse<DottedName>(std::string{ c } + name));
            ASSERT_FALSE(_fe_parser.parse<DottedName>(std::string{ c } + name + '.'));
            ASSERT_EQ(_fe_parser.parse<DottedName>(std::string{ c } + name + '.' + name), std::isalpha(c) || c == '_');
            ASSERT_FALSE(_fe_parser.parse<DottedName>(name + c));
            ASSERT_EQ(_fe_parser.parse<DottedName>(name + c + '.' + name), std::isalnum(c) || _is_space(c) || c == '_');
            ASSERT_TRUE(_fe_parser.parse<DottedName>(name + '.' + name + c));
            ASSERT_EQ(_fe_parser.parse<DottedName>(name + c + name), c == '.');
        }

        ASSERT_FALSE(_fe_parser.parse<DottedName>(name));
        ASSERT_FALSE(_fe_parser.parse<DottedName>(name + '.'));
        ASSERT_TRUE(_fe_parser.parse<DottedName>(name + '.' + name));

        for (const std::string& reserved : _RESERVED_WORDS) {
            ASSERT_FALSE(_fe_parser.parse<DottedName>(reserved));
            ASSERT_FALSE(_fe_parser.parse<DottedName>(reserved + '.'));
            ASSERT_FALSE(_fe_parser.parse<DottedName>(reserved + '.' + name));
            ASSERT_FALSE(_fe_parser.parse<DottedName>(name + '.' + reserved));

            const bool is_int{ reserved.starts_with("int") };
            for (const char c : _ascii_chars) {
                const bool is_c_reserved{ _is_reserved_word(c + reserved) };

                ASSERT_EQ(_fe_parser.parse<DottedName>(reserved + c + '.' + name), std::isalnum(c) || c == '_')
                    << std::format("--> '{}{}'", reserved, c);
                ASSERT_EQ(_fe_parser.parse<DottedName>(c + reserved + '.' + name), (std::isalpha(c) || c == '_') && !is_c_reserved)
                    << std::format("--> '{}{}'", c, reserved);
                ASSERT_EQ(_fe_parser.parse<DottedName>(name + '.' + reserved + c), std::isalnum(c) || c == '_')
                    << std::format("--> '{}{}'", reserved, c);
                ASSERT_EQ(_fe_parser.parse<DottedName>(name + '.' + c + reserved), (std::isalpha(c) || c == '_') && !is_c_reserved)
                    << std::format("--> '{}{}'", c, reserved);
            }
        }

        ASSERT_FALSE(_fe_parser.parse<DottedName>(""))
            << "end-of-file character finally is an identifier?!?";
    }


    //=====   EndOfLine   =====================================
    TEST_F(MiscelaneousFixtureTest, TestEndOfLineRule)
    {
        const std::vector<std::string> end_of_lines{ "\n", "\r" };
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            const bool is_ok{ std::ranges::find(end_of_lines, test_code) != end_of_lines.end() };

            ASSERT_EQ(_fe_parser.parse<EndOfLine>(test_code), is_ok)
                << std::format(
                    "tested code '{}' (0x{:02x}) finally is not a valid end-of-line",
                    test_code, int(test_code[0])
                   );
        }

        std::string test_code{};
        const std::vector<std::string> end_of_lines_str{ "\n", "\r", "\r\n" };
        for (const char c1 : MiscelaneousFixtureTest::_ascii_chars) {
            switch (c1) {
            case '\n':
                test_code = c1;
                ASSERT_TRUE(_fe_parser.parse<EndOfLine>(test_code))
                    << std::format(
                        "tested code '{}' (0x{:02x}) finally is not a valid end-of-line",
                        test_code, int(test_code[0])
                       );
                break;

            case '\r':
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    test_code = c1;
                    if (c2 == '\n')
                        test_code += c2;
                    bool is_ok{ false };
                    for (const auto& eol : end_of_lines_str) {
                        const int comp{ test_code.compare(eol) };
                        if (comp == 0) {
                            is_ok = true;
                            break;
                        }
                    }
                    ASSERT_EQ(_fe_parser.parse<EndOfLine>(test_code), is_ok)
                        << std::format(
                            "tested code '{}' (0x{:02x},0x{:02x}) finally is not a valid end-of-line",
                            test_code, int(test_code[0]), int(test_code[1])
                           );
                }
                break;

            default:
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    test_code = c1;
                    test_code += c2;
                    ASSERT_FALSE(_fe_parser.parse<EndOfLine>(test_code))
                        << std::format(
                            "tested code '{}' (0x{:02x}) finally is not a valid end-of-line",
                            test_code, int(test_code[0])
                           );
                }
                break;
            }
        }

        ASSERT_FALSE(_fe_parser.parse<EndOfLine>(""))
            << "end-of-file character finally is an end-of-line?!?";
    }


    //=====   EndOfLineComment   ==============================
    TEST_F(MiscelaneousFixtureTest, TestEndOfLineCommentRule)
    {
        for (const char c : _ascii_chars) {
            const bool is_c_eol{ _end_of_lines.find(c) != std::string::npos };

            ASSERT_EQ(_fe_parser.parse<EndOfLineComment>(std::string{ "//" } + c + c), is_c_eol)
                << std::format("error on char '{}' (0x{:02x})", c, c);

            ASSERT_EQ(_fe_parser.parse<EndOfLineComment>(std::string{ "//..." } + c), is_c_eol)
                << std::format("error on char '{}' (0x{:02x})", c, c);
        }

        ASSERT_FALSE(_fe_parser.parse<EndOfLineComment>("//"));
        ASSERT_FALSE(_fe_parser.parse<EndOfLineComment>(""));
    }


    //=====   Identifier   ====================================
    TEST_F(MiscelaneousFixtureTest, TestIdentifierRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };

            if (std::isalpha(c) || c == '_') {
                for (const char c2 : _ascii_chars) {
                    for (const char c3 : _ascii_chars) {
                        // Notice: when c2 and/or c3 are spaces, the end of the Identifier rule is automatically tested (i.e. Spacing rule)
                        std::string test_code3{ test_code + c2 + c3 };

                        if (_is_name(test_code3)) {
                            ASSERT_TRUE(_fe_parser.parse<Identifier>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as an identifier",
                                    test_code3, c, c2, c3
                                );
                        }
                        else if (_is_dotted_name(test_code3)) {
                            ASSERT_TRUE(_fe_parser.parse<Identifier>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as an identifier",
                                    test_code3, c, c2, c3
                                );
                        }
                        else {
                            ASSERT_FALSE(_fe_parser.parse<Identifier>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should NOT be recognized as an identifier",
                                    test_code3, c, c2, c3
                                );
                        }
                        /** /
                        if (_is_name(c, c2, c3)) {  // Notice: defined in the fixture
                            ASSERT_TRUE(_fe_parser.parse<Identifier>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as an identifier",
                                    test_code3, c, c2, c3
                                );
                        }
                        else {
                            ASSERT_TRUE(_fe_parser.parse<Identifier>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as an identifier on first chars",
                                    test_code3, c, c2, c3
                                );
                        }
                        /**/
                    }
                }
            }
            else {
                ASSERT_FALSE(_fe_parser.parse<Identifier>(test_code))
                    << std::format(
                        "test code '{}' (0x{:02x}) finally is recognized as an identifer while it should not",
                        test_code, c
                    );
            }
        }

        ASSERT_FALSE(_fe_parser.parse<Identifier>(""))
            << "end-of-file character finally is an identifier?!?";
    }

    //=====   MultiLinesComment   =============================
    TEST_F(MiscelaneousFixtureTest, TestMultiLinesCommentRule)
    {
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/**/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/* */"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*\n*/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*\r*/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*\n\r*/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*****/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*** **/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/***\n***/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/***\n\r***/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/**\r*\n*\n**/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/**/* \n \t*/*/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/*/*/**/*/*/"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/* A /* B /* C */ D */ E */"));

        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/** /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/* * /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/*\n* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/*\r* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/*\n\r* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/***** /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/*** ** /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/***\n*** /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/***\n\r*** /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/**\r*\n*\n** /"));
        ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>("/**/* \n \t*/* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/** /* \n \t*/* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/*/*/**/*/* /"));
        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>("/* A /* B /* C */ D */ E * /"));

        std::string comment_base{ "/**/" };
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            ASSERT_TRUE(_fe_parser.parse<MultiLinesComment>(comment_base + c));
            ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>(std::string{ c } + comment_base));
            ASSERT_EQ(_fe_parser.parse<MultiLinesComment>(std::format("/{}**/", c)), c == '*');
        }

        ASSERT_FALSE(_fe_parser.parse<MultiLinesComment>(""))
            << "end-of-file character finally is a multi lines comment?!?";

    }


    //=====   Name   ==========================================
    TEST_F(MiscelaneousFixtureTest, TestNameRule)
    {
        for (const char c1 : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c1 };

            if (std::isalpha(c1) || c1 == '_') {
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    for (const char c3 : MiscelaneousFixtureTest::_ascii_chars) {
                        // Notice: when c2 and/or c3 are spaces, the end of the Name rule is automatically tested (i.e. Spacing rule)
                        std::string test_code3{ test_code + c2 + c3 };
                        if (_is_short_reserved_word(test_code3))
                            ASSERT_FALSE(_fe_parser.parse<Name>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should not be recognized as a name",
                                    test_code3, c1, c2, c3
                                   );
                        else if (_is_name(test_code3)) {  // Notice: defined in the fixture
                            ASSERT_TRUE(_fe_parser.parse<Name>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as a name",
                                    test_code3, c1, c2, c3
                                   );
                        }
                        else {
                            ASSERT_TRUE(_fe_parser.parse<Name>(test_code3))
                                << std::format(
                                    "tested code '{}' (0x{:02x}{:02x}{:02x}) should be recognized as a name on first chars",
                                    test_code3, c1, c2, c3
                                   );
                        }
                    }
                }
            }
            else {
                ASSERT_FALSE(_fe_parser.parse<Name>(test_code))
                    << std::format(
                        "test code '{}' (0x{:02x}) finally is recognized as a name while it should not",
                        test_code, c1
                       );
            }
        }

        ASSERT_FALSE(_fe_parser.parse<Name>(""))
            << "end-of-file character finally is a name?!?";
    }


    //=====   NameFirstChar   =================================
    TEST_F(MiscelaneousFixtureTest, TestNameFirstCharRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<NameFirstChar>(test_code), static_cast<bool>(std::isalpha(c)) || c == '_');

            ASSERT_FALSE(_fe_parser.parse<NameFirstChar>(""))
                << "end-of-file character finally is a first identifier character?!?";
        }
    }


    //=====   NameNextChar   ==================================
    TEST_F(MiscelaneousFixtureTest, TestNameNextCharRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<NameNextChar>(test_code), static_cast<bool>(std::isalnum(c)) || c == '_');

            ASSERT_FALSE(_fe_parser.parse<NameNextChar>(""))
                << "end-of-file character finally is a first identifier character?!?";
        }
    }


    //=====   SemiColon   =====================================
    TEST_F(MiscelaneousFixtureTest, TestSemiColon)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            if (c == ';')
                ASSERT_TRUE(_fe_parser.parse<SemiColon>(test_code))
                    << std::format("tested code '{}' should not be considered as a semicolon", c);
            else
                ASSERT_FALSE(_fe_parser.parse<SemiColon>(test_code))
                    << std::format("tested code '{}' should be considered as a semicolon", c);
        }

        ASSERT_FALSE(_fe_parser.parse<SemiColon>(""))
            << "end-of-file character finally is a semicolon?!?";
    }


    //=====   Spacing   =======================================
    TEST_F(MiscelaneousFixtureTest, TestSpacingRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<Spacing>(test_code), _is_space(c))
                << std::format("tested code '{}' finally is not a spacing char", c);
        }

        ASSERT_FALSE(_fe_parser.parse<Spacing>(""))
            << "end-of-file character finally is an alpha char?!?";
    }


    //=====   Spacing0   ======================================
    TEST_F(MiscelaneousFixtureTest, TestSpacing0Rule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_TRUE(_fe_parser.parse<Spacing0>(test_code))  // Notice: this is ALWAYS true
                << std::format(
                    "tested code '{}' (0x{:02x}) finally is not an optional spacing char",
                    test_code, c
                   );

            if (_is_space(c)) {
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    for (const char c3 : MiscelaneousFixtureTest::_ascii_chars) {
                        std::string test_code3{ test_code + c2 + c3 };
                        ASSERT_TRUE(_fe_parser.parse<Spacing0>(test_code3))  // Notice: this is ALWAYS true
                            << std::format(
                                "tested code '{}' finally is not an optional multiple spacing char",
                                test_code3
                               );
                    }
                }
            }
            else {
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    for (const char c3 : MiscelaneousFixtureTest::_ascii_chars) {
                        std::string test_code3{ test_code + c2 + c3 };
                        ASSERT_TRUE(_fe_parser.parse<Spacing0>(test_code3))  // Notice: this is ALWAYS true
                            << std::format(
                                "tested code '{}' (0x{:02x}{:02x}{:02x}) finally is an optional multiple spacing char?!?",
                                test_code3, c, c2, c3
                               );
                    }
                }
            }
        }

        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/*...*/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/**/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/*\n\r*/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/*...*"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/*/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/*\n\r* /"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/ *...*/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/b*/"));
        ASSERT_TRUE(_fe_parser.parse<Spacing0>("/\t*\n\r*/"));

        ASSERT_TRUE(_fe_parser.parse<Spacing0>(""))  // Notice: this is ALWAYS true
            << "end-of-file character finally is an optional spacing char";
    }


    //=====   Spacing1   ======================================
    TEST_F(MiscelaneousFixtureTest, TestSpacing1Rule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };

            if (_is_space(c)) {
                ASSERT_TRUE(_fe_parser.parse<Spacing1>(test_code))
                    << std::format("tested code '{}' finally is not a spacing char", test_code);
            }
            else {
                ASSERT_FALSE(_fe_parser.parse<Spacing1>(test_code))
                    << std::format("tested code '{}' finally is a spacing char?!?", test_code);
            }
        }

        for (const char c1 : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c1 };

            if (_is_space(c1)) {
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    for (const char c3 : MiscelaneousFixtureTest::_ascii_chars) {
                        std::string test_code3{ test_code + c2 + c3 };
                        ASSERT_TRUE(_fe_parser.parse<Spacing1>(test_code3))
                            << std::format(
                                "tested code '{}' (0x{:02x}{:02x}{:02x}) finally is not a multiple spacing char",
                                test_code3, c1, c2, c3
                               );
                    }
                }
            }
            else {
                for (const char c2 : MiscelaneousFixtureTest::_ascii_chars) {
                    for (const char c3 : MiscelaneousFixtureTest::_ascii_chars) {
                        std::string test_code3{ test_code + c2 + c3 };
                        ASSERT_EQ(
                            _fe_parser.parse<Spacing1>(test_code3),
                            test_code3[0] == '/' && test_code3[1] == '/' && 
                            (test_code3[2] == '\n' || test_code3[2] == '\r') // This is an EndOfLineComment, which is a spacing
                        ) << std::format(
                                "tested code '{}' (0x{:02x}{:02x}{:02x}) finally is a multiple spacing char",
                                test_code3, c1, c2, c3
                             );
                    }
                }
            }
        }

        ASSERT_FALSE(_fe_parser.parse<Spacing1>(""))
            << "end-of-file character finally is a spacing char?!?";
    }


    //=====   TodoBlock   =====================================
    TEST_F(MiscelaneousFixtureTest, TestTodoBlockRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ std::format("{}{{...}}}}", c) };

            if (c == '{') {
                ASSERT_TRUE(_fe_parser.parse<TodoBlock>(test_code))
                    << std::format("'{}' should be validated as a todo-block", test_code);
            }
            else {
                ASSERT_FALSE(_fe_parser.parse<TodoBlock>(test_code))
                    << std::format("'{}' is finally validated as a todo-block ?!?", test_code);
            }
        }

        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{ }"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{\n}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{\r}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{\n\r}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{***}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{**\n**}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{**\n\r**}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{*\r*\n*\n*}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{*{ \n \t*} }"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{{{*}}}"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{ A { B { C } D } E }"));
        ASSERT_TRUE(_fe_parser.parse<TodoBlock>("{a {b b} a} }"));

        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{ "));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{  "));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{\n*"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{\r* /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{\n\r* /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{**** /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{** ** /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{**\n*** /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{**\n\r*** /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{*\r*\n*\n** /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{* { \n \t} /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{{{*}} /"));
        ASSERT_FALSE(_fe_parser.parse<TodoBlock>("{ A { B { C } D } E * /"));

        std::string todoblock_base{ "{}" };
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            ASSERT_TRUE(_fe_parser.parse<TodoBlock>(todoblock_base + c));
            ASSERT_FALSE(_fe_parser.parse<TodoBlock>(std::string{ c } + todoblock_base));
            ASSERT_EQ(_fe_parser.parse<TodoBlock>(std::format("{}*}}", c)), c == '{');
        }

        ASSERT_FALSE(_fe_parser.parse<TodoBlock>(""))
            << "end-of-file character finally is a todo-block?!?";
    }


    //=====   TodoComment   ===================================
    TEST_F(MiscelaneousFixtureTest, TestTodoCommentRule)
    {
        // Notice: TodoBlock texts used here are valid ones only,
        //         faulty ones are checked in TestTodoBlockRule unit tests.
        std::vector<std::string> valid_todo_kws{ "todo", "TODO" };

        for (const std::string& todo_kw : valid_todo_kws) {
            ASSERT_TRUE(_fe_parser.parse<TodoComment>(std::format("{}{{}}", todo_kw)));
            ASSERT_TRUE(_fe_parser.parse<TodoComment>(std::format("{} {{}}", todo_kw)));
            ASSERT_TRUE(_fe_parser.parse<TodoComment>(std::format("{}\n{{}}", todo_kw)));
            ASSERT_TRUE(_fe_parser.parse<TodoComment>(std::format("{}\n{{\r}}", todo_kw)));

            for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
                ASSERT_FALSE(_fe_parser.parse<TodoComment>(std::format("{}{} {{ }}", c, todo_kw)));
                ASSERT_EQ(
                    _fe_parser.parse<TodoComment>(std::format("{}{} {{ }}", todo_kw, c)),
                    _is_space(c)
                );
            }
        }

        ASSERT_FALSE(_fe_parser.parse<TodoComment>("Todo{}"));  // Notice: "Todo" is not a valid keyword

        ASSERT_FALSE(_fe_parser.parse<TodoComment>(""))
            << "end-of-file character finally is a todo-comment?!?";

    }


    //=====   Underscore   ====================================
    TEST_F(MiscelaneousFixtureTest, TestUnderscoreRule)
    {
        for (const char c : MiscelaneousFixtureTest::_ascii_chars) {
            std::string test_code{ c };
            ASSERT_EQ(_fe_parser.parse<Underscore>(test_code), c == '_')
                << std::format("tested code '{}' finally is not an underscore char '_'", test_code);
        }
    }

}