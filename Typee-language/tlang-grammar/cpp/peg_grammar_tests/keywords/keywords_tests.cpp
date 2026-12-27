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

#include <format>
#include <string>
#include <vector>

#include "tlang_cpp/front_end/peg_parser/fe_parser.h"     // Notice: have a look to the included paths in the project definition

#include "peg_grammar_rules/keywords/keywords.h"
//#include "peg_grammar_rules/tlang_grammar_rules.h"
//using namespace tlang_rules;



//===========================================================================
namespace keywords_rules
{

    //=========================================================
    // Keywords Rules GTest Fixture
    class KeywordsFixtureTest : public testing::Test
    {
    protected:
        KeywordsFixtureTest()
            : testing::Test()
        {}

        virtual ~KeywordsFixtureTest()
        {}

        ty_fe::FEParser _fe_parser{ "" };
        std::string _spaces{ " \n\r\t\v\f" };
    };


    //=====   Abstract   ======================================
    TEST_F(KeywordsFixtureTest, TestAbstractRules)
    {
        const std::vector<std::string> expected_keywords{ "abstract" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ABSTRACT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<ABSTRACT_KW>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Abstract_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<Abstract_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Abstract_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Abstract_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ABSTRACT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Abstract_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ABSTRACT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Abstract_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ABSTRACT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'abstract' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Abstract_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'abstract' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ABSTRACT_KW>(""))
            << "end-of-file character finally is understood as the 'abstract' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Abstract_kw>(""))
            << "end-of-file character finally is understood as the 'abstract' keyword rule?!?";
    }


    //=====   All   ===========================================
    TEST_F(KeywordsFixtureTest, TestAllRule)
    {
        const std::vector<std::string> expected_keywords{ "all" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ALL_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<ALL_KW>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<All_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<All_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<All_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<All_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ALL_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<All_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ALL_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<All_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ALL_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'all' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<All_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'all' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ALL_KW>(""))
            << "end-of-file character finally is understood as the 'all' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<All_kw>(""))
            << "end-of-file character finally is understood as the 'all' keyword rule?!?";
    }


    //=====   And   ===========================================
    TEST_F(KeywordsFixtureTest, TestAndRule)
    {
        const std::vector<std::string> expected_keywords{ "and" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<AND_KW>(kw));

            ASSERT_TRUE(_fe_parser.parse<And_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<And_kw>(kw + '('));

            ASSERT_FALSE(_fe_parser.parse<And_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<And_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<AND_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<And_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<AND_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<And_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<AND_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'and' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<And_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'and' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<AND_KW>(""))
            << "end-of-file character finally is understood as the 'and' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<And_kw>(""))
            << "end-of-file character finally is understood as the 'and' keyword rule?!?";
    }


    //=====   Array   =========================================
    TEST_F(KeywordsFixtureTest, TestArrayRule)
    {
        const std::vector<std::string> expected_keywords{ "array" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ARRAY_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Array_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<Array_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Array_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ARRAY_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Array_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ARRAY_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Array_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ARRAY_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'array' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Array_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'array' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ARRAY_KW>(""))
            << "end-of-file character finally is understood as the 'array' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Array_kw>(""))
            << "end-of-file character finally is understood as the 'array' keyword rule?!?";
    }


    //=====  As   =============================================
    TEST_F(KeywordsFixtureTest, TestAsRule)
    {
        const std::vector<std::string> expected_keywords{ "as" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<AS_KW>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<AS_KW>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<As_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<As_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<As_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<As_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<AS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<As_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<AS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<As_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<AS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'as' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<As_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'as' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<AS_KW>(""))
            << "end-of-file character finally is understood as the 'as' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<As_kw>(""))
            << "end-of-file character finally is understood as the 'as' keyword rule?!?";
    }


    //======   Assert   =======================================
    TEST_F(KeywordsFixtureTest, TestAssertRule)
    {
        const std::vector<std::string> expected_keywords{ "assert" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ASSERT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<ASSERT_KW>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Assert_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Assert_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Assert_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Assert_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ASSERT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Assert_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ASSERT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Assert_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ASSERT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'assert' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Assert_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'assert' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ASSERT_KW>(""))
            << "end-of-file character finally is understood as the 'assert' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Assert_kw>(""))
            << "end-of-file character finally is understood as the 'assert' keyword rule?!?";
    }
    

    //=====   Auto   ==========================================
    TEST_F(KeywordsFixtureTest, TestAutoRule)
    {
        const std::vector<std::string> expected_keywords{ "?", "type" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<AUTO_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Auto_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Auto_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<Auto_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Auto_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Auto_kw>(std::string(" ") + kw + " "));
            ASSERT_FALSE(_fe_parser.parse<Auto_kw>(std::string("z") + kw + " "));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<AUTO_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Auto_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<AUTO_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Auto_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<AUTO_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'auto' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Auto_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'auto' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<AUTO_KW>(""))
            << "end-of-file character finally is understood as the 'auto' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Auto_kw>(""))
            << "end-of-file character finally is understood as the 'auto' keyword rule?!?";
    }


    //======   Bigint   =======================================
    TEST_F(KeywordsFixtureTest, TestBigintRule)
    {
        const std::vector<std::string> expected_keywords{ "bigint" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<BIGINT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Bigint_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<Bigint_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(std::string(" ") + kw + " "));
            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(std::string("z") + kw + " "));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<BIGINT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Bigint_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<BIGINT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Bigint_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<BIGINT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'Bigint' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'Bigint' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<BIGINT_KW>(""))
            << "end-of-file character finally is understood as the 'Bigint' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(""))
            << "end-of-file character finally is understood as the 'Bigint' keyword rule?!?";
    }


    //=====   Bool   ==========================================
    TEST_F(KeywordsFixtureTest, TestBoolRule)
    {
        const std::vector<std::string> expected_keywords{ "bool" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<BOOL_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Bool_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Bigint_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<Bool_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<Bool_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Bool_kw>(std::string(" ") + kw + " "));
            ASSERT_FALSE(_fe_parser.parse<Bool_kw>(std::string("z") + kw + " "));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<BOOL_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Bool_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<BOOL_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Bool_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<BOOL_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'bool' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Bool_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'bool' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<BOOL_KW>(""))
            << "end-of-file character finally is understood as the 'bool' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Bool_kw>(""))
            << "end-of-file character finally is understood as the 'bool' keyword rule?!?";
    }


    //======   Break   ========================================
    TEST_F(KeywordsFixtureTest, TestBreakRule)
    {
        const std::vector<std::string> expected_keywords{ "break" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<BREAK_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Break_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<Break_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Break_kw>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Break_kw>(std::string("z") + kw + " "));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<BREAK_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Break_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<BREAK_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Break_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<BREAK_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'break' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Break_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'break' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<BREAK_KW>(""))
            << "end-of-file character finally is understood as the 'break' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Break_kw>(""))
            << "end-of-file character finally is understood as the 'break' keyword rule?!?";
    }


    //=====   But   ===========================================
    TEST_F(KeywordsFixtureTest, TestButRule)
    {
        const std::vector<std::string> expected_keywords{ "but" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<BUT_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<But_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<But_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<But_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<But_kw>(std::string(" ") + kw + " "));
            ASSERT_FALSE(_fe_parser.parse<But_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<BUT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<But_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<BUT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<But_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<BUT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'but' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<But_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'but' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<BUT_KW>(""))
            << "end-of-file character finally is understood as the 'but' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<But_kw>(""))
            << "end-of-file character finally is understood as the 'but' keyword rule?!?";
    }


    //=====   Case   ==========================================
    TEST_F(KeywordsFixtureTest, TestCaseRule)
    {
        const std::vector<std::string> expected_keywords{ "case" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CASE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Case_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Case_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CASE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CASE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Case_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Case_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<CASE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Case_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CASE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Case_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CASE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'case' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Case_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'case' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CASE_KW>(""))
            << "end-of-file character finally is understood as the 'case' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Case_kw>(""))
            << "end-of-file character finally is understood as the 'case' keyword rule?!?";
    }


    //=====   Cast   ==========================================
    TEST_F(KeywordsFixtureTest, TestCastRule)
    {
        const std::vector<std::string> expected_keywords{ "cast" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CAST_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Cast_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Cast_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CAST_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CAST_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Cast_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Cast_kw>(std::string("z") + kw));

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<Cast_kw>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CAST_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Cast_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CAST_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'cast' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Cast_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'cast' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CAST_KW>(""))
            << "end-of-file character finally is understood as the 'cast' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Cast_kw>(""))
            << "end-of-file character finally is understood as the 'cast' keyword rule?!?";
    }


    //=====   Char   ==========================================
    TEST_F(KeywordsFixtureTest, TestCharRule)
    {
        const std::vector<std::string> expected_keywords{ "char" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CHAR_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Char_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Char_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CHAR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CHAR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Char_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Char_kw>(std::string("z") + kw));

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<Char_kw>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CHAR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Char_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CHAR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'char' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Char_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'char' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CHAR_KW>(""))
            << "end-of-file character finally is understood as the 'char' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Char_kw>(""))
            << "end-of-file character finally is understood as the 'char' keyword rule?!?";
    }


    //=====   Char16   ========================================
    TEST_F(KeywordsFixtureTest, TestChar16Rule)
    {
        const std::vector<std::string> expected_keywords{ "char16" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CHAR16_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Char16_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Char16_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CHAR16_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CHAR16_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Char16_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Char16_kw>(std::string("z") + kw));

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<Char16_kw>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CHAR16_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Char16_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CHAR16_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'char16' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Char16_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'char16' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CHAR16_KW>(""))
            << "end-of-file character finally is understood as the 'char16' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Char16_kw>(""))
            << "end-of-file character finally is understood as the 'char16' keyword rule?!?";
    }


    //=====   Class   =========================================
    TEST_F(KeywordsFixtureTest, TestClassRule)
    {
        const std::vector<std::string> expected_keywords{ "class" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CLASS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Class_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Class_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CLASS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CLASS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Class_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Class_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<CLASS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Class_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CLASS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Class_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CLASS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'class' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Class_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'class' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CLASS_KW>(""))
            << "end-of-file character finally is understood as the 'class' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Class_kw>(""))
            << "end-of-file character finally is understood as the 'class' keyword rule?!?";
    }


    //=====   Complex128   ====================================
    TEST_F(KeywordsFixtureTest, TestComplex128Rule)
    {
        const std::vector<std::string> expected_keywords{ "complex128" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<COMPLEX128_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Complex128_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Complex128_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<COMPLEX128_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<COMPLEX128_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex128_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex128_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<COMPLEX128_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Complex128_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<COMPLEX128_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Complex128_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<COMPLEX128_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex128' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Complex128_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex128' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<COMPLEX128_KW>(""))
            << "end-of-file character finally is understood as the 'complex128' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Complex128_kw>(""))
            << "end-of-file character finally is understood as the 'complex128' keyword rule?!?";
    }


    //=====   Complex32   =====================================
    TEST_F(KeywordsFixtureTest, TestComplex32Rule)
    {
        const std::vector<std::string> expected_keywords{ "complex32" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<COMPLEX32_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Complex32_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Complex32_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<COMPLEX32_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<COMPLEX32_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex32_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex32_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<COMPLEX32_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Complex32_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<COMPLEX32_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Complex32_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<COMPLEX32_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex32' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Complex32_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex32' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<COMPLEX32_KW>(""))
            << "end-of-file character finally is understood as the 'complex32' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Complex32_kw>(""))
            << "end-of-file character finally is understood as the 'complex32' keyword rule?!?";
    }


    //=====   Complex64   =====================================
    TEST_F(KeywordsFixtureTest, TestComplex64Rule)
    {
        const std::vector<std::string> expected_keywords{ "complex64" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<COMPLEX64_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Complex64_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Complex64_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<COMPLEX64_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<COMPLEX64_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex64_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complex64_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<COMPLEX64_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Complex64_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<COMPLEX64_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Complex64_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<COMPLEX64_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex64' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Complex64_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'complex64' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<COMPLEX64_KW>(""))
            << "end-of-file character finally is understood as the 'complex64' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Complex64_kw>(""))
            << "end-of-file character finally is understood as the 'complex64' keyword rule?!?";
    }


    //======   Complexs   =====================================
    TEST_F(KeywordsFixtureTest, TestComplexsRule)
    {
        const std::vector<std::string> expected_keywords{ "_complex_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<COMPLEXS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Complexs_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Complexs_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<COMPLEXS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<COMPLEXS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complexs_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Complexs_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<COMPLEXS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Complexs_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<COMPLEXS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Complexs_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<COMPLEXS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_complex_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Complexs_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_complex_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<COMPLEXS_KW>(""))
            << "end-of-file character finally is understood as the '_complex_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Complexs_kw>(""))
            << "end-of-file character finally is understood as the '_complex_' keyword rule?!?";
    }


    //=====   Const   =========================================
    TEST_F(KeywordsFixtureTest, TestConstRule)
    {
        const std::vector<std::string> expected_keywords{ "const" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CONST_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Const_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Const_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CONST_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CONST_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Const_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Const_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<CONST_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Const_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CONST_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Const_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CONST_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'const' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Const_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'const' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CONST_KW>(""))
            << "end-of-file character finally is understood as the 'const' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Const_kw>(""))
            << "end-of-file character finally is understood as the 'const' keyword rule?!?";
    }


    //=====   Containers   ====================================
    TEST_F(KeywordsFixtureTest, TestContainersRule)
    {
        const std::vector<std::string> expected_keywords{ "_container_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CONTAINERS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Containers_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Containers_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<CONTAINERS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CONTAINERS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Containers_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Containers_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<CONTAINERS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Containers_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CONTAINERS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Containers_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CONTAINERS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_container_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Containers_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_container_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CONTAINERS_KW>(""))
            << "end-of-file character finally is understood as the '_container_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Containers_kw>(""))
            << "end-of-file character finally is understood as the '_container_' keyword rule?!?";
    }


    //=====   Continue   ======================================
    TEST_F(KeywordsFixtureTest, TestContinueRule)
    {
        const std::vector<std::string> expected_keywords{ "continue" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<CONTINUE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Continue_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<CONTINUE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<CONTINUE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Continue_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Continue_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<CONTINUE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Continue_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<CONTINUE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Continue_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<CONTINUE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'continue' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Continue_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'continue' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<CONTINUE_KW>(""))
            << "end-of-file character finally is understood as the 'continue' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Continue_kw>(""))
            << "end-of-file character finally is understood as the 'continue' keyword rule?!?";
    }


    //=====   Delete   ========================================
    TEST_F(KeywordsFixtureTest, TestDeleteRule)
    {
        const std::vector<std::string> expected_keywords{ "del" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<DELETE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Delete_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Delete_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<DELETE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<DELETE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Delete_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Delete_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<DELETE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Delete_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<DELETE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Delete_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<DELETE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'del' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Delete_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'del' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<DELETE_KW>(""))
            << "end-of-file character finally is understood as the 'del' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Delete_kw>(""))
            << "end-of-file character finally is understood as the 'del' keyword rule?!?";
    }


    //=====   Ellipsis   ======================================
    TEST_F(KeywordsFixtureTest, TestEllipsisRule)
    {
        const std::vector<std::string> expected_keywords{ "..." };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ELLIPSIS_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Ellipsis_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<ELLIPSIS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ELLIPSIS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ellipsis_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ellipsis_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ELLIPSIS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Ellipsis_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ELLIPSIS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Ellipsis_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ELLIPSIS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '...' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Ellipsis_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '...' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ELLIPSIS_KW>(""))
            << "end-of-file character finally is understood as the '...' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Ellipsis_kw>(""))
            << "end-of-file character finally is understood as the '...' keyword rule?!?";
    }


    //=====   Else   ==========================================
    TEST_F(KeywordsFixtureTest, TestElseRule)
    {
        const std::vector<std::string> expected_keywords{ "else" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ELSE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Else_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<ELSE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ELSE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Else_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Else_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ELSE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Else_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ELSE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Else_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ELSE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'else' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Else_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'else' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ELSE_KW>(""))
            << "end-of-file character finally is understood as the 'else' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Else_kw>(""))
            << "end-of-file character finally is understood as the 'else' keyword rule?!?";
    }


    //=====   Elseif   ========================================
    TEST_F(KeywordsFixtureTest, TestElseifRule)
    {
        const std::vector<std::string> expected_keywords{ "elseif", "elsif", "elif" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ELSEIF_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Elseif_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<ELSEIF_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ELSEIF_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Elseif_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Elseif_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ELSEIF_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Elseif_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ELSEIF_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Elseif_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ELSEIF_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'elseif' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Elseif_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'elseif' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ELSEIF_KW>(""))
            << "end-of-file character finally is understood as the 'elseif' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Elseif_kw>(""))
            << "end-of-file character finally is understood as the 'elseif' keyword rule?!?";
    }


    //=====   Embed   =========================================
    TEST_F(KeywordsFixtureTest, TestEmbedRule)
    {
        const std::vector<std::string> expected_keywords{ "embed" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<EMBED_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Embed_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Embed_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<EMBED_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<EMBED_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Embed_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Embed_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<EMBED_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Embed_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<EMBED_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Embed_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<EMBED_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'embed' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Embed_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'embed' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<EMBED_KW>(""))
            << "end-of-file character finally is understood as the 'embed' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Embed_kw>(""))
            << "end-of-file character finally is understood as the 'embed' keyword rule?!?";
    }


    //=====   Ensure   ========================================
    TEST_F(KeywordsFixtureTest, TestEnsureRule)
    {
        const std::vector<std::string> expected_keywords{ "ensure" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ENSURE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Ensure_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Ensure_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<ENSURE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ENSURE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ensure_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ensure_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ENSURE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Ensure_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ENSURE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Ensure_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ENSURE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'ensure' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Ensure_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'ensure' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ENSURE_KW>(""))
            << "end-of-file character finally is understood as the 'ensure' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Ensure_kw>(""))
            << "end-of-file character finally is understood as the 'ensure' keyword rule?!?";
    }


    //=====   Enum   ==========================================
    TEST_F(KeywordsFixtureTest, TestEnumRule)
    {
        const std::vector<std::string> expected_keywords{ "enum" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ENUM_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Enum_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<ENUM_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ENUM_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Enum_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Enum_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ENUM_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Enum_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ENUM_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Enum_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ENUM_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'enum' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Enum_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'enum' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ENUM_KW>(""))
            << "end-of-file character finally is understood as the 'enum' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Enum_kw>(""))
            << "end-of-file character finally is understood as the 'enum' keyword rule?!?";
    }


    //=====   Except   ========================================
    TEST_F(KeywordsFixtureTest, TestExceptRule)
    {
        const std::vector<std::string> expected_keywords{ "except" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<EXCEPT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Except_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<EXCEPT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<EXCEPT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Except_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Except_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<EXCEPT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Except_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<EXCEPT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Except_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<EXCEPT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'except' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Except_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'except' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<EXCEPT_KW>(""))
            << "end-of-file character finally is understood as the 'except' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Except_kw>(""))
            << "end-of-file character finally is understood as the 'except' keyword rule?!?";
    }


    //=====   Exception   =====================================
    TEST_F(KeywordsFixtureTest, TestExceptionRule)
    {
        const std::vector<std::string> expected_keywords{ "exception" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<EXCEPTION_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Exception_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<EXCEPTION_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<EXCEPTION_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exception_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exception_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<EXCEPTION_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Exception_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<EXCEPTION_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Exception_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<EXCEPTION_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exception' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Exception_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exception' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<EXCEPTION_KW>(""))
            << "end-of-file character finally is understood as the 'exception' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Exception_kw>(""))
            << "end-of-file character finally is understood as the 'exception' keyword rule?!?";
    }


    //=====   Exclude   =======================================
    TEST_F(KeywordsFixtureTest, TestExcludeRule)
    {
        const std::vector<std::string> expected_keywords{ "exclude" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<EXCLUDE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Exclude_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Exclude_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<EXCLUDE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<EXCLUDE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exclude_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exclude_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<EXCLUDE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Exclude_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<EXCLUDE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Exclude_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<EXCLUDE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exclude' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Exclude_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exclude' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<EXCLUDE_KW>(""))
            << "end-of-file character finally is understood as the 'exclude' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Exclude_kw>(""))
            << "end-of-file character finally is understood as the 'exclude' keyword rule?!?";
    }


    //=====   Exit   ==========================================
    TEST_F(KeywordsFixtureTest, TestExitRule)
    {
        const std::vector<std::string> expected_keywords{ "exit" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<EXIT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Exit_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<EXIT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<EXIT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exit_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Exit_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<EXIT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Exit_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<EXIT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Exit_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<EXIT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exit' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Exit_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'exit' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<EXIT_KW>(""))
            << "end-of-file character finally is understood as the 'exit' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Exit_kw>(""))
            << "end-of-file character finally is understood as the 'exit' keyword rule?!?";
    }


    //=====   False   =========================================
    TEST_F(KeywordsFixtureTest, TestFalseRule)
    {
        const std::vector<std::string> expected_keywords{ "false", "False" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FALSE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<False_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<FALSE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FALSE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<False_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<False_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FALSE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<False_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FALSE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<False_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FALSE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'false' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<False_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'false' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FALSE_KW>(""))
            << "end-of-file character finally is understood as the 'false' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<False_kw>(""))
            << "end-of-file character finally is understood as the 'false' keyword rule?!?";
    }


    //=====   File   ==========================================
    TEST_F(KeywordsFixtureTest, TestFileRule)
    {
        const std::vector<std::string> expected_keywords{ "file" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FILE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<File_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<File_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FILE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FILE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<File_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<File_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FILE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<File_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FILE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<File_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FILE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'file' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<File_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'file' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FILE_KW>(""))
            << "end-of-file character finally is understood as the 'file' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<File_kw>(""))
            << "end-of-file character finally is understood as the 'file' keyword rule?!?";
    }


    //=====   Final   =========================================
    TEST_F(KeywordsFixtureTest, TestFinalRule)
    {
        const std::vector<std::string> expected_keywords{ "final" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FINAL_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Final_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Final_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FINAL_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FINAL_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Final_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Final_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FINAL_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Final_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FINAL_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Final_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FINAL_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'final' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Final_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'final' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FINAL_KW>(""))
            << "end-of-file character finally is understood as the 'final' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Final_kw>(""))
            << "end-of-file character finally is understood as the 'final' keyword rule?!?";
    }


    //=====   Finally   =======================================
    TEST_F(KeywordsFixtureTest, TestFinallyRule)
    {
        const std::vector<std::string> expected_keywords{ "finally" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FINALLY_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Finally_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<FINALLY_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FINALLY_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Finally_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Finally_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FINALLY_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Finally_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FINALLY_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Finally_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FINALLY_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'finally' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Finally_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'finally' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FINALLY_KW>(""))
            << "end-of-file character finally is understood as the 'finally' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Finally_kw>(""))
            << "end-of-file character finally is understood as the 'finally' keyword rule?!?";
    }


    //======   Float128   =====================================
    TEST_F(KeywordsFixtureTest, TestFloat128Rule)
    {
        const std::vector<std::string> expected_keywords{ "float128" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FLOAT128_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Float128_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Float128_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FLOAT128_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FLOAT128_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float128_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float128_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FLOAT128_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Float128_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FLOAT128_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Float128_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FLOAT128_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float128' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Float128_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float128' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FLOAT128_KW>(""))
            << "end-of-file character finally is understood as the 'float128' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Float128_kw>(""))
            << "end-of-file character finally is understood as the 'float128' keyword rule?!?";
    }


    //=====   Float32   =======================================
    TEST_F(KeywordsFixtureTest, TestFloat32Rule)
    {
        const std::vector<std::string> expected_keywords{ "float32" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FLOAT32_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Float32_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Float32_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FLOAT32_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FLOAT32_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float32_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float32_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FLOAT32_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Float32_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FLOAT32_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Float32_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FLOAT32_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float32' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Float32_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float32' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FLOAT32_KW>(""))
            << "end-of-file character finally is understood as the 'float32' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Float32_kw>(""))
            << "end-of-file character finally is understood as the 'float32' keyword rule?!?";
    }


    //=====   Float64   =======================================
    TEST_F(KeywordsFixtureTest, TestFloat64Rule)
    {
        const std::vector<std::string> expected_keywords{ "float64" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FLOAT64_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Float64_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Float64_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FLOAT64_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FLOAT64_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float64_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Float64_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FLOAT64_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Float64_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FLOAT64_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Float64_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FLOAT64_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float64' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Float64_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'float64' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FLOAT64_KW>(""))
            << "end-of-file character finally is understood as the 'float64' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Float64_kw>(""))
            << "end-of-file character finally is understood as the 'float64' keyword rule?!?";
    }


    //=====   Floats   ========================================
    TEST_F(KeywordsFixtureTest, TestFloatsRule)
    {
        const std::vector<std::string> expected_keywords{ "_float_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FLOATS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Floats_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Floats_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FLOATS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FLOATS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Floats_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Floats_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FLOATS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Floats_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FLOATS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Floats_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FLOATS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'floats' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Floats_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'floats' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FLOATS_KW>(""))
            << "end-of-file character finally is understood as the 'float64' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Float64_kw>(""))
            << "end-of-file character finally is understood as the 'float64' keyword rule?!?";
    }


    //=====   For   ===========================================
    TEST_F(KeywordsFixtureTest, TestForRule)
    {
        const std::vector<std::string> expected_keywords{ "for" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FOR_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<For_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<FOR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FOR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<For_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<For_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FOR_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<For_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FOR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<For_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FOR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'for' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<For_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'for' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FOR_KW>(""))
            << "end-of-file character finally is understood as the 'for' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<For_kw>(""))
            << "end-of-file character finally is understood as the 'for' keyword rule?!?";
    }


    //=====   Forever   =======================================
    TEST_F(KeywordsFixtureTest, TestForeverRule)
    {
        const std::vector<std::string> expected_keywords{ "forever" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FOREVER_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Forever_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<FOREVER_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FOREVER_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Forever_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Forever_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FOREVER_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Forever_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FOREVER_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Forever_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FOREVER_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'forever' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Forever_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'forever' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FOREVER_KW>(""))
            << "end-of-file character finally is understood as the 'forever' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Forever_kw>(""))
            << "end-of-file character finally is understood as the 'forever' keyword rule?!?";
    }


    //=====   Forward   =======================================
    TEST_F(KeywordsFixtureTest, TestForwardRule)
    {
        const std::vector<std::string> expected_keywords{ "forward", "fwd" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FORWARD_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Forward_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Forward_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FORWARD_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FORWARD_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Forward_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Forward_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FORWARD_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Forward_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FORWARD_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Forward_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FORWARD_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'forward' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Forward_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'forward' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FORWARD_KW>(""))
            << "end-of-file character finally is understood as the 'forward' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Forward_kw>(""))
            << "end-of-file character finally is understood as the 'forward' keyword rule?!?";
    }


    //=====   From   ==========================================
    TEST_F(KeywordsFixtureTest, TestFromRule)
    {
        const std::vector<std::string> expected_keywords{ "from" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<FROM_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<From_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<From_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<FROM_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<FROM_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<From_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<From_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<FROM_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<From_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<FROM_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<From_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<FROM_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'from' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<From_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'from' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<FROM_KW>(""))
            << "end-of-file character finally is understood as the 'from' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<From_kw>(""))
            << "end-of-file character finally is understood as the 'from' keyword rule?!?";
    }


    //=====   Hidden   ========================================
    TEST_F(KeywordsFixtureTest, TestHiddenRule)
    {
        const std::vector<std::string> expected_keywords{ "hidden" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<HIDDEN_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Hidden_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<HIDDEN_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<HIDDEN_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Hidden_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Hidden_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<HIDDEN_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Hidden_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<HIDDEN_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Hidden_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<HIDDEN_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'hidden' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Hidden_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'hidden' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<HIDDEN_KW>(""))
            << "end-of-file character finally is understood as the 'hidden' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Hidden_kw>(""))
            << "end-of-file character finally is understood as the 'hidden' keyword rule?!?";
    }


    //=====   If   ============================================
    TEST_F(KeywordsFixtureTest, TestIfRule)
    {
        const std::vector<std::string> expected_keywords{ "if" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<IF_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<If_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<IF_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<IF_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<If_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<If_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<IF_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<If_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<IF_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<If_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<IF_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'if' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<If_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'if' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<IF_KW>(""))
            << "end-of-file character finally is understood as the 'if' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<If_kw>(""))
            << "end-of-file character finally is understood as the 'if' keyword rule?!?";
    }


    //=====   Implements   ====================================
    TEST_F(KeywordsFixtureTest, TestImplementsRule)
    {
        const std::vector<std::string> expected_keywords{ "implements" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<IMPLEMENTS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Implements_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Implements_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<IMPLEMENTS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<IMPLEMENTS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Implements_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Implements_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<IMPLEMENTS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Implements_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<IMPLEMENTS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Implements_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<IMPLEMENTS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'implements' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Implements_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'implements' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<IMPLEMENTS_KW>(""))
            << "end-of-file character finally is understood as the 'implements' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Implements_kw>(""))
            << "end-of-file character finally is understood as the 'implements' keyword rule?!?";
    }


    //=====   Import   ========================================
    TEST_F(KeywordsFixtureTest, TestImportRule)
    {
        const std::vector<std::string> expected_keywords{ "import" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<IMPORT_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Import_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Import_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<IMPORT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<IMPORT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Import_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Import_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<IMPORT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Import_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<IMPORT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Import_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<IMPORT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'import' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Import_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'import' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<IMPORT_KW>(""))
            << "end-of-file character finally is understood as the 'import' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Import_kw>(""))
            << "end-of-file character finally is understood as the 'import' keyword rule?!?";
    }


    //=====   In   ============================================
    TEST_F(KeywordsFixtureTest, TestInRule)
    {
        const std::vector<std::string> expected_keywords{ "in" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<IN_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<In_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<IN_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<IN_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<In_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<In_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<IN_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<In_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<IN_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<In_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<IN_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'in' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<In_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'in' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<IN_KW>(""))
            << "end-of-file character finally is understood as the 'in' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<In_kw>(""))
            << "end-of-file character finally is understood as the 'in' keyword rule?!?";
    }


    //=====   Int128   ========================================
    TEST_F(KeywordsFixtureTest, TestInt128Rule)
    {
        const std::vector<std::string> expected_keywords{ "int128" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INT128_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Int128_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Int128_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INT128_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INT128_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int128_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int128_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INT128_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Int128_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INT128_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Int128_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INT128_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int128' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Int128_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int128' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INT128_KW>(""))
            << "end-of-file character finally is understood as the 'int128' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Int128_kw>(""))
            << "end-of-file character finally is understood as the 'int128' keyword rule?!?";
    }


    //=====   Int16    ========================================
    TEST_F(KeywordsFixtureTest, TestInt16Rule)
    {
        const std::vector<std::string> expected_keywords{ "int16" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INT16_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Int16_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Int16_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INT16_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INT16_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int16_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int16_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INT16_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Int16_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INT16_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Int16_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INT16_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int16' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Int16_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int16' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INT16_KW>(""))
            << "end-of-file character finally is understood as the 'int16' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Int16_kw>(""))
            << "end-of-file character finally is understood as the 'int16' keyword rule?!?";
    }


    //=====   Int32    ========================================
    TEST_F(KeywordsFixtureTest, TestInt32Rule)
    {
        const std::vector<std::string> expected_keywords{ "int32" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INT32_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Int32_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Int32_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INT32_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INT32_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int32_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int32_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INT32_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Int32_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INT32_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Int32_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INT32_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int32' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Int32_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int32' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INT32_KW>(""))
            << "end-of-file character finally is understood as the 'int32' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Int32_kw>(""))
            << "end-of-file character finally is understood as the 'int32' keyword rule?!?";
    }


    //=====   Int64   =========================================
    TEST_F(KeywordsFixtureTest, TestInt64Rule)
    {
        const std::vector<std::string> expected_keywords{ "int64" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INT64_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Int64_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Int64_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INT64_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INT64_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int64_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int64_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INT64_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Int64_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INT64_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Int64_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INT64_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int64' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Int64_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int64' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INT64_KW>(""))
            << "end-of-file character finally is understood as the 'int64' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Int64_kw>(""))
            << "end-of-file character finally is understood as the 'int64' keyword rule?!?";
    }


    //=====   Int8   ==========================================
    TEST_F(KeywordsFixtureTest, TestInt8Rule)
    {
        const std::vector<std::string> expected_keywords{ "int8" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INT8_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Int8_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Int8_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INT8_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INT8_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int8_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Int8_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INT8_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Int8_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INT8_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Int8_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INT8_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int8' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Int8_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'int8' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INT8_KW>(""))
            << "end-of-file character finally is understood as the 'int8' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Int8_kw>(""))
            << "end-of-file character finally is understood as the 'int8' keyword rule?!?";
    }


    //=====   Ints   ==========================================
    TEST_F(KeywordsFixtureTest, TestIntsRule)
    {
        const std::vector<std::string> expected_keywords{ "_int_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<INTS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Ints_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Ints_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<INTS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<INTS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ints_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Ints_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<INTS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Ints_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<INTS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Ints_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<INTS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_int_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Ints_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_int_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<INTS_KW>(""))
            << "end-of-file character finally is understood as the '_int_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Ints_kw>(""))
            << "end-of-file character finally is understood as the '_int_' keyword rule?!?";
    }


    //=====   Is   ============================================
    TEST_F(KeywordsFixtureTest, TestIsRule)
    {
        const std::vector<std::string> expected_keywords{ "is" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<IS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Is_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Is_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<IS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<IS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Is_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Is_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<IS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Is_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<IS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Is_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<IS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'is' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Is_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'is' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<IS_KW>(""))
            << "end-of-file character finally is understood as the 'is' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Is_kw>(""))
            << "end-of-file character finally is understood as the 'is' keyword rule?!?";
    }


    //=====   Lambda   ========================================
    TEST_F(KeywordsFixtureTest, TestLambdaRule)
    {
        const std::vector<std::string> expected_keywords{ "lambda" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<LAMBDA_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Lambda_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Lambda_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<LAMBDA_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<LAMBDA_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Lambda_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Lambda_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<LAMBDA_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Lambda_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<LAMBDA_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Lambda_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<LAMBDA_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'lambda' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Lambda_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'lambda' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<LAMBDA_KW>(""))
            << "end-of-file character finally is understood as the 'lambda' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Lambda_kw>(""))
            << "end-of-file character finally is understood as the 'lambda' keyword rule?!?";
    }


    //=====   List   ==========================================
    TEST_F(KeywordsFixtureTest, TestListRule)
    {
        const std::vector<std::string> expected_keywords{ "list" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<LIST_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<List_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<LIST_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<LIST_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<List_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<List_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<LIST_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<List_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<LIST_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<List_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<LIST_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'list' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<List_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'list' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<LIST_KW>(""))
            << "end-of-file character finally is understood as the 'list' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<List_kw>(""))
            << "end-of-file character finally is understood as the 'list' keyword rule?!?";
    }


    //=====   Local   =========================================
    TEST_F(KeywordsFixtureTest, TestLocalRule)
    {
        const std::vector<std::string> expected_keywords{ "local" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<LOCAL_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Local_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<LOCAL_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<LOCAL_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Local_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Local_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<LOCAL_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Local_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<LOCAL_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Local_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<LOCAL_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'local' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Local_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'local' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<LOCAL_KW>(""))
            << "end-of-file character finally is understood as the 'local' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Local_kw>(""))
            << "end-of-file character finally is understood as the 'local' keyword rule?!?";
    }


    //=====   Map   ===========================================
    TEST_F(KeywordsFixtureTest, TestMapRule)
    {
        const std::vector<std::string> expected_keywords{ "map" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<MAP_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Map_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<MAP_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<MAP_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Map_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Map_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<MAP_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Map_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<MAP_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Map_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<MAP_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'map' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Map_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'map' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<MAP_KW>(""))
            << "end-of-file character finally is understood as the 'map' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Map_kw>(""))
            << "end-of-file character finally is understood as the 'map' keyword rule?!?";
    }


    //=====   Me   ============================================
    TEST_F(KeywordsFixtureTest, TestMeRule)
    {
        const std::vector<std::string> expected_keywords{ "me" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ME_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Me_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<ME_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ME_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Me_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Me_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<ME_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Me_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<ME_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Me_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<ME_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'me' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Me_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'me' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ME_KW>(""))
            << "end-of-file character finally is understood as the 'me' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Me_kw>(""))
            << "end-of-file character finally is understood as the 'me' keyword rule?!?";
    }


    //=====   None   ==========================================
    TEST_F(KeywordsFixtureTest, TestNoneRule)
    {
        const std::vector<std::string> expected_keywords{ "none", "None", "NONE" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<NONE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<None_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<NONE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<NONE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<None_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<None_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<NONE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<None_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<NONE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<None_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<NONE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'none' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<None_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'none' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<NONE_KW>(""))
            << "end-of-file character finally is understood as the 'none' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<None_kw>(""))
            << "end-of-file character finally is understood as the 'none' keyword rule?!?";
    }


    //=====   Nop   ===========================================
    TEST_F(KeywordsFixtureTest, TestNopRule)
    {
        const std::vector<std::string> expected_keywords{ "nop", "pass" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<NOP_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Nop_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<NOP_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<NOP_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Nop_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Nop_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<NOP_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Nop_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<NOP_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Nop_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<NOP_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'nop' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Nop_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'nop' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<NOP_KW>(""))
            << "end-of-file character finally is understood as the 'nop' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Nop_kw>(""))
            << "end-of-file character finally is understood as the 'nop' keyword rule?!?";
    }


    //=====   Not   ===========================================
    TEST_F(KeywordsFixtureTest, TestNotRule)
    {
        const std::vector<std::string> expected_keywords{ "not" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<NOT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Not_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<NOT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<NOT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Not_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Not_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<NOT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Not_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<NOT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Not_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<NOT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'not' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Not_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'not' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<NOT_KW>(""))
            << "end-of-file character finally is understood as the 'not' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Not_kw>(""))
            << "end-of-file character finally is understood as the 'not' keyword rule?!?";
    }


    //=====   Numerics   ======================================
    TEST_F(KeywordsFixtureTest, TestNumericsRule)
    {
        const std::vector<std::string> expected_keywords{ "_numeric_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<NUMERICS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Numerics_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Numerics_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<NUMERICS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<NUMERICS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Numerics_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Numerics_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<NUMERICS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Numerics_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<NUMERICS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Numerics_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<NUMERICS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_numeric_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Numerics_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_numeric_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<NUMERICS_KW>(""))
            << "end-of-file character finally is understood as the '_numeric_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Numerics_kw>(""))
            << "end-of-file character finally is understood as the '_numeric_' keyword rule?!?";
    }


    //=====   Operator   ======================================
    TEST_F(KeywordsFixtureTest, TestOperatorRule)
    {
        const std::vector<std::string> expected_keywords{ "operator" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<OPERATOR_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Operator_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<OPERATOR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<OPERATOR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Operator_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Operator_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<OPERATOR_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Operator_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<OPERATOR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Operator_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<OPERATOR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'operator' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Operator_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'operator' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<OPERATOR_KW>(""))
            << "end-of-file character finally is understood as the 'operator' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Operator_kw>(""))
            << "end-of-file character finally is understood as the 'operator' keyword rule?!?";
    }


    //=====   Or   ============================================
    TEST_F(KeywordsFixtureTest, TestOrRule)
    {
        const std::vector<std::string> expected_keywords{ "or" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<OR_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Or_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<OR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<OR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Or_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Or_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<OR_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Or_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<OR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Or_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<OR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'or' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Or_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'or' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<OR_KW>(""))
            << "end-of-file character finally is understood as the 'or' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Or_kw>(""))
            << "end-of-file character finally is understood as the 'or' keyword rule?!?";
    }


    //=====   Otherwise   =====================================
    TEST_F(KeywordsFixtureTest, TestOtherwiseRule)
    {
        const std::vector<std::string> expected_keywords{ "otherwise" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<OTHERWISE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Otherwise_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<OTHERWISE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<OTHERWISE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Otherwise_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Otherwise_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<OTHERWISE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Otherwise_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<OTHERWISE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Otherwise_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<OTHERWISE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'otherwise' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Otherwise_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'otherwise' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<OTHERWISE_KW>(""))
            << "end-of-file character finally is understood as the 'otherwise' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Otherwise_kw>(""))
            << "end-of-file character finally is understood as the 'otherwise' keyword rule?!?";
    }


    //=====   Print   =========================================
    TEST_F(KeywordsFixtureTest, TestPrintRule)
    {
        const std::vector<std::string> expected_keywords{ "print" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<PRINT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Print_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<PRINT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<PRINT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Print_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Print_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<PRINT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Print_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<PRINT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Print_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<PRINT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'print' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Print_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'print' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<PRINT_KW>(""))
            << "end-of-file character finally is understood as the 'print' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Print_kw>(""))
            << "end-of-file character finally is understood as the 'print' keyword rule?!?";
    }


    //=====   Private   =======================================
    TEST_F(KeywordsFixtureTest, TestPrivateRule)
    {
        const std::vector<std::string> expected_keywords{ "private" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<PRIVATE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Private_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<PRIVATE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<PRIVATE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Private_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Private_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<PRIVATE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Private_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<PRIVATE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Private_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<PRIVATE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'private' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Private_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'private' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<PRIVATE_KW>(""))
            << "end-of-file character finally is understood as the 'private' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Private_kw>(""))
            << "end-of-file character finally is understood as the 'private' keyword rule?!?";
    }


    //=====   Property   ======================================
    TEST_F(KeywordsFixtureTest, TestPropertyRule)
    {
        const std::vector<std::string> expected_keywords{ "property" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<PROPERTY_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Property_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Property_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<PROPERTY_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<PROPERTY_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Property_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Property_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<PROPERTY_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Property_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<PROPERTY_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Property_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<PROPERTY_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'property' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Property_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'property' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<PROPERTY_KW>(""))
            << "end-of-file character finally is understood as the 'property' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Property_kw>(""))
            << "end-of-file character finally is understood as the 'property' keyword rule?!?";
    }


    //=====   Protevted   =====================================
    TEST_F(KeywordsFixtureTest, TestProtectedRule)
    {
        const std::vector<std::string> expected_keywords{ "protected" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<PROTECTED_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Protected_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<PROTECTED_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<PROTECTED_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Protected_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Protected_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<PROTECTED_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Protected_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<PROTECTED_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Protected_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<PROTECTED_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'protected' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Protected_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'protected' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<PROTECTED_KW>(""))
            << "end-of-file character finally is understood as the 'protected' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Protected_kw>(""))
            << "end-of-file character finally is understood as the 'protected' keyword rule?!?";
    }


    //=====   Public   ========================================
    TEST_F(KeywordsFixtureTest, TestPublicRule)
    {
        const std::vector<std::string> expected_keywords{ "public" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<PUBLIC_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Public_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<PUBLIC_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<PUBLIC_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Public_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Public_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<PUBLIC_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Public_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<PUBLIC_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Public_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<PUBLIC_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'public' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Public_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'public' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<PUBLIC_KW>(""))
            << "end-of-file character finally is understood as the 'public' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Public_kw>(""))
            << "end-of-file character finally is understood as the 'public' keyword rule?!?";
    }


    //=====   Raise   =========================================
    TEST_F(KeywordsFixtureTest, TestRaiseRule)
    {
        const std::vector<std::string> expected_keywords{ "raise" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<RAISE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Raise_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Raise_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<RAISE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<RAISE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Raise_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Raise_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<RAISE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Raise_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<RAISE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Raise_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<RAISE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'raise' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Raise_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'raise' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<RAISE_KW>(""))
            << "end-of-file character finally is understood as the 'raise' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Raise_kw>(""))
            << "end-of-file character finally is understood as the 'raise' keyword rule?!?";
    }


    //=====   Repeat   ========================================
    TEST_F(KeywordsFixtureTest, TestRepeatRule)
    {
        const std::vector<std::string> expected_keywords{ "repeat" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<REPEAT_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Repeat_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<REPEAT_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<REPEAT_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Repeat_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Repeat_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<REPEAT_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Repeat_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<REPEAT_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Repeat_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<REPEAT_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'repeat' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Repeat_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'repeat' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<REPEAT_KW>(""))
            << "end-of-file character finally is understood as the 'repeat' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Repeat_kw>(""))
            << "end-of-file character finally is understood as the 'repeat' keyword rule?!?";
    }


    //=====   Require   =======================================
    TEST_F(KeywordsFixtureTest, TestRequireRule)
    {
        const std::vector<std::string> expected_keywords{ "require" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<REQUIRE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Require_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Require_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<REQUIRE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<REQUIRE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Require_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Require_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<REQUIRE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Require_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<REQUIRE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Require_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<REQUIRE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'require' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Require_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'require' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<REQUIRE_KW>(""))
            << "end-of-file character finally is understood as the 'require' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Require_kw>(""))
            << "end-of-file character finally is understood as the 'require' keyword rule?!?";
    }


    //=====   Return   ========================================
    TEST_F(KeywordsFixtureTest, TestReturnRule)
    {
        const std::vector<std::string> expected_keywords{ "return", "ret" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<RETURN_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Return_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<RETURN_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<RETURN_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Return_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Return_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<RETURN_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Return_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<RETURN_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Return_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<RETURN_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'return' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Return_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'return' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<RETURN_KW>(""))
            << "end-of-file character finally is understood as the 'return' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Return_kw>(""))
            << "end-of-file character finally is understood as the 'return' keyword rule?!?";
    }


    //=====   Scalars   =======================================
    TEST_F(KeywordsFixtureTest, TestScalarsRule)
    {
        const std::vector<std::string> expected_keywords{ "_scalar_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<SCALARS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Scalars_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Scalars_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<SCALARS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<SCALARS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Scalars_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Scalars_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<SCALARS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Scalars_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<SCALARS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Scalars_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<SCALARS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_scalar_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Scalars_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_scalar_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<SCALARS_KW>(""))
            << "end-of-file character finally is understood as the '_scalar_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Scalars_kw>(""))
            << "end-of-file character finally is understood as the '_scalar_' keyword rule?!?";
    }


    //=====   Set   ===========================================
    TEST_F(KeywordsFixtureTest, TestSetRule)
    {
        const std::vector<std::string> expected_keywords{ "set" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<SET_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Set_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<SET_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<SET_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Set_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Set_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<SET_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Set_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<SET_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Set_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<SET_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'set' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Set_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'set' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<SET_KW>(""))
            << "end-of-file character finally is understood as the 'set' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Set_kw>(""))
            << "end-of-file character finally is understood as the 'set' keyword rule?!?";
    }


    //=====   Slice   =========================================
    TEST_F(KeywordsFixtureTest, TestSliceRule)
    {
        const std::vector<std::string> expected_keywords{ "slice" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<SLICE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Slice_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Slice_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<SLICE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<SLICE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Slice_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Slice_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<SLICE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Slice_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<SLICE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Slice_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<SLICE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'slice' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Slice_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'slice' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<SLICE_KW>(""))
            << "end-of-file character finally is understood as the 'slice' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Slice_kw>(""))
            << "end-of-file character finally is understood as the 'slice' keyword rule?!?";
    }


    //=====   Static   ========================================
    TEST_F(KeywordsFixtureTest, TestStaticRule)
    {
        const std::vector<std::string> expected_keywords{ "static" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<STATIC_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Static_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Static_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<STATIC_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<STATIC_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Static_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Static_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<STATIC_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Static_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<STATIC_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Static_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<STATIC_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'static' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Static_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'static' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<STATIC_KW>(""))
            << "end-of-file character finally is understood as the 'static' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Static_kw>(""))
            << "end-of-file character finally is understood as the 'static' keyword rule?!?";
    }


    //=====   Str   ===========================================
    TEST_F(KeywordsFixtureTest, TestStrRule)
    {
        const std::vector<std::string> expected_keywords{ "str" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<STR_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Str_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Str_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<STR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<STR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Str_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Str_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<STR_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Str_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<STR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Str_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<STR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'str' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Str_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'str' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<STR_KW>(""))
            << "end-of-file character finally is understood as the 'str' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Str_kw>(""))
            << "end-of-file character finally is understood as the 'str' keyword rule?!?";
    }


    //=====   Str16   =========================================
    TEST_F(KeywordsFixtureTest, TestStr16Rule)
    {
        const std::vector<std::string> expected_keywords{ "str16" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<STR16_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Str16_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Str16_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<STR16_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<STR16_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Str16_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Str16_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<STR16_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Str16_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<STR16_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Str16_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<STR16_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'str16' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Str16_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'str16' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<STR16_KW>(""))
            << "end-of-file character finally is understood as the 'str16' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Str16_kw>(""))
            << "end-of-file character finally is understood as the 'str16' keyword rule?!?";
    }


    //=====   Strs   ==========================================
    TEST_F(KeywordsFixtureTest, TestStrsRule)
    {
        const std::vector<std::string> expected_keywords{ "_str_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<STRS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Strs_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Strs_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<STRS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<STRS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Strs_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Strs_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<STRS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Strs_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<STRS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Strs_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<STRS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_str_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Strs_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_str_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<STRS_KW>(""))
            << "end-of-file character finally is understood as the '_str_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Strs_kw>(""))
            << "end-of-file character finally is understood as the '_str_' keyword rule?!?";
    }


    //=====   Switch   ========================================
    TEST_F(KeywordsFixtureTest, TestSwitchRule)
    {
        const std::vector<std::string> expected_keywords{ "switch" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<SWITCH_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Switch_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<SWITCH_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<SWITCH_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Switch_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Switch_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<SWITCH_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Switch_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<SWITCH_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Switch_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<SWITCH_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'switch' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Switch_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'switch' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<SWITCH_KW>(""))
            << "end-of-file character finally is understood as the 'switch' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Switch_kw>(""))
            << "end-of-file character finally is understood as the 'switch' keyword rule?!?";
    }


    //=====   Todo   ==========================================
    TEST_F(KeywordsFixtureTest, TestTodoRule)
    {
        const std::vector<std::string> expected_keywords{ "todo", "TODO" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<TODO_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Todo_kw>(kw));
            ASSERT_TRUE(_fe_parser.parse<Todo_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<TODO_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<TODO_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Todo_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Todo_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<TODO_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Todo_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<TODO_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Todo_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<TODO_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'todo' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Todo_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'todo' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<TODO_KW>(""))
            << "end-of-file character finally is understood as the 'todo' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Todo_kw>(""))
            << "end-of-file character finally is understood as the 'todo' keyword rule?!?";
    }


    //=====   True   ==========================================
    TEST_F(KeywordsFixtureTest, TestTrueRule)
    {
        const std::vector<std::string> expected_keywords{ "true", "True" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<TRUE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<True_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<TRUE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<TRUE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<True_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<True_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<TRUE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<True_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<TRUE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<True_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<TRUE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'true' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<True_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'true' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<TRUE_KW>(""))
            << "end-of-file character finally is understood as the 'true' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<True_kw>(""))
            << "end-of-file character finally is understood as the 'true' keyword rule?!?";
    }


    //=====   Try   ===========================================
    TEST_F(KeywordsFixtureTest, TestTryRule)
    {
        const std::vector<std::string> expected_keywords{ "try" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<TRY_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Try_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<TRY_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<TRY_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Try_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Try_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<TRY_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Try_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<TRY_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Try_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<TRY_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'try' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Try_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'try' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<TRY_KW>(""))
            << "end-of-file character finally is understood as the 'try' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Try_kw>(""))
            << "end-of-file character finally is understood as the 'try' keyword rule?!?";
    }


    //=====   Type   ==========================================
    TEST_F(KeywordsFixtureTest, TestTypeRule)
    {
        const std::vector<std::string> expected_keywords{ "type" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<TYPE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Type_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Type_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<TYPE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<TYPE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Type_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Type_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<TYPE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Type_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<TYPE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Type_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<TYPE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'type' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Type_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'type' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<TYPE_KW>(""))
            << "end-of-file character finally is understood as the 'type' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Type_kw>(""))
            << "end-of-file character finally is understood as the 'type' keyword rule?!?";
    }


    //=====   Uint128   =======================================
    TEST_F(KeywordsFixtureTest, TestUint128Rule)
    {
        const std::vector<std::string> expected_keywords{ "uint128" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINT128_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uint128_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uint128_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINT128_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINT128_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint128_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint128_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINT128_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uint128_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINT128_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uint128_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINT128_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint128' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uint128_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint128' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINT128_KW>(""))
            << "end-of-file character finally is understood as the 'uint128' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uint128_kw>(""))
            << "end-of-file character finally is understood as the 'uint128' keyword rule?!?";
    }


    //=====   Uint16   ========================================
    TEST_F(KeywordsFixtureTest, TestUint16Rule)
    {
        const std::vector<std::string> expected_keywords{ "uint16" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINT16_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uint16_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uint16_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINT16_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINT16_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint16_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint16_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINT16_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uint16_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINT16_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uint16_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINT16_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint16' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uint16_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint16' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINT16_KW>(""))
            << "end-of-file character finally is understood as the 'uint16' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uint16_kw>(""))
            << "end-of-file character finally is understood as the 'uint16' keyword rule?!?";
    }


    //======   Uint32   =======================================
    TEST_F(KeywordsFixtureTest, TestUint32Rule)
    {
        const std::vector<std::string> expected_keywords{ "uint32" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINT32_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uint32_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uint32_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINT32_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINT32_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint32_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint32_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINT32_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uint32_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINT32_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uint32_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINT32_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint32' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uint32_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint32' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINT32_KW>(""))
            << "end-of-file character finally is understood as the 'uint32' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uint32_kw>(""))
            << "end-of-file character finally is understood as the 'uint32' keyword rule?!?";
    }


    //=====   Uint64   ========================================
    TEST_F(KeywordsFixtureTest, TestUint64Rule)
    {
        const std::vector<std::string> expected_keywords{ "uint64" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINT64_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uint64_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uint64_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINT64_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINT64_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint64_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint64_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINT64_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uint64_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINT64_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uint64_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINT64_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint64' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uint64_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint64' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINT64_KW>(""))
            << "end-of-file character finally is understood as the 'uint64' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uint64_kw>(""))
            << "end-of-file character finally is understood as the 'uint64' keyword rule?!?";
    }


    //=====   Uint8   =========================================
    TEST_F(KeywordsFixtureTest, TestUint8Rule)
    {
        const std::vector<std::string> expected_keywords{ "uint8" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINT8_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uint8_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uint8_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINT8_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINT8_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint8_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uint8_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINT8_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uint8_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINT8_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uint8_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINT8_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint8' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uint8_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'uint8' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINT8_KW>(""))
            << "end-of-file character finally is understood as the 'uint8' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uint8_kw>(""))
            << "end-of-file character finally is understood as the 'uint8' keyword rule?!?";
    }


    //=====   Uints   =========================================
    TEST_F(KeywordsFixtureTest, TestUintsRule)
    {
        const std::vector<std::string> expected_keywords{ "_uint_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UINTS_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Uints_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Uints_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<UINTS_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UINTS_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uints_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Uints_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UINTS_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Uints_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UINTS_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Uints_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UINTS_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_uint_' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Uints_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the '_uint_' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UINTS_KW>(""))
            << "end-of-file character finally is understood as the '_uint_' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Uints_kw>(""))
            << "end-of-file character finally is understood as the '_uint_' keyword rule?!?";
    }


    //=====   Unnamed   =======================================
    TEST_F(KeywordsFixtureTest, TestUnnamedRule)
    {
        const std::vector<std::string> expected_keywords{ "unnamed" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UNNAMED_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Unnamed_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<UNNAMED_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UNNAMED_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Unnamed_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Unnamed_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UNNAMED_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Unnamed_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UNNAMED_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Unnamed_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UNNAMED_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'unnamed' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Unnamed_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'unnamed' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UNNAMED_KW>(""))
            << "end-of-file character finally is understood as the 'unnamed' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Unnamed_kw>(""))
            << "end-of-file character finally is understood as the 'unnamed' keyword rule?!?";
    }


    //=====   Until   =========================================
    TEST_F(KeywordsFixtureTest, TestUntilRule)
    {
        const std::vector<std::string> expected_keywords{ "until" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<UNTIL_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Until_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<UNTIL_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<UNTIL_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Until_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Until_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<UNTIL_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Until_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<UNTIL_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Until_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<UNTIL_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'until' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Until_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'until' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<UNTIL_KW>(""))
            << "end-of-file character finally is understood as the 'until' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Until_kw>(""))
            << "end-of-file character finally is understood as the 'until' keyword rule?!?";
    }


    //=====   Vector   ========================================
    TEST_F(KeywordsFixtureTest, TestVectorRule)
    {
        const std::vector<std::string> expected_keywords{ "vector" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<VECTOR_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<Vector_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<VECTOR_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<VECTOR_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Array_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Array_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<VECTOR_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Vector_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<VECTOR_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Vector_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<VECTOR_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'vector' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Vector_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'vector' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<VECTOR_KW>(""))
            << "end-of-file character finally is understood as the 'vector' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Vector_kw>(""))
            << "end-of-file character finally is understood as the 'vector' keyword rule?!?";
    }


    //=====   Volatile   ======================================
    TEST_F(KeywordsFixtureTest, TestVolatileRule)
    {
        const std::vector<std::string> expected_keywords{ "volatile" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<VOLATILE_KW>(kw));
            ASSERT_FALSE(_fe_parser.parse<Volatile_kw>(kw));  // Notice: at least one space char is mandatory after this keyword
            ASSERT_TRUE(_fe_parser.parse<Volatile_kw>(kw + ' '));

            ASSERT_FALSE(_fe_parser.parse<VOLATILE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<VOLATILE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<Volatile_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<Volatile_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<VOLATILE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<Volatile_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<VOLATILE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<Volatile_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<VOLATILE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'volatile' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<Volatile_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'volatile' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<VOLATILE_KW>(""))
            << "end-of-file character finally is understood as the 'volatile' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<Volatile_kw>(""))
            << "end-of-file character finally is understood as the 'volatile' keyword rule?!?";
    }


    //=====   When   ==========================================
    TEST_F(KeywordsFixtureTest, TestWhenRule)
    {
        const std::vector<std::string> expected_keywords{ "when" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<WHEN_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<When_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<WHEN_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<WHEN_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<When_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<When_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<WHEN_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<When_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<WHEN_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<When_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<WHEN_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'when' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<When_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'when' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<WHEN_KW>(""))
            << "end-of-file character finally is understood as the 'when' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<When_kw>(""))
            << "end-of-file character finally is understood as the 'when' keyword rule?!?";
    }


    //=====   While   =========================================
    TEST_F(KeywordsFixtureTest, TestWhileRule)
    {
        const std::vector<std::string> expected_keywords{ "while" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<WHILE_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<While_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<WHILE_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<WHILE_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<While_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<While_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<WHILE_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<While_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<WHILE_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<While_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<WHILE_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'while' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<While_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'while' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<WHILE_KW>(""))
            << "end-of-file character finally is understood as the 'while' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<While_kw>(""))
            << "end-of-file character finally is understood as the 'while' keyword rule?!?";
    }


    //=====   With   ==========================================
    TEST_F(KeywordsFixtureTest, TestWithRule)
    {
        const std::vector<std::string> expected_keywords{ "with" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<WITH_KW>(kw));
            ASSERT_TRUE(_fe_parser.parse<With_kw>(kw));

            ASSERT_FALSE(_fe_parser.parse<WITH_KW>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<WITH_KW>(std::string("z") + kw));
            ASSERT_FALSE(_fe_parser.parse<With_kw>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<With_kw>(std::string("z") + kw));

            for (char c1 : _spaces) {
                ASSERT_TRUE(_fe_parser.parse<WITH_KW>(kw + c1));
                ASSERT_TRUE(_fe_parser.parse<With_kw>(kw + c1));
            }

            for (char c1 : _spaces)
                for (char c2 : _spaces) {
                    ASSERT_TRUE(_fe_parser.parse<WITH_KW>(kw + c1 + c2));
                    ASSERT_TRUE(_fe_parser.parse<With_kw>(kw + c1 + c2));
                }

            ASSERT_FALSE(_fe_parser.parse<WITH_KW>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'with' keyword?!?", kw + '0');
            ASSERT_FALSE(_fe_parser.parse<With_kw>(kw + '0'))
                << std::format("tested word '{}' finally checks the 'with' keyword rule?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<WITH_KW>(""))
            << "end-of-file character finally is understood as the 'with' keyword?!?";
        ASSERT_FALSE(_fe_parser.parse<With_kw>(""))
            << "end-of-file character finally is understood as the 'with' keyword rule?!?";
    }

}
