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

#include "tao/pegtl/pegtl_string.hpp"
#include "tao/pegtl/rules.hpp"

#include "../tlang_grammar_rules.h"
using namespace tlang_rules;


namespace tlang_rules
{
    //=======================================================================
    //-----   The Reserved Words   ------------------------------------------
    struct ABSTRACT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("abstract"), pegtl::not_at<NameNextChar>> {};

    struct ALL_KW : pegtl::seq<TAO_PEGTL_KEYWORD("all"), pegtl::not_at<NameNextChar>> {};

    struct AND_KW : pegtl::seq<TAO_PEGTL_KEYWORD("and"), pegtl::not_at<NameNextChar>> {};

    struct ARRAY_KW : pegtl::seq<TAO_PEGTL_KEYWORD("array"), pegtl::not_at<NameNextChar>> {};

    struct AS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("as"), pegtl::not_at<NameNextChar>> {};

    struct ASSERT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("assert"), pegtl::not_at<NameNextChar>> {};

    struct AUTO_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("?"), TAO_PEGTL_KEYWORD("type")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct BIGINT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("bigint"), pegtl::not_at<NameNextChar>> {};

    struct BOOL_KW : pegtl::seq<TAO_PEGTL_KEYWORD("bool"), pegtl::not_at<NameNextChar>> {};

    struct BREAK_KW : pegtl::seq<TAO_PEGTL_KEYWORD("break"), pegtl::not_at<NameNextChar>> {};

    struct BUT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("but"), pegtl::not_at<NameNextChar>> {};

    struct CASE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("case"), pegtl::not_at<NameNextChar>> {};

    struct CAST_KW : pegtl::seq<TAO_PEGTL_KEYWORD("cast"), pegtl::not_at<NameNextChar>> {};

    struct CHAR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("char"), pegtl::not_at<NameNextChar>> {};

    struct CHAR16_KW : pegtl::seq<TAO_PEGTL_KEYWORD("char16"), pegtl::not_at<NameNextChar>> {};

    struct CLASS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("class"), pegtl::not_at<NameNextChar>> {};

    struct COMPLEX128_KW : pegtl::seq<TAO_PEGTL_KEYWORD("complex128"), pegtl::not_at<NameNextChar>> {};

    struct COMPLEX32_KW : pegtl::seq<TAO_PEGTL_KEYWORD("complex32"), pegtl::not_at<NameNextChar>> {};

    struct COMPLEX64_KW : pegtl::seq<TAO_PEGTL_KEYWORD("complex64"), pegtl::not_at<NameNextChar>> {};

    struct COMPLEXS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_complex_"), pegtl::not_at<NameNextChar>> {};

    struct CONST_KW : pegtl::seq<TAO_PEGTL_KEYWORD("const"), pegtl::not_at<NameNextChar>> {};

    struct CONTAINERS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_container_"), pegtl::not_at<NameNextChar>> {};

    struct CONTINUE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("continue"), pegtl::not_at<NameNextChar>> {};

    struct DELETE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("del"), pegtl::not_at<NameNextChar>> {};

    struct ELLIPSIS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("..."), pegtl::not_at<NameNextChar>> {};

    struct ELSE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("else"), pegtl::not_at<NameNextChar>> {};

    struct ELSEIF_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("elseif"), TAO_PEGTL_KEYWORD("elsif"), TAO_PEGTL_KEYWORD("elif")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct EMBED_KW : pegtl::seq<TAO_PEGTL_KEYWORD("embed"), pegtl::not_at<NameNextChar>> {};

    struct ENSURE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("ensure"), pegtl::not_at<NameNextChar>> {};

    struct ENUM_KW : pegtl::seq<TAO_PEGTL_KEYWORD("enum"), pegtl::not_at<NameNextChar>> {};

    struct EXCEPT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("except"), pegtl::not_at<NameNextChar>> {};

    struct EXCEPTION_KW : pegtl::seq<TAO_PEGTL_KEYWORD("exception"), pegtl::not_at<NameNextChar>> {};

    struct EXCLUDE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("exclude"), pegtl::not_at<NameNextChar>> {};

    struct EXIT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("exit"), pegtl::not_at<NameNextChar>> {};

    struct FALSE_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("false"), TAO_PEGTL_KEYWORD("False")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct FILE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("file"), pegtl::not_at<NameNextChar>> {};

    struct FINAL_KW : pegtl::seq<TAO_PEGTL_KEYWORD("final"), pegtl::not_at<NameNextChar>> {};

    struct FINALLY_KW : pegtl::seq<TAO_PEGTL_KEYWORD("finally"), pegtl::not_at<NameNextChar>> {};

    struct FLOAT128_KW : pegtl::seq<TAO_PEGTL_KEYWORD("float128"), pegtl::not_at<NameNextChar>> {};

    struct FLOAT32_KW : pegtl::seq<TAO_PEGTL_KEYWORD("float132"), pegtl::not_at<NameNextChar>> {};

    struct FLOAT64_KW : pegtl::seq<TAO_PEGTL_KEYWORD("float64"), pegtl::not_at<NameNextChar>> {};

    struct FLOATS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_float_"), pegtl::not_at<NameNextChar>> {};

    struct FOR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("for"), pegtl::not_at<NameNextChar>> {};

    struct FOREVER_KW : pegtl::seq<TAO_PEGTL_KEYWORD("forever"), pegtl::not_at<NameNextChar>> {};

    struct FORWARD_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("forward"), TAO_PEGTL_KEYWORD("fwd")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct FROM_KW : pegtl::seq<TAO_PEGTL_KEYWORD("from"), pegtl::not_at<NameNextChar>> {};

    struct HIDDEN_KW : pegtl::seq<TAO_PEGTL_KEYWORD("hidden"), pegtl::not_at<NameNextChar>> {};

    struct IF_KW : pegtl::seq<TAO_PEGTL_KEYWORD("if"), pegtl::not_at<NameNextChar>> {};

    struct IMPLEMENTS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("implements"), pegtl::not_at<NameNextChar>> {};

    struct IMPORT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("import"), pegtl::not_at<NameNextChar>> {};

    struct IN_KW : pegtl::seq<TAO_PEGTL_KEYWORD("in"), pegtl::not_at<NameNextChar>> {};

    struct INT128_KW : pegtl::seq<TAO_PEGTL_KEYWORD("int128"), pegtl::not_at<NameNextChar>> {};

    struct INT16_KW : pegtl::seq<TAO_PEGTL_KEYWORD("int16"), pegtl::not_at<NameNextChar>> {};

    struct INT32_KW : pegtl::seq<TAO_PEGTL_KEYWORD("int128"), pegtl::not_at<NameNextChar>> {};

    struct INT64_KW : pegtl::seq<TAO_PEGTL_KEYWORD("int64"), pegtl::not_at<NameNextChar>> {};

    struct INT8_KW : pegtl::seq<TAO_PEGTL_KEYWORD("int8"), pegtl::not_at<NameNextChar>> {};

    struct INTS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_int_"), pegtl::not_at<NameNextChar>> {};

    struct IS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("is"), pegtl::not_at<NameNextChar>> {};

    struct LAMBDA_KW : pegtl::seq<TAO_PEGTL_KEYWORD("lambda"), pegtl::not_at<NameNextChar>> {};

    struct LIST_KW : pegtl::seq<TAO_PEGTL_KEYWORD("list"), pegtl::not_at<NameNextChar>> {};

    struct LOCAL_KW : pegtl::seq<TAO_PEGTL_KEYWORD("local"), pegtl::not_at<NameNextChar>> {};

    struct MAP_KW : pegtl::seq<TAO_PEGTL_KEYWORD("map"), pegtl::not_at<NameNextChar>> {};

    struct ME_KW : pegtl::seq<TAO_PEGTL_KEYWORD("me"), pegtl::not_at<NameNextChar>> {};

    struct NONE_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("none"), TAO_PEGTL_KEYWORD("None"), TAO_PEGTL_KEYWORD("NONE")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct NOP_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("nop"), TAO_PEGTL_KEYWORD("pass")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct NOT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("not"), pegtl::not_at<NameNextChar>> {};

    struct NUMERICS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_numeric_"), pegtl::not_at<NameNextChar>> {};

    struct OPERATOR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("operator"), pegtl::not_at<NameNextChar>> {};

    struct OR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("or"), pegtl::not_at<NameNextChar>> {};

    struct OTHERWISE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("otherwise"), pegtl::not_at<NameNextChar>> {};

    struct PRINT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("print"), pegtl::not_at<NameNextChar>> {};

    struct PRIVATE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("private"), pegtl::not_at<NameNextChar>> {};

    struct PROPERTY_KW : pegtl::seq<TAO_PEGTL_KEYWORD("property"), pegtl::not_at<NameNextChar>> {};

    struct PROTECTED_KW : pegtl::seq<TAO_PEGTL_KEYWORD("protected"), pegtl::not_at<NameNextChar>> {};

    struct PUBLIC_KW : pegtl::seq<TAO_PEGTL_KEYWORD("public"), pegtl::not_at<NameNextChar>> {};

    struct RAISE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("raise"), pegtl::not_at<NameNextChar>> {};

    struct REPEAT_KW : pegtl::seq<TAO_PEGTL_KEYWORD("repeat"), pegtl::not_at<NameNextChar>> {};

    struct REQUIRE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("require"), pegtl::not_at<NameNextChar>> {};

    struct RETURN_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("return"), TAO_PEGTL_KEYWORD("ret")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct SCALARS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_scalar_"), pegtl::not_at<NameNextChar>> {};

    struct SET_KW : pegtl::seq<TAO_PEGTL_KEYWORD("set"), pegtl::not_at<NameNextChar>> {};

    struct SLICE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("slice"), pegtl::not_at<NameNextChar>> {};

    struct STATIC_KW : pegtl::seq<TAO_PEGTL_KEYWORD("static"), pegtl::not_at<NameNextChar>> {};

    struct STR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("str"), pegtl::not_at<NameNextChar>> {};

    struct STR16_KW : pegtl::seq<TAO_PEGTL_KEYWORD("str16"), pegtl::not_at<NameNextChar>> {};

    struct STRS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_str_"), pegtl::not_at<NameNextChar>> {};

    struct SWITCH_KW : pegtl::seq<TAO_PEGTL_KEYWORD("switch"), pegtl::not_at<NameNextChar>> {};

    struct TODO_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("todo"), TAO_PEGTL_KEYWORD("TODO")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct TRUE_KW : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("true"), TAO_PEGTL_KEYWORD("True")>,
        pegtl::not_at<NameNextChar>
    > {};

    struct TRY_KW : pegtl::seq<TAO_PEGTL_KEYWORD("try"), pegtl::not_at<NameNextChar>> {};

    struct TYPE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("type"), pegtl::not_at<NameNextChar>> {};

    struct UINT128_KW : pegtl::seq<TAO_PEGTL_KEYWORD("uint128"), pegtl::not_at<NameNextChar>> {};

    struct UINT16_KW : pegtl::seq<TAO_PEGTL_KEYWORD("uint16"), pegtl::not_at<NameNextChar>> {};

    struct UINT32_KW : pegtl::seq<TAO_PEGTL_KEYWORD("uint32"), pegtl::not_at<NameNextChar>> {};

    struct UINT64_KW : pegtl::seq<TAO_PEGTL_KEYWORD("uint64"), pegtl::not_at<NameNextChar>> {};

    struct UINT8_KW : pegtl::seq<TAO_PEGTL_KEYWORD("uint8"), pegtl::not_at<NameNextChar>> {};

    struct UINTS_KW : pegtl::seq<TAO_PEGTL_KEYWORD("_uint_"), pegtl::not_at<NameNextChar>> {};

    struct UNNAMED_KW : pegtl::seq<TAO_PEGTL_KEYWORD("unnamed"), pegtl::not_at<NameNextChar>> {};

    struct UNTIL_KW : pegtl::seq<TAO_PEGTL_KEYWORD("until"), pegtl::not_at<NameNextChar>> {};

    struct VECTOR_KW : pegtl::seq<TAO_PEGTL_KEYWORD("vector"), pegtl::not_at<NameNextChar>> {};

    struct VOLATILE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("volatile"), pegtl::not_at<NameNextChar>> {};

    struct WHEN_KW : pegtl::seq<TAO_PEGTL_KEYWORD("when"), pegtl::not_at<NameNextChar>> {};

    struct WHILE_KW : pegtl::seq<TAO_PEGTL_KEYWORD("while"), pegtl::not_at<NameNextChar>> {};

    struct WITH_KW : pegtl::seq<TAO_PEGTL_KEYWORD("with"), pegtl::not_at<NameNextChar>> {};



    struct ReservedWords : pegtl::sor<
        ABSTRACT_KW,
        ALL_KW,
        AND_KW,
        ARRAY_KW,
        AS_KW,
        ASSERT_KW,
        AUTO_KW,
        BIGINT_KW,
        BOOL_KW,
        BREAK_KW,
        BUT_KW,
        CASE_KW,
        CAST_KW,
        CHAR_KW,
        CHAR16_KW,
        CLASS_KW,
        COMPLEX128_KW,
        COMPLEX32_KW,
        COMPLEX64_KW,
        COMPLEXS_KW,
        CONST_KW,
        CONTAINERS_KW,
        CONTINUE_KW,
        DELETE_KW,
        ELLIPSIS_KW,
        ELSE_KW,
        ELSEIF_KW,
        EMBED_KW,
        ENSURE_KW,
        ENUM_KW,
        EXCEPT_KW,
        EXCEPTION_KW,
        EXCLUDE_KW,
        EXIT_KW,
        FALSE_KW,
        FILE_KW,
        FINAL_KW,
        FINALLY_KW,
        FLOAT128_KW,
        FLOAT32_KW,
        FLOAT64_KW,
        FLOATS_KW,
        FOR_KW,
        FOREVER_KW,
        FORWARD_KW,
        FROM_KW,
        HIDDEN_KW,
        IF_KW,
        IMPLEMENTS_KW,
        IMPORT_KW,
        IN_KW,
        INT128_KW,
        INT16_KW,
        INT32_KW,
        INT64_KW,
        INT8_KW,
        INTS_KW,
        IS_KW,
        LAMBDA_KW,
        LIST_KW,
        LOCAL_KW,
        MAP_KW,
        ME_KW,
        NONE_KW,
        NOP_KW,
        NOT_KW,
        NUMERICS_KW,
        OPERATOR_KW,
        OR_KW,
        OTHERWISE_KW,
        PRINT_KW,
        PRIVATE_KW,
        PROPERTY_KW,
        PROTECTED_KW,
        PUBLIC_KW,
        RAISE_KW,
        REPEAT_KW,
        REQUIRE_KW,
        RETURN_KW,
        SCALARS_KW,
        SET_KW,
        SLICE_KW,
        STATIC_KW,
        STR_KW,
        STR16_KW,
        STRS_KW,
        SWITCH_KW,
        TODO_KW,
        TRUE_KW,
        TRY_KW,
        TYPE_KW,
        UINT128_KW,
        UINT16_KW,
        UINT32_KW,
        UINT64_KW,
        UINT8_KW,
        UINTS_KW,
        UNNAMED_KW,
        UNTIL_KW,
        VECTOR_KW,
        VOLATILE_KW,
        WHEN_KW,
        WHILE_KW,
        WITH_KW
    > {};


    //-----   The Associated Rules   ----------------------------------------
    struct Abstract_kw : pegtl::seq<ABSTRACT_KW, Spacing1> {};

    struct All_kw : pegtl::seq<ALL_KW, Spacing1> {};

    struct And_kw : pegtl::seq<AND_KW, Spacing1> {};

    struct Array_kw : pegtl::seq<ARRAY_KW, Spacing0> {};

    struct As_kw : pegtl::seq<AS_KW, Spacing1> {};

    struct Assert_kw : pegtl::seq<ASSERT_KW, Spacing1> {};

    struct Auto_kw : pegtl::seq<AUTO_KW, Spacing1> {};

    struct Bigint_kw : pegtl::seq<BIGINT_KW, Spacing1> {};

    struct Bool_kw : pegtl::seq<BOOL_KW, Spacing1> {};

    struct Break_kw : pegtl::seq<BREAK_KW, Spacing0> {};

    struct But_kw : pegtl::seq<BUT_KW, Spacing1> {};

    struct Case_kw : pegtl::seq<CASE_KW, Spacing1> {};

    struct Cast_kw : pegtl::seq<CAST_KW, Spacing1> {};

    struct Char_kw : pegtl::seq<CHAR_KW, Spacing1> {};

    struct Char16_kw : pegtl::seq<CHAR16_KW, Spacing1> {};

    struct Class_kw : pegtl::seq<CLASS_KW, Spacing1> {};

    struct Complex128_kw : pegtl::seq<COMPLEX128_KW, Spacing1> {};

    struct Complex32_kw : pegtl::seq<COMPLEX32_KW, Spacing1> {};

    struct Complex64_kw : pegtl::seq<COMPLEX64_KW, Spacing1> {};

    struct Complexs_kw : pegtl::seq<COMPLEXS_KW, Spacing1> {};

    struct Const_kw : pegtl::seq<CONST_KW, Spacing1> {};

    struct Containers_kw : pegtl::seq<CONTAINERS_KW, Spacing1> {};

    struct Continue_kw : pegtl::seq<CONTINUE_KW, Spacing0> {};

    struct Delete_kw : pegtl::seq<DELETE_KW, Spacing1> {};

    struct Ellipsis_kw : pegtl::seq<ELLIPSIS_KW, Spacing0> {};

    struct Else_kw : pegtl::seq<ELSE_KW, Spacing0> {};

    struct Elseif_kw : pegtl::seq<ELSEIF_KW, Spacing0> {};

    struct Embed_kw : pegtl::seq<EMBED_KW, Spacing1> {};

    struct Ensure_kw : pegtl::seq<ENSURE_KW, Spacing1> {};

    struct Enum_kw : pegtl::seq<ENUM_KW, Spacing0> {};

    struct Except_kw : pegtl::seq<EXCEPT_KW, Spacing0> {};

    struct Exception_kw : pegtl::seq<EXCEPTION_KW, Spacing0> {};

    struct Exclude_kw : pegtl::seq<EXCLUDE_KW, Spacing1> {};

    struct Exit_kw : pegtl::seq<EXIT_KW, Spacing0> {};

    struct False_kw : pegtl::seq<FALSE_KW, Spacing0> {};

    struct File_kw : pegtl::seq<FILE_KW, Spacing1> {};

    struct Final_kw : pegtl::seq<FINAL_KW, Spacing1> {};

    struct Finally_kw : pegtl::seq<FINALLY_KW, Spacing0> {};

    struct Float128_kw : pegtl::seq<FLOAT128_KW, Spacing1> {};

    struct Float32_kw : pegtl::seq<FLOAT32_KW, Spacing1> {};

    struct Float64_kw : pegtl::seq<FLOAT64_KW, Spacing1> {};

    struct Floats_kw : pegtl::seq<FLOATS_KW, Spacing1> {};

    struct For_kw : pegtl::seq<FOR_KW, Spacing0> {};

    struct Forever_kw : pegtl::seq<FOREVER_KW, Spacing0> {};

    struct Forward_kw : pegtl::seq<FORWARD_KW, Spacing1> {};

    struct From_kw : pegtl::seq<FROM_KW, Spacing1> {};

    struct Hidden_kw : pegtl::seq<HIDDEN_KW, Spacing0> {};

    struct If_kw : pegtl::seq<IF_KW, Spacing0> {};

    struct Implements_kw : pegtl::seq<IMPLEMENTS_KW, Spacing1> {};

    struct Import_kw : pegtl::seq<IMPORT_KW, Spacing1> {};

    struct In_kw : pegtl::seq<IN_KW, Spacing0> {};

    struct Int128_kw : pegtl::seq<INT128_KW, Spacing1> {};

    struct Int16_kw : pegtl::seq<INT16_KW, Spacing1> {};

    struct Int32_kw : pegtl::seq<INT32_KW, Spacing1> {};

    struct Int64_kw : pegtl::seq<INT64_KW, Spacing1> {};

    struct Int8_kw : pegtl::seq<INT8_KW, Spacing1> {};

    struct Ints_kw : pegtl::seq<INTS_KW, Spacing1> {};

    struct Is_kw : pegtl::seq<IS_KW, Spacing1> {};

    struct Lambda_kw : pegtl::seq<LAMBDA_KW, Spacing1> {};

    struct List_kw : pegtl::seq<LIST_KW, Spacing0> {};

    struct Local_kw : pegtl::seq<LOCAL_KW, Spacing0> {};

    struct Map_kw : pegtl::seq<MAP_KW, Spacing0> {};

    struct Me_kw : pegtl::seq<ME_KW, Spacing0> {};

    struct None_kw : pegtl::seq<NONE_KW, Spacing0> {};

    struct Nop_kw : pegtl::seq<NOP_KW, Spacing0> {};

    struct Not_kw : pegtl::seq<NOT_KW, Spacing0> {};

    struct Numerics_kw : pegtl::seq<NUMERICS_KW, Spacing1> {};

    struct Operator_kw : pegtl::seq<OPERATOR_KW, Spacing0> {};

    struct Or_kw : pegtl::seq<OR_KW, Spacing0> {};

    struct Otherwise_kw : pegtl::seq<OTHERWISE_KW, Spacing0> {};

    struct Print_kw : pegtl::seq<PRINT_KW, Spacing0> {};

    struct Private_kw : pegtl::seq<PRIVATE_KW, Spacing0> {};

    struct Property_kw : pegtl::seq<PROPERTY_KW, Spacing1> {};

    struct Protected_kw : pegtl::seq<PROTECTED_KW, Spacing0> {};

    struct Public_kw : pegtl::seq<PUBLIC_KW, Spacing0> {};

    struct Raise_kw : pegtl::seq<RAISE_KW, Spacing1> {};

    struct Repeat_kw : pegtl::seq<REPEAT_KW, Spacing0> {};

    struct Require_kw : pegtl::seq<REQUIRE_KW, Spacing1> {};

    struct Return_kw : pegtl::seq<RETURN_KW, Spacing0> {};

    struct Scalars_kw : pegtl::seq<SCALARS_KW, Spacing1> {};

    struct Set_kw : pegtl::seq<SET_KW, Spacing0> {};

    struct Slice_kw : pegtl::seq<SLICE_KW, Spacing1> {};

    struct Static_kw : pegtl::seq<STATIC_KW, Spacing1> {};

    struct Str_kw : pegtl::seq<STR_KW, Spacing1> {};

    struct Str16_kw : pegtl::seq<STR16_KW, Spacing1> {};

    struct Strs_kw : pegtl::seq<STRS_KW, Spacing1> {};

    struct Switch_kw : pegtl::seq<SWITCH_KW, Spacing0> {};

    struct Todo_kw : pegtl::seq<TODO_KW, Spacing1> {};

    struct True_kw : pegtl::seq<TRUE_KW, Spacing0> {};

    struct Try_kw : pegtl::seq<TRY_KW, Spacing0> {};

    struct Type_kw : pegtl::seq<TYPE_KW, Spacing1> {};

    struct Uint128_kw : pegtl::seq<UINT128_KW, Spacing1> {};

    struct Uint16_kw : pegtl::seq<UINT16_KW, Spacing1> {};

    struct Uint32_kw : pegtl::seq<UINT32_KW, Spacing1> {};

    struct Uint64_kw : pegtl::seq<UINT64_KW, Spacing1> {};

    struct Uint8_kw : pegtl::seq<UINT8_KW, Spacing1> {};

    struct Uints_kw : pegtl::seq<UINTS_KW, Spacing1> {};

    struct Unnamed_kw : pegtl::seq<UNNAMED_KW, Spacing0> {};

    struct Until_kw : pegtl::seq<UNTIL_KW, Spacing0> {};

    struct Vector_kw : pegtl::seq<VECTOR_KW, Spacing0> {};

    struct Volatile_kw : pegtl::seq<VOLATILE_KW, Spacing1> {};

    struct When_kw : pegtl::seq<WHEN_KW, Spacing0> {};

    struct While_kw : pegtl::seq<WHILE_KW, Spacing0> {};

    struct With_kw : pegtl::seq<WITH_KW, Spacing0> {};

}