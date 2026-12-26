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


namespace tlang_rules
{
    //=====   Expressions Rules   ===========================================
    struct Expression;


    //=====   Keywords Rules   ==============================================
    struct Abstract_kw;
    struct All_kw;
    struct And_kw;
    struct Array_kw;
    struct As_kw;
    struct Assert_kw;
    struct Auto_kw;
    struct Bigint_kw;
    struct Bool_kw;
    struct Break_kw;
    struct But_kw;
    struct Case_kw;
    struct Cast_kw;
    struct Char_kw;
    struct Char16_kw;
    struct Class_kw;
    struct Complex128_kw;
    struct Complex32_kw;
    struct Complex64_kw;
    struct Complexs_kw;
    struct Const_kw;
    struct Containers;
    struct Continue_kw;
    struct Delete_kw;
    struct Ellipsis_kw;
    struct Else_kw;
    struct Elseif_kw;
    struct Embed_kw;
    struct Ensure_kw;
    struct Enum_kw;
    struct Except_kw;
    struct Exception_kw;
    struct Exclude_kw;
    struct Exit_kw;
    struct False_kw;
    struct File_kw;
    struct Final_kw;
    struct Finally_kw;
    struct Float128_kw;
    struct Float64_kw;
    struct Float32_kw;
    struct Floats_kw;
    struct For_kw;
    struct Forever_kw;
    struct Forward_kw;
    struct From_kw;
    struct Hidden_kw;
    struct If_kw;
    struct Implements_kw;
    struct Import_kw;
    struct In_kw;
    struct Int128_kw;
    struct Int16_kw;
    struct Int32_kw;
    struct Int64_kw;
    struct Int8_kw;
    struct Ints_kw;
    struct Is_kw;
    struct Lambda_kw;
    struct List_kw;
    struct Local_kw;
    struct Map_kw;
    struct Me_kw;
    struct None_kw;
    struct Nop_kw;
    struct Not_kw;
    struct Numerics_kw;
    struct Operator_kw;
    struct Or_kw;
    struct Otherwise_kw;
    struct Print_kw;
    struct Private_kw;
    struct Property_kw;
    struct Protected_kw;
    struct Public_kw;
    struct Raise_kw;
    struct Repeat_kw;
    struct Require_kw;
    struct Return_kw;
    struct Scalars_kw;
    struct Set_kw;
    struct Slice_kw;
    struct Static_kw;
    struct Str_kw;
    struct Str16_kw;
    struct Strs_kw;
    struct Switch_kw;
    struct Todo_kw;
    struct True_kw;
    struct Try_kw;
    struct Type_kw;
    struct Uint128_kw;
    struct Uint16_kw;
    struct Uint32_kw;
    struct Uint64_kw;
    struct Uint8_kw;
    struct Uints_kw;
    struct Unnamed_kw;
    struct Until_kw;
    struct Vector_kw;
    struct Volatile_kw;
    struct When_kw;
    struct While_kw;
    struct With_kw;

    struct ReservedWords;


    //======   Miscelaneous Rules   =========================================
    struct AlphaChar;
    struct AlphaNumChar;
    struct Comment;
    struct Dot;
    struct DottedName;
    struct EndOfLine;
    struct EndOfLineComment;
    struct Identifier;
    struct MultiLinesComment;
    struct Name;
    struct NameFirstChar;
    struct NameNextChar;
    struct SemiColon;
    struct Spacing;
    struct Spacing0;
    struct Spacing1;
    struct TodoBlock;
    struct TodoComment;
    struct Underscore;


    //=====   Statements   ==================================================
    struct ConstDeclaration;


    //=====   Types Rules   =================================================
    struct ArrayType;
    struct AutoType;
    struct ContainedType;
    struct ContainerType;
    struct FileType;
    struct FixedDimension;
    struct FixedDimensions;
    struct GenericContainerType;
    struct GenericScalarType;
    struct ListType;
    struct MapContainedTypes;
    struct MapType;
    struct NotConstType;
    struct ScalarType;
    struct ScalarType_KWs;
    struct ScalarTypeOrIdentifier;
    struct SetType;
    struct SimpleType;
    struct StringType;
    struct StringType_KWs;
    struct TemplateConstValSubDecl;
    struct TemplateDecl;
    struct TemplatedType;
    struct TemplateSubDecl;
    struct TemplateTypenameSubDecl;
    struct Type;
    struct TypeCasting;
    struct TypesAndConstsList;
    struct TypesList;
    struct VectorType;

}


//=====   Mandatory includes    =============================================
#include "expressions/expressions.h"
#include "keywords/keywords.h"
#include "miscelaneous/miscelaneous.h"
#include "statements/statements.h"
#include "types/types.h"
