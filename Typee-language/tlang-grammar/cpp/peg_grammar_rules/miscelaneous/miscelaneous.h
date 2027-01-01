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
#include "tao/pegtl/rules.hpp"

#include "../tlang_grammar_rules.h"


namespace tlang_rules
{
    //=======================================================================
    // OK
    struct AlphaChar : pegtl::ranges<'a', 'z', 'A', 'Z'> {};

    // OK
    struct AlphaNumChar : pegtl::ranges<'a', 'z', '0', '9', 'A', 'Z'> {};


    struct Comment : pegtl::sor<
                        EndOfLineComment,
                        MultiLinesComment,
                        TodoComment
                    > {};

    // OK
    struct Dot : pegtl::one<'.'> {};

    // OK
    struct DottedName : pegtl::seq<
                            Name,
                            pegtl::plus<pegtl::seq<Spacing0, Dot, Name>>
                        > {};

    // OK
    struct EndOfLine : pegtl::cr_lf_crlf {};

    // OK
    struct EndOfLineComment :   pegtl::seq<
                                    TAO_PEGTL_STRING("//"),
                                    pegtl::star<
                                        pegtl::seq<
                                            pegtl::not_at<EndOfLine>,
                                            pegtl::any
                                        >
                                    >,
                                    EndOfLine
                                > {};

    // OK
    struct Identifier : pegtl::seq<  // Notice: the used rule definition here is the most effective one - see grammar specs doc
                            Name,
                            pegtl::star<pegtl::seq<Spacing0, Dot, Name>>
                        > {};


    // Should PEGTL specification of 'identifier' accept more chars than
    // TLang PEGTL does, next definition for rule 'Name' should be used.
    // OK
    struct Name :   pegtl::seq<
                        pegtl::not_at<ReservedWords>,
                        pegtl::sor<AlphaChar, Underscore>,
                        pegtl::star<pegtl::sor<AlphaNumChar, Underscore>>
                    > {};
    //This could be implemented also as: (since PEGTL v.4.0 specifies identifiers exactly as TLang PEG actually does)
    /** /
    struct Name :   pegtl::seq<
                        pegtl::not_at<ReservedWord>,
                        pegtl::identifier
                    > {};
    /**/

    // OK
    struct MultiLinesComment :  pegtl::seq<
                                    TAO_PEGTL_STRING("/*"),
                                    pegtl::star<
                                        pegtl::sor<
                                            MultiLinesComment,
                                            pegtl::seq<
                                                pegtl::not_at<TAO_PEGTL_STRING("*/")>,
                                                pegtl::any
                                            >
                                        >
                                    >,
                                    TAO_PEGTL_STRING("*/")
                                > {};

    // OK
    struct NameFirstChar : pegtl::sor<AlphaChar, pegtl::one<'_'>> {};

    // OK
    struct NameNextChar : pegtl::sor<AlphaNumChar, pegtl::one<'_'>> {};

    // OK
    struct SemiColon : pegtl::one<';'> {};

    // OK
    struct Spacing : pegtl::sor<
                        pegtl::space,
                        Comment
                     > {};

    // OK
    struct Spacing0 : pegtl::star<Spacing> {};

    // OK
    struct Spacing1 : pegtl::plus<Spacing> {};

    // OK
    struct TodoBlock :  pegtl::seq<
                            pegtl::one< '{' >,
                            pegtl::star<
                                pegtl::sor<
                                    TodoBlock,
                                    pegtl::seq<
                                        pegtl::not_at<pegtl::one< '}' >>,
                                        pegtl::any
                                    >
                                >
                            >,
                            pegtl::one< '}' >
                        > {};

    // OK
    struct TodoComment : pegtl::seq<
                            Todo_kw,
                            Spacing0,
                            TodoBlock
                            /** /  // Notice: finally maybe to be removed - temporarily commented, waiting for decision
                            pegtl::sor<
                                TodoBlock,
                                pegtl::seq<
                                    pegtl::not_at<EndOfLine>,
                                    pegtl::any
                                >
                            >
                            /**/
                        > {};

    // OK
    struct Underscore : pegtl::one<'_'> {};

}