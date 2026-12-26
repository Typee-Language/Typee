#pragma once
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
#include "tao/pegtl.hpp"
#include "tao/pegtl/config.hpp"
namespace pegtl = TAO_PEGTL_NAMESPACE;

#include "tao/pegtl/ascii.hpp"
#include "tao/pegtl/pegtl_string.hpp"
#include "tao/pegtl/rules.hpp"

#include "../tlang_grammar_rules.h"
using namespace tlang_rules;


namespace tlang_rules
{
    //=======================================================================
    struct ArrayType : pegtl::seq<Array_kw, ContainedType> {};


    struct AutoType :   pegtl::seq<
                            Auto_kw,
                            In_kw,
                            Spacing0,
                            pegtl::one< '(' >,
                            Spacing0,
                            TypesList,
                            Spacing0,
                            pegtl::one< ')' >,
                            Spacing0
                        > {};


    struct ContainedType :  pegtl::seq<
                                pegtl::one< '<' >,
                                Spacing0,
                                Type,
                                Spacing0,
                                pegtl::one< '>' >,
                                Spacing0
                            > {};


    struct ContainerType :  pegtl::sor<
                                ArrayType,
                                ListType,
                                MapType,
                                SetType,
                                VectorType
                            > {};


    struct FileType : pegtl::seq<File_kw, ContainedType> {};

    // OK
    struct FixedDimension : pegtl::seq<
                                pegtl::one< '[' >,
                                Spacing0,
                                Expression,  // Notice: expression must be of an integer type, with a positive not null value
                                Spacing0,
                                pegtl::one< ']' >,
                                Spacing0
                            > {};

    // OK
    struct FixedDimensions : pegtl::plus<FixedDimension> {};

    // OK
    struct GenericContainerType :   pegtl::seq<
                                        TAO_PEGTL_KEYWORD("_container_"),
                                        pegtl::not_at<NameNextChar>,
                                        Spacing0
                                    > {};

    // OK
    struct GenericScalarType : pegtl::sor<
        pegtl::seq<TAO_PEGTL_KEYWORD("_int_")    , pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_uint_")   , pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_float_")  , pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_numeric_"), pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_str_")    , pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_complex_"), pegtl::not_at<NameNextChar>, Spacing0>,
        pegtl::seq<TAO_PEGTL_KEYWORD("_scalar_") , pegtl::not_at<NameNextChar>, Spacing0>
    > {};


    struct ListType : pegtl::seq<List_kw, pegtl::opt<ContainedType>> {};


    struct MapContainedTypes : pegtl::seq<
                                   pegtl::one< '<' >,
                                   Spacing0,
                                   Type,
                                   Spacing0,
                                   pegtl::one< ',', ':' >,
                                   Spacing0,
                                   Type,
                                   Spacing0,
                                   pegtl::one< '>' >
                               > {};


    struct MapType : pegtl::seq<Map_kw, MapContainedTypes> {};


    struct NotConstType : pegtl::sor<TemplatedType, SimpleType, None_kw> {};

    // OK
    struct ScalarType : pegtl::sor<
                            pegtl::seq<
                                ScalarType_KWs,
                                pegtl::not_at<NameNextChar>,
                                Spacing0
                            >,
                            StringType
                        > {};

    // OK
    struct ScalarType_KWs : pegtl::sor<
                                TAO_PEGTL_KEYWORD("bigint"),
                                TAO_PEGTL_KEYWORD("bool"),
                                TAO_PEGTL_KEYWORD("char16"),
                                TAO_PEGTL_KEYWORD("char"),
                                TAO_PEGTL_KEYWORD("complex32"),
                                TAO_PEGTL_KEYWORD("complex64"),
                                TAO_PEGTL_KEYWORD("complex128"),
                                TAO_PEGTL_KEYWORD("float32"),
                                TAO_PEGTL_KEYWORD("float64"),
                                TAO_PEGTL_KEYWORD("float128"),
                                TAO_PEGTL_KEYWORD("int8"),
                                TAO_PEGTL_KEYWORD("int16"),
                                TAO_PEGTL_KEYWORD("int32"),
                                TAO_PEGTL_KEYWORD("int64"),
                                TAO_PEGTL_KEYWORD("int128"),
                                TAO_PEGTL_KEYWORD("slice"),
                                TAO_PEGTL_KEYWORD("uint8"),
                                TAO_PEGTL_KEYWORD("uint16"),
                                TAO_PEGTL_KEYWORD("uint32"),
                                TAO_PEGTL_KEYWORD("uint64"),
                                TAO_PEGTL_KEYWORD("uint128"),
                                StringType_KWs
                            > {};

    // OK
    struct ScalarTypeOrIdentifier : pegtl::sor<ScalarType_KWs, Identifier> {};


    struct SetType :    pegtl::seq<
                            Set_kw,
                            pegtl::opt<ContainedType>
                        > {};


    struct SimpleType : pegtl::sor<
                            AutoType,
                            pegtl::seq<
                                pegtl::one< '(' >,
                                Spacing0,
                                TypesList,
                                Spacing0,
                                pegtl::one< ')' >
                            >,
                            ContainerType,
                            Enum_kw,
                            FileType,
                            pegtl::seq<
                                ScalarType,
                                pegtl::opt<FixedDimensions>
                            >
                        > {};

    // OK
    struct StringType : pegtl::seq<
                            StringType_KWs,
                            pegtl::not_at<NameNextChar>,
                            Spacing0
                        > {};

    // OK
    struct StringType_KWs : pegtl::sor<
                                TAO_PEGTL_KEYWORD("str16"),
                                TAO_PEGTL_KEYWORD("str")
                            > {};


    struct TemplateConstValSubDecl : pegtl::seq<
                                        Const_kw,
                                        ScalarTypeOrIdentifier,
                                        Spacing1,
                                        Name,
                                        pegtl::opt<
                                            pegtl::seq<
                                                Spacing0,
                                                pegtl::one< '=' >,
                                                Spacing0,
                                                Expression
                                            >
                                        >
                                    > {};

    struct TemplateDecl :   pegtl::seq<
                                Spacing0,
                                TemplateSubDecl,
                                pegtl::star<
                                    Spacing0,
                                    pegtl::one< ',' >,
                                    Spacing0,
                                    TemplateSubDecl
                                >,
                                Spacing0
                            > {};


    struct TemplatedType  : pegtl::seq<
                                Identifier,
                                TemplateDecl,
                                pegtl::opt<FixedDimensions>
                            > {};


    struct TemplateSubDecl : pegtl::sor<
                                 TemplateConstValSubDecl,
                                 TemplateTypenameSubDecl
                             > {};
    

    struct TemplateTypenameSubDecl : pegtl::seq<
                                        Name,
                                        pegtl::opt<
                                            pegtl::seq<
                                                Spacing0,
                                                pegtl::one< '=' >,
                                                Spacing0,
                                                pegtl::sor<
                                                    SimpleType,
                                                    TemplatedType,
                                                    Identifier
                                                >
                                            >
                                        >
                                     > {};


    struct Type   : pegtl::seq<
                        pegtl::sor<
                            None_kw,
                            pegtl::seq<
                                pegtl::opt<Const_kw>,
                                pegtl::sor<SimpleType, TemplatedType, Identifier>
                            >
                        >,
                        Spacing0
                    > {};

    // OK
    struct TypeCasting : pegtl::seq<
                             pegtl::one< '(' >,
                             pegtl::sor<ScalarType_KWs, StringType_KWs, Identifier>,  // Notice: identifier must be an alias to a scalar or string type
                             pegtl::one< ')' >,
                             Spacing0
                         > {};


    struct TypesList  : pegtl::seq<
                            Type,
                            pegtl::star<
                                Spacing0,
                                pegtl::one< ',' >,
                                Spacing0,
                                Type
                            >
                        > {};


    struct VectorType : pegtl::seq<
                            Vector_kw,
                            pegtl::one< '<' >,
                            Spacing0,
                            Type,
                            Spacing0,
                            pegtl::one< '>' >,
                            Spacing0,
                            FixedDimension
                        > {};

}
