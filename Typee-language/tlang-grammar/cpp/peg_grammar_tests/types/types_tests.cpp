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

#include <cctype>
#include <format>
#include <ranges>
#include <string>
#include <vector>

#include "tlang_cpp/front_end/peg_parser/fe_parser.h"   // Notice: have a look to the included paths in the project definition

#include "peg_grammar_rules/tlang_grammar_rules.h"
using namespace tlang_rules;


//===========================================================================
namespace types_rules
{

    //=========================================================
    // Types Rules GTest Fixture
    class TypesFixtureTest : public testing::Test
    {
    private:
        static const int MAX_CHAR_VALUE{ 127 };  // We'll deal with sole ASCII characters, and not with char '\0'.


    protected:
        char _ascii_chars[MAX_CHAR_VALUE];

        TypesFixtureTest()
            : testing::Test()
        {
            std::ranges::copy(std::ranges::views::iota(1, MAX_CHAR_VALUE + 1), _ascii_chars);
        }

        virtual ~TypesFixtureTest()
        {}

        ty_fe::FEParser _fe_parser{ "" };
        std::string _spaces{ " \n\r\t\v\f" };

        inline const bool _is_space(const int c) {
            return _spaces.find(c) != _spaces.npos;
        };

        inline const bool _is_ident_char(const int c) {
            return std::isalnum(c) || c == '_';
        }

        static inline const std::vector<std::string> _scalar_types_names{
             "bigint"     ,
             "bool"      ,
             "char"      ,
             "char16"    ,
             "complex32" ,
             "complex64" ,
             "complex128",
             "float32"   ,
             "float64"   ,
             "float128"  ,
             "int8"      ,
             "int16"     ,
             "int32"     ,
             "int64"     ,
             "int128"    ,
             "slice"     ,
             "uint8"     ,
             "uint16"    ,
             "uint32"    ,
             "uint64"    ,
             "uint128"
        };

        static inline const std::vector<std::string> _string_types_names{
             "str"       ,
             "str16"
        };

    };


    //=====   FixedDimension   ================================
    TEST_F(TypesFixtureTest, TestFixedDimensionRule)
    {
        const std::vector<std::string> exprs{ "some.ident", "10" };

        for (int c{ 0 }; c < 128; ++c) {
            if (c != static_cast<int>('['))
                ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::string{ static_cast<char>(c) }));
        }

        for (int c{ 0 }; c < 128; ++c) {
            ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}", static_cast<char>(c))));
        }

        for (int c{ 0 }; c < 128; ++c) {
            ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}", static_cast<char>(c))));

            for (const char space : _spaces)
                ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}", space, static_cast<char>(c))));
        }

        for (int c{ 0 }; c < 128; ++c) {
            for (const char sp2 : _spaces)
                ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}", static_cast<char>(c), sp2)));

            for (const char sp1 : _spaces) {
                for (const char sp2 : _spaces)
                    ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}", sp1, static_cast<char>(c), sp2)));
            }
        }

        for (int c{ 0 }; c < 128; ++c) {
            const char cc{ static_cast<char>(c) };

            if (_is_ident_char(c)) {
                ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}]", cc)));

                for (const char sp2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}]", cc, sp2)));

                for (const char sp1 : _spaces) {
                    for (const char sp2 : _spaces) {
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, sp2, cc)));
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, cc, sp2)));
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", cc, sp1, sp2)));
                    }
                }
            }
            else {
                ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}]", cc)));

                for (const char sp2 : _spaces)
                    ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}]", cc, sp2)));

                for (const char sp1 : _spaces) {
                    for (const char sp2 : _spaces) {
                        ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, sp2, cc)));
                        ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, cc, sp2)));
                        ASSERT_FALSE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", cc, sp1, sp2)));
                    }
                }
            }

            for (const auto& index : exprs) {
                ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}]", index)));

                for (const char sp2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}]", index, sp2)));

                for (const char sp1 : _spaces) {
                    for (const char sp2 : _spaces) {
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, sp2, index)));
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", sp1, index, sp2)));
                        ASSERT_TRUE(_fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", index, sp1, sp2)));
                    }
                }

                const bool index_is_integer{ static_cast<bool>(std::isdigit(index[0])) };
                for (int c{ 0 }; c < 128; ++c) {
                    const char cc{ static_cast<char>(c) };

                    const bool is_digit{ static_cast<bool>(std::isdigit(c)) };
                    const bool is_space{ _is_space(c) };

                    if (index_is_integer) {
                        const bool is_valid_numchar{ is_digit || is_space || cc == ']' };
                        const bool is_valid_identchar{ _is_ident_char(c) };

                        ASSERT_EQ(
                            _fe_parser.parse<FixedDimension>(std::format("[{}{}]", index, cc)),
                            is_valid_numchar
                        ) << std::format("faulty char '{}' ({})", cc, c);

                        ASSERT_EQ(
                            _fe_parser.parse<FixedDimension>(std::format("[{}{}]", cc, index)),
                            _is_ident_char(c) || is_space
                        ) << std::format("faulty char '{}' ({})", cc, c);

                        for (const char sp2 : _spaces) {
                            ASSERT_EQ(
                                _fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", index, cc, sp2)),
                                is_valid_numchar
                            ) << std::format("faulty char '{}' ({})", cc, c);

                            ASSERT_EQ(
                                _fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", cc, index, sp2)),
                                is_valid_identchar || is_space
                            ) << std::format("faulty char '{}' ({})", cc, c);
                        }

                        for (const char sp1 : _spaces) {
                            for (const char sp2 : _spaces) {
                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, sp2, index, cc)),
                                    is_valid_numchar
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, index, cc, sp2)),
                                    is_valid_numchar
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", index, cc, sp1, sp2)),
                                    is_valid_numchar
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, sp2, cc, index)),
                                    is_valid_identchar || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, cc, index, sp2)),
                                    is_valid_identchar || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", cc, index, sp1, sp2)),
                                    is_valid_identchar || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);
                            }
                        }
                    }
                    else {
                        // so, index is an identifier
                        const bool is_valid_firstchar{ std::isalpha(c) || c == '_' || is_space };
                        const bool is_valid_lastchar{ std::isalnum(c) || c == '_' || is_space || cc == ']' };

                        ASSERT_EQ(
                            _fe_parser.parse<FixedDimension>(std::format("[{}{}]", index, cc)),
                            is_valid_lastchar  //_is_ident_char(c) || is_space
                        ) << std::format("faulty char '{}' ({})", cc, c);

                        ASSERT_EQ(
                            _fe_parser.parse<FixedDimension>(std::format("[{}{}]", cc, index)),
                            is_valid_firstchar
                        ) << std::format("faulty char '{}' ({})", cc, c);

                        for (const char sp2 : _spaces) {
                            ASSERT_EQ(
                                _fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", index, cc, sp2)),
                                is_valid_lastchar  //_is_ident_char(c) || is_space
                            ) << std::format("faulty char '{}' ({})", cc, c);

                            ASSERT_EQ(
                                _fe_parser.parse<FixedDimension>(std::format("[{}{}{}]", cc, index, sp2)),
                                is_valid_firstchar
                            ) << std::format("faulty char '{}' ({})", cc, c);
                        }

                        for (const char sp1 : _spaces) {
                            for (const char sp2 : _spaces) {
                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, sp2, index, cc)),
                                    is_valid_lastchar  //_is_ident_char(c) || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, index, cc, sp2)),
                                    is_valid_lastchar  //_is_ident_char(c) || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", index, cc, sp1, sp2)),
                                    is_valid_lastchar  //_is_ident_char(c) || is_space
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, sp2, cc, index)),
                                    is_valid_firstchar
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", sp1, cc, index, sp2)),
                                    is_valid_firstchar
                                ) << std::format("faulty char '{}' ({})", cc, c);

                                ASSERT_EQ(
                                    _fe_parser.parse<FixedDimension>(std::format("[{}{}{}{}]", cc, index, sp1, sp2)),
                                    is_valid_firstchar
                                ) << std::format("faulty char '{}' ({})", cc, c);
                            }
                        }
                    }
                }
            }
        }
    }


    //======   FixedDimensions   ==============================
    TEST_F(TypesFixtureTest, TestFixedDimensionsRule)  // notice the plural there
    {
        const std::vector<std::string> dimensions{ "[some.ident]", "[10]", "[3]" };

        // Notice: we don't test erroneous dimensions here - they are tested in TestFixedDimensionRule

        for (int c{ 0 }; c < 128; ++c) {
            const char cc{ static_cast<char>(c) };
            for (const auto& dim : dimensions) {
                std::string tested_str{ std::format("{}{}", dim, cc) };
                ASSERT_TRUE(_fe_parser.parse<FixedDimension>(tested_str));
            }
        }

        std::string tested_dimensions{};
        for (int i{ 0 }; i < 3; ++i) {
            tested_dimensions += dimensions[i];
            ASSERT_TRUE(_fe_parser.parse<FixedDimension>(tested_dimensions));
        }

        tested_dimensions.clear();
        for (int i{ 0 }; i < 3; ++i) {
            tested_dimensions += dimensions[i];
            for (const char sp : _spaces) {
                tested_dimensions += sp;
                ASSERT_TRUE(_fe_parser.parse<FixedDimension>(tested_dimensions));
            }
        }
    }


    //======   GenericContainerType   =========================
    TEST_F(TypesFixtureTest, TestGenericContainerTypeRule)
    {
        const std::vector<std::string> expected_keywords{ "_container_" };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<GenericContainerType>(kw));

            ASSERT_FALSE(_fe_parser.parse<GenericContainerType>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<GenericContainerType>(std::string("z") + kw));

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<GenericContainerType>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<GenericContainerType>(kw + c1 + c2));

            ASSERT_FALSE(_fe_parser.parse<GenericContainerType>(kw + '0'))
                << std::format("tested word '{}' finally checks a GenericContainerType keyword?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<GenericContainerType>(""))
            << "end-of-file character finally is understood as the GenericContainerType keyword?!?";
    }


    //=====   GenericScalarType   =============================
    TEST_F(TypesFixtureTest, TestGenericScalarTypeRule)
    {
        const std::vector<std::string> expected_keywords{
            "_int_"    ,
            "_uint_"   ,
            "_float_"  ,
            "_numeric_",
            "_str_"    ,
            "_complex_",
            "_scalar_"
        };

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<GenericScalarType>(kw));

            ASSERT_FALSE(_fe_parser.parse<GenericScalarType>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<GenericScalarType>(std::string("z") + kw));

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<GenericScalarType>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<GenericScalarType>(kw + c1 + c2));

            ASSERT_FALSE(_fe_parser.parse<GenericScalarType>(kw + '0'))
                << std::format("tested word '{}' finally checks a GenericScalarType keyword?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<GenericScalarType>(""))
            << "end-of-file character finally is understood as the GenericScalarType keyword?!?";
    }


    //=====   ScalarTypeOrIdentifier   ========================
    TEST_F(TypesFixtureTest, TestScalarTypeOrIdentifierRule)
    {
        std::vector<std::string> expected_keywords{ TypesFixtureTest::_scalar_types_names };
        expected_keywords.push_back("some_ident");
        expected_keywords.push_back("_some.dotted_.ident_012");
        expected_keywords.push_back("float64_c.ident_012");

        for (const auto& kw : expected_keywords) {
            ASSERT_TRUE(_fe_parser.parse<ScalarTypeOrIdentifier>(kw)) << std::format("--> '{}'", kw);

            ASSERT_FALSE(_fe_parser.parse<ScalarTypeOrIdentifier>(std::string(" ") + kw));
            ASSERT_TRUE(_fe_parser.parse<ScalarTypeOrIdentifier>(std::string("z") + kw));  // Notice: 'z' + any scalar type name is an acceptable identifier

            for (char c1 : _spaces)
                ASSERT_TRUE(_fe_parser.parse<ScalarTypeOrIdentifier>(kw + c1));

            for (char c1 : _spaces)
                for (char c2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<ScalarTypeOrIdentifier>(kw + c1 + c2));

            ASSERT_TRUE(_fe_parser.parse<ScalarTypeOrIdentifier>(kw + '0')) // Notice: any scalar type + cahrs or digits is an acceptable identifier
                << std::format("tested word '{}' finally does not checks a ScalarTypeOrIdentifier keyword?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ScalarTypeOrIdentifier>(""))
            << "end-of-file character finally is understood as the ScalarTypeOrIdentifier keyword?!?";
    }


    //=====   ScalarType_KWs   ================================
    TEST_F(TypesFixtureTest, TestScalarType_KWsRule)
    {
        for (const auto& kw : _scalar_types_names) {
            ASSERT_TRUE(_fe_parser.parse<ScalarType>(kw));

            ASSERT_FALSE(_fe_parser.parse<ScalarType>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<ScalarType>(std::string("z") + kw));

            for (char c : _ascii_chars)
                ASSERT_EQ(_fe_parser.parse<ScalarType>(kw + c), !std::isalnum(c) && c != '_');

            for (char c1 : _spaces)
                for (char c2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<ScalarType>(kw + c1 + c2));

            ASSERT_FALSE(_fe_parser.parse<ScalarType>(kw + '0'))
                << std::format("tested word '{}' finally checks as a ScalarType keyword?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<ScalarType>(""))
            << "end-of-file character finally is understood as the ScalarType keyword?!?";
    }


    //=====   StringType_KWs   ================================
    TEST_F(TypesFixtureTest, TestStringType_KWsRule)
    {
        for (const auto& kw : _string_types_names) {
            ASSERT_TRUE(_fe_parser.parse<StringType>(kw));

            ASSERT_FALSE(_fe_parser.parse<StringType>(std::string(" ") + kw));
            ASSERT_FALSE(_fe_parser.parse<StringType>(std::string("z") + kw));

            for (char c : _ascii_chars)
                ASSERT_EQ(_fe_parser.parse<StringType>(kw + c), !std::isalnum(c) && c != '_');

            for (char c1 : _spaces)
                for (char c2 : _spaces)
                    ASSERT_TRUE(_fe_parser.parse<StringType>(kw + c1 + c2));

            ASSERT_FALSE(_fe_parser.parse<StringType>(kw + '0'))
                << std::format("tested word '{}' finally checks a StringType keyword?!?", kw + '0');
        }

        ASSERT_FALSE(_fe_parser.parse<StringType>(""))
            << "end-of-file character finally is understood as the StringType keyword?!?";
    }


    //=====   TemplateConstValSubDecl   =======================
    TEST_F(TypesFixtureTest, TestTemplateConstValSubDeclRule)
    {
        const std::vector<std::string> exprs           { "10"    , "MAX_VAL"       };
        const std::vector<std::string> type_identifiers{ "T"     , "int128plus"    };
        const std::vector<std::string> typenames       { "uint32", "int64c.type_t" };

        std::string tested_code;

        for (std::string type_ident : type_identifiers) {
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(type_ident))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", type_ident);
        }
        ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>("0"));
        ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>("."));

        for (std::string type_name : typenames) {
            tested_code = std::format("const {} Val", type_name);
            ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is not validated as a const declaration of a template argument.", tested_code);

            tested_code = std::format("const . {} Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}, Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const{} Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const typename declaration of a template argument?!?", tested_code);

            tested_code = std::format("const{}Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}.Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);
            tested_code = std::format("const {} .Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(tested_code))
                << std::format("'{}' finally is validated as a const declaration of a template argument?!?", tested_code);

            for (const auto& expr : exprs) {
                ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val = {}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val= {}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val ={}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val={}", type_name, expr)));

                // Notice: next code text is faulty but has not to be detected as such with this grammar rule
                //         --> it will be on the next checked rule during syntax checking
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val {} ", type_name, expr)));
            }

            // Notice: next code texts are faulty but have not to be detected as such with this grammar rule
            //         --> they will be on the next checked rule during syntax checking
            ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val = ", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val= ", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val =", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateConstValSubDecl>(std::format("const {} Val=", type_name)));
        }

        ASSERT_FALSE(_fe_parser.parse<TemplateConstValSubDecl>(""))
            << "end-of-file character finally is understood as the declaration of a const value template argument?!?";
    }


    //=====   TemplateSubDecl   ===============================
    TEST_F(TypesFixtureTest, TestTemplateSubDeclRule)
    {
        const std::vector<std::string> exprs            { "10"           , "MAX_VAL"              };
        const std::vector<std::string> simple_types     { "complex64"    , "bigint"               };
        const std::vector<std::string> templated_types  { "array<uint16>", "map<K=uint32, V=str>" };
        const std::vector<std::string> type_identifiers { "T"            , "int128plus"           };
        const std::vector<std::string> typenames        { "uint32"       , "int64c.type_t"        };

        std::string tested_code;

        for (std::string type_ident : type_identifiers) {
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(type_ident))
                << std::format("'{}' is not validated as a template argument?!?", type_ident);
        }
        ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>("0"));
        ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>("."));

        for (std::string type_name : typenames) {
            tested_code = std::format("const {} Val", type_name);
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is not validated as a const declaration of a template argument.", tested_code);

            tested_code = std::format("const . {} Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}, Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const{} Val", type_name);  // Notice: will later fail on "Val"
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const typename declaration of a template argument?!?", tested_code);

            tested_code = std::format("const{}Val", type_name);  // Notice: considered as a valid template typename, might later fail during parsing
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);

            tested_code = std::format("const {}.Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' is finally validated as a const declaration of a template argument?!?", tested_code);
            tested_code = std::format("const {} .Val", type_name);
            ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(tested_code))
                << std::format("'{}' finally is validated as a const declaration of a template argument?!?", tested_code);

            for (const auto& expr : exprs) {
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val = {}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val= {}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val ={}", type_name, expr)));
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val={}", type_name, expr)));

                // Notice: next code text is faulty but has not to be detected as such with this grammar rule
                //         --> it will be on the next checked rule during syntax checking
                ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val {} ", type_name, expr)));
            }

            // Notice: next code texts are faulty but have not to be detected as such with this grammar rule
            //         --> they will be on the next checked rule during syntax checking
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val = ", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val= ", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val =", type_name)));
            ASSERT_TRUE(_fe_parser.parse<TemplateSubDecl>(std::format("const {} Val=", type_name)));
        }

        for (const std::string& type_ident : type_identifiers) {
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident))
                << std::format("'{}' is not validated as a typename declaration of a template argument?!?", type_ident);
        }

        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("0"));
        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("."));
        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("const"));

        for (const std::string& type_name : typenames) {
            ASSERT_EQ(
                _fe_parser.parse<TemplateTypenameSubDecl>(type_name),
                type_name == "int64c.type_t"  // Notice: this is a faulty text, but the error will be later detected on the unconsumed dot
            )
                << std::format("'{}' is finally validated as a typename declaration of a template argument?!?", type_name);
        }

        for (const std::string& type_ident : type_identifiers) {
            ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("\n{}", type_ident)));
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident));
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + '.');    // Notice: faulty on the dot, later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + ' ');
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + " =");   // Notice: faulty on '=', later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + "=");    // Notice: faulty on the dot, later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + "=\t");  // Notice: faulty on the dot, later detected

            for (const std::string& simple_typename : simple_types) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, simple_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, simple_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}", type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}", type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}={}", type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=//\n{}", type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=/{}", type_ident, simple_typename))); // Notice: will be later detected faulty on the slash
            }

            for (const std::string& templ_typename : templated_types) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, templ_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, templ_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=//\n{}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=;{}", type_ident, templ_typename))); // Notice: will be later detected faulty on the 'slash';'
            }

            for (const std::string& templ_typename : typenames) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, templ_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, templ_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=/*\n*/{}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=.{}", type_ident, templ_typename))); // Notice: will be later detected faulty on the 'slash'.'
            }
        }

        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>(""))
            << "end-of-file character finally is understood as the declaration of a typename template argument?!?";
        ASSERT_FALSE(_fe_parser.parse<TemplateSubDecl>(""))
            << "end-of-file character finally is understood as the declaration of a template argument?!?";
    }


    //=====   TemplateTypenameSubDecl   =======================
    TEST_F(TypesFixtureTest, TestTemplateTypenameSubDeclRule)
    {
        const std::vector<std::string> exprs            { "10"           , "MAX_VAL"              };
        const std::vector<std::string> simple_types     { "complex64"    , "bigint"               };
        const std::vector<std::string> templated_types  { "array<uint16>", "map<K=uint32, V=str>" };
        const std::vector<std::string> type_identifiers { "T"            , "int128plus"           };
        const std::vector<std::string> typenames        { "uint32"       , "int64c.type_t"        };

        std::string tested_code;

        for (const std::string& type_ident : type_identifiers) {
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident))
                << std::format("'{}' is not validated as a typename declaration of a template argument?!?", type_ident);
        }

        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("0"));
        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("."));
        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>("const"));

        for (const std::string& type_name : typenames) {
            ASSERT_EQ(
                _fe_parser.parse<TemplateTypenameSubDecl>(type_name),
                type_name == "int64c.type_t"  // Notice: this is a faulty text, but the error will be later detected on the unconsumed dot
            )
                << std::format("'{}' is finally validated as a typename declaration of a template argument?!?", type_name);
        }

        for (const std::string& type_ident : type_identifiers) {
            ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("\n{}", type_ident)));
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident));
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + '.');    // Notice: faulty on the dot, later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + ' ');
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + " =");   // Notice: faulty on '=', later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + "=");    // Notice: faulty on the dot, later detected
            ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(type_ident) + "=\t");  // Notice: faulty on the dot, later detected

            for (const std::string& simple_typename : simple_types) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, simple_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, simple_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}" , type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}" , type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}={}"  , type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=//\n{}", type_ident, simple_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=/{}", type_ident, simple_typename))); // Notice: will be later detected faulty on the slash
            }

            for (const std::string& templ_typename : templated_types) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, templ_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, templ_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=//\n{}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=;{}", type_ident, templ_typename))); // Notice: will be later detected faulty on the 'slash';'
            }

            for (const std::string& templ_typename : typenames) {
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} = {}", type_ident, templ_typename)))
                    << std::format("'{} = {}' is not validated as a normal typename template argument", type_ident, templ_typename);
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}= {}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{} ={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}={}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=/*\n*/{}", type_ident, templ_typename)));
                ASSERT_TRUE(_fe_parser.parse<TemplateTypenameSubDecl>(std::format("{}=.{}", type_ident, templ_typename))); // Notice: will be later detected faulty on the 'slash'.'
            }
        }

        ASSERT_FALSE(_fe_parser.parse<TemplateTypenameSubDecl>(""))
            << "end-of-file character finally is understood as the declaration of a typename template argument?!?";
    }


    //=====   TypeCasting   ===================================
    TEST_F(TypesFixtureTest, TestTypeCastingRule)
    {
        std::vector<std::string> expected_typenames{ TypesFixtureTest::_scalar_types_names };
        expected_typenames.push_back("some_ident");
        expected_typenames.push_back("_some.dotted_.ident012");

        for (int c{ 0 }; c < 128; ++c)
            if (c != '(')
                ASSERT_FALSE(_fe_parser.parse<TypeCasting>(std::string{ static_cast<char>(c) }));

        ASSERT_FALSE(_fe_parser.parse<TypeCasting>("("));
        ASSERT_FALSE(_fe_parser.parse<TypeCasting>("()"));

        for (int c{ 0 }; c < 128; ++c) {
            const char cc{ static_cast<char>(c) };
            ASSERT_FALSE(_fe_parser.parse<TypeCasting>(std::format("({}", cc)));
            ASSERT_EQ(_fe_parser.parse<TypeCasting>(std::format("({})", cc)), static_cast<bool>(std::isalpha(c)) || cc == '_')
                << std::format("'({})' error detected on char '{}' ({})", cc, cc, c);
        }

        for (const auto& tn : expected_typenames) {
            ASSERT_TRUE(_fe_parser.parse<TypeCasting>(std::format("({})", tn)));

            for (int c{ 0 }; c < 128; ++c) {
                const char cc{ static_cast<char>(c) };
                const std::string tested_typename{ std::format("{}{}", tn, cc) };

                ASSERT_EQ(
                    _fe_parser.parse<TypeCasting>(std::format("({}{}", tested_typename, cc)),
                    cc == ')'
                ) << std::format("'({}' error detected on char '{}' ({})", tested_typename, cc, c);

                ASSERT_EQ(
                    _fe_parser.parse<TypeCasting>(std::format("({}{})", tested_typename, cc)),
                    static_cast<bool>(std::isalnum(c)) || cc == '_' || cc == ')'
                ) << std::format("'({})' error detected on char '{}' ({})", tested_typename, cc, c);
            }
        }
    }

}
