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
    struct Abstract_kw : pegtl::seq<TAO_PEGTL_KEYWORD("abstract"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct All_kw : pegtl::seq<TAO_PEGTL_KEYWORD("all"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct And_kw : pegtl::seq<TAO_PEGTL_KEYWORD("and"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Array_kw : pegtl::seq<TAO_PEGTL_KEYWORD("array"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct As_kw : pegtl::seq<TAO_PEGTL_KEYWORD("as"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Assert_kw : pegtl::seq<TAO_PEGTL_KEYWORD("assert"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Auto_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("?"), TAO_PEGTL_KEYWORD("type")>,
        Spacing1
    > {};

    struct Break_kw : pegtl::seq<TAO_PEGTL_KEYWORD("break"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct But_kw : pegtl::seq<TAO_PEGTL_KEYWORD("but"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Case_kw : pegtl::seq<TAO_PEGTL_KEYWORD("case"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Cast_kw : pegtl::seq<TAO_PEGTL_KEYWORD("cast"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Class_kw : pegtl::seq<TAO_PEGTL_KEYWORD("class"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Const_kw : pegtl::seq<TAO_PEGTL_KEYWORD("const"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Continue_kw : pegtl::seq<TAO_PEGTL_KEYWORD("continue"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Delete_kw : pegtl::seq<TAO_PEGTL_KEYWORD("del"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Ellipsis_kw : pegtl::seq<TAO_PEGTL_KEYWORD("..."), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Elseif_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("elseif"), TAO_PEGTL_KEYWORD("elsif"), TAO_PEGTL_KEYWORD("elif")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct Else_kw : pegtl::seq<TAO_PEGTL_KEYWORD("else"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Embed_kw : pegtl::seq<TAO_PEGTL_KEYWORD("embed"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Ensure_kw : pegtl::seq<TAO_PEGTL_KEYWORD("ensure"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Enum_kw : pegtl::seq<TAO_PEGTL_KEYWORD("enum"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Except_kw : pegtl::seq<TAO_PEGTL_KEYWORD("except"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Exception_kw : pegtl::seq<TAO_PEGTL_KEYWORD("exception"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Exclude_kw : pegtl::seq<TAO_PEGTL_KEYWORD("exclude"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Exit_kw : pegtl::seq<TAO_PEGTL_KEYWORD("exit"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct False_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("false"), TAO_PEGTL_KEYWORD("False")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct File_kw : pegtl::seq<TAO_PEGTL_KEYWORD("file"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Final_kw : pegtl::seq<TAO_PEGTL_KEYWORD("final"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Finally_kw : pegtl::seq<TAO_PEGTL_KEYWORD("finally"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct For_kw : pegtl::seq<TAO_PEGTL_KEYWORD("for"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Forever_kw : pegtl::seq<TAO_PEGTL_KEYWORD("forever"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Forward_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("forward"), TAO_PEGTL_KEYWORD("fwd")>,
        pegtl::not_at<NameNextChar>,
        Spacing1
    > {};

    struct From_kw : pegtl::seq<TAO_PEGTL_KEYWORD("from"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Hidden_kw : pegtl::seq<TAO_PEGTL_KEYWORD("hidden"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct If_kw : pegtl::seq<TAO_PEGTL_KEYWORD("if"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Implements_kw : pegtl::seq<TAO_PEGTL_KEYWORD("implements"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Import_kw : pegtl::seq<TAO_PEGTL_KEYWORD("import"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct In_kw : pegtl::seq<TAO_PEGTL_KEYWORD("in"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Is_kw : pegtl::seq<TAO_PEGTL_KEYWORD("is"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Lambda_kw : pegtl::seq<TAO_PEGTL_KEYWORD("lambda"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct List_kw : pegtl::seq<TAO_PEGTL_KEYWORD("list"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Local_kw : pegtl::seq<TAO_PEGTL_KEYWORD("local"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Map_kw : pegtl::seq<TAO_PEGTL_KEYWORD("map"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Me_kw : pegtl::seq<TAO_PEGTL_KEYWORD("me"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct None_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("none"), TAO_PEGTL_KEYWORD("None"), TAO_PEGTL_KEYWORD("NONE")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct Nop_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("nop"), TAO_PEGTL_KEYWORD("pass")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct Not_kw : pegtl::seq<TAO_PEGTL_KEYWORD("not"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Operator_kw : pegtl::seq<TAO_PEGTL_KEYWORD("operator"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Or_kw : pegtl::seq<TAO_PEGTL_KEYWORD("or"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Otherwise_kw : pegtl::seq<TAO_PEGTL_KEYWORD("otherwise"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Print_kw : pegtl::seq<TAO_PEGTL_KEYWORD("print"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Private_kw : pegtl::seq<TAO_PEGTL_KEYWORD("private"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Property_kw : pegtl::seq<TAO_PEGTL_KEYWORD("property"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Protected_kw : pegtl::seq<TAO_PEGTL_KEYWORD("protected"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Public_kw : pegtl::seq<TAO_PEGTL_KEYWORD("public"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Raise_kw : pegtl::seq<TAO_PEGTL_KEYWORD("raise"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Repeat_kw : pegtl::seq<TAO_PEGTL_KEYWORD("repeat"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Require_kw : pegtl::seq<TAO_PEGTL_KEYWORD("require"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Return_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("return"), TAO_PEGTL_KEYWORD("ret")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct Set_kw : pegtl::seq<TAO_PEGTL_KEYWORD("set"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Static_kw : pegtl::seq<TAO_PEGTL_KEYWORD("static"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Switch_kw : pegtl::seq<TAO_PEGTL_KEYWORD("switch"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Todo_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("todo"), TAO_PEGTL_KEYWORD("TODO")>,
        pegtl::not_at<NameNextChar>,
        Spacing1
    > {};

    struct True_kw : pegtl::seq<
        pegtl::sor<TAO_PEGTL_KEYWORD("true"), TAO_PEGTL_KEYWORD("True")>,
        pegtl::not_at<NameNextChar>,
        Spacing0
    > {};

    struct Try_kw : pegtl::seq<TAO_PEGTL_KEYWORD("try"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Type_kw : pegtl::seq<TAO_PEGTL_KEYWORD("type"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct Unnamed_kw : pegtl::seq<TAO_PEGTL_KEYWORD("unnamed"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Until_kw : pegtl::seq<TAO_PEGTL_KEYWORD("until"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Vector_kw : pegtl::seq<TAO_PEGTL_KEYWORD("vector"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct Volatile_kw : pegtl::seq<TAO_PEGTL_KEYWORD("volatile"), pegtl::not_at<NameNextChar>, pegtl::not_at<NameNextChar>, Spacing1> {};

    struct When_kw : pegtl::seq<TAO_PEGTL_KEYWORD("when"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct While_kw : pegtl::seq<TAO_PEGTL_KEYWORD("while"), pegtl::not_at<NameNextChar>, Spacing0> {};

    struct With_kw : pegtl::seq<TAO_PEGTL_KEYWORD("with"), pegtl::not_at<NameNextChar>, Spacing0> {};


    struct ReservedWord :   pegtl::sor<
                                GenericScalarType,
                                ScalarType,
                                Abstract_kw,
                                All_kw,
                                And_kw,
                                Array_kw,
                                As_kw,
                                Assert_kw,
                                Auto_kw,
                                Break_kw,
                                But_kw,
                                Case_kw,
                                Cast_kw,
                                Class_kw,
                                Const_kw,
                                Continue_kw,
                                Delete_kw,
                                Ellipsis_kw,
                                Else_kw,
                                Elseif_kw,
                                Embed_kw,
                                Ensure_kw,
                                Enum_kw,
                                Except_kw,
                                Exception_kw,
                                Exclude_kw,
                                Exit_kw,
                                False_kw,
                                File_kw,
                                Final_kw,
                                Finally_kw,
                                For_kw,
                                Forever_kw,
                                Forward_kw,
                                From_kw,
                                Hidden_kw,
                                If_kw,
                                Implements_kw,
                                Import_kw,
                                In_kw,
                                Is_kw,
                                Lambda_kw,
                                List_kw,
                                Local_kw,
                                Map_kw,
                                Me_kw,
                                None_kw,
                                Nop_kw,
                                Not_kw,
                                Operator_kw,
                                Or_kw,
                                Otherwise_kw,
                                Print_kw,
                                Private_kw,
                                Property_kw,
                                Protected_kw,
                                Public_kw,
                                Raise_kw,
                                Repeat_kw,
                                Require_kw,
                                Return_kw,
                                Set_kw,
                                Static_kw,
                                Switch_kw,
                                Todo_kw,
                                True_kw,
                                Try_kw,
                                Type_kw,
                                Unnamed_kw,
                                Until_kw,
                                Vector_kw,
                                Volatile_kw,
                                When_kw,
                                While_kw,
                                With_kw
                            > {};
}