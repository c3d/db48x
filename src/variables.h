#ifndef VARIABLES_H
#define VARIABLES_H
// ****************************************************************************
//  variables.h                                                   DB48X project
// ****************************************************************************
//
//   File Description:
//
//    Operations on variables
//
//    Global variables are stored in directory objects
//    Local variables are stored just above the stack
//
//
//
//
//
// ****************************************************************************
//   (C) 2022 Christophe de Dinechin <christophe@dinechin.org>
//   This software is licensed under the terms outlined in LICENSE.txt
// ****************************************************************************
//   This file is part of DB48X.
//
//   DB48X is free software: you can redistribute it and/or modify
//   it under the terms outlined in the LICENSE.txt file
//
//   DB48X is distributed in the hope that it will be useful,
//   but WITHOUT ANY WARRANTY; without even the implied warranty of
//   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// ****************************************************************************
//
// Payload format:
//
//   A directory is represented in memory as follows:
//   - The type ID (one byte, ID_directory)
//   - The total length of the directory
//   - For each entry:
//     * An object for the name, normally an ID_symbol
//     * An object for the content
//
//   This organization makes it possible to put names or values from directories
//   directly on the stack.
//
//   Unlike the HP48, the names can be something else than symbols.
//   This is used notably
//
//   Searching through a directory is done using a linear search, but given the
//   small number of objects typically expected in a calculator, this should be
//   fine. Note that local variables, which are more important for the
//   performance of programs.
//
//   Catalogs are the only mutable RPL objects.
//   They can change when objects are stored or purged.

#include "command.h"
#include "functions.h"
#include "list.h"
#include "menu.h"
#include "runtime.h"


GCP(directory);

struct directory : list
// ----------------------------------------------------------------------------
//   Representation of a directory
// ----------------------------------------------------------------------------
{
    directory(id type = ID_directory): list(type, nullptr, 0)
    {}

    directory(id type, gcbytes bytes, size_t len): list(type, bytes, len)
    { }

    static size_t required_memory(id i)
    {
        return leb128size(i) + leb128size(0);
    }

    static size_t required_memory(id i, gcbytes UNUSED bytes, size_t len)
    {
        return text::required_memory(i, bytes, len);
    }

    static list *make(byte_p bytes, size_t len)
    {
        return (list *) text::make(bytes, len);
    }

    object_p store(object_g name, object_g value);
    // ------------------------------------------------------------------------
    //    Store an object in the directory and return stored object
    // ------------------------------------------------------------------------

    static object_p update(object_p name, object_p value);
    // ------------------------------------------------------------------------
    //    Update an existing name
    // ------------------------------------------------------------------------

    object_p recall(object_p name) const;
    // ------------------------------------------------------------------------
    //    Check if a name exists in the directory, return value ptr if it does
    // ------------------------------------------------------------------------

    static object_p recall_all(object_p name, bool report_missing);
    // ------------------------------------------------------------------------
    //    Check if a name exists in the directory, return value ptr if it does
    // ------------------------------------------------------------------------

    static object_p store_here(object_p name, object_p value);
    // ------------------------------------------------------------------------
    //    Store in the current directory, or fail if it does not exist
    // ------------------------------------------------------------------------

    object_p lookup(object_p name) const;
    // ------------------------------------------------------------------------
    //    Check if a name exists in the directory, return name ptr if it does
    // ------------------------------------------------------------------------

    symbol_p lookup(utf8 name, size_t len) const;
    static symbol_p lookup_all(utf8 name, size_t len);
    // ------------------------------------------------------------------------
    //    Check if a name exists in the directory, return name ptr if it does
    // ------------------------------------------------------------------------

    size_t purge(object_p name, bool allowdir);
    // ------------------------------------------------------------------------
    //   Purge an entry from the directory, return purged size
    // ------------------------------------------------------------------------

    static size_t purge_all(object_p name);
    // ------------------------------------------------------------------------
    //   Purge an entry from the directory and parents
    // ------------------------------------------------------------------------

    size_t count() const
    // ------------------------------------------------------------------------
    //   Return the number of variables in the directory
    // ------------------------------------------------------------------------
    {
        return enumerate(nullptr, nullptr);
    }

    object_p name(uint element) const;
    // ------------------------------------------------------------------------
    //   Return the n-th name in the directory
    // ------------------------------------------------------------------------

    object_p value(uint element) const;
    // ------------------------------------------------------------------------
    //   Return the n-th value in the directory
    // ------------------------------------------------------------------------

    bool find(uint element, object_p &name, object_p &value) const;
    // ------------------------------------------------------------------------
    //   Return the n-th value in the directory
    // ------------------------------------------------------------------------


    typedef bool (*enumeration_fn)(object_p name, object_p obj, void *arg);
    size_t enumerate(enumeration_fn callback, void *arg) const;
    // ------------------------------------------------------------------------
    //   Enumerate all the variables in the directory, return count of true
    // ------------------------------------------------------------------------

    object_p append(object_p name, object_g item);
    // ------------------------------------------------------------------------
    //   Append an item in place to a list or array stored in this directory
    // ------------------------------------------------------------------------

    bool order(object_p namelist);
    // ------------------------------------------------------------------------
    //   Reorder variables in the directory
    // ------------------------------------------------------------------------

    static bool render_name(object_p name, object_p obj, void *renderer_ptr);
    // ------------------------------------------------------------------------
    //   Render an entry in the directory
    // ------------------------------------------------------------------------

    static list_p path(id type = ID_list);
    // ------------------------------------------------------------------------
    //   Return the current directory path
    // ------------------------------------------------------------------------

    result enter() const;
    // ------------------------------------------------------------------------
    //   Enter a directory
    // ------------------------------------------------------------------------

    bool is_valid_name(object_p obj) const;
    // ------------------------------------------------------------------------
    //   Check if something is a valid symbol
    // ------------------------------------------------------------------------

public:
    OBJECT_DECL(directory);
    PARSE_DECL(directory);
    RENDER_DECL(directory);

private:
    static void adjust_sizes(directory_r dir, int delta);
};


COMMAND_DECLARE(Sto, 2);
COMMAND_DECLARE_FN(Rcl, 1);
COMMAND_DECLARE(StoreAdd, 2);
COMMAND_DECLARE(StoreSub, 2);
COMMAND_DECLARE(StoreMul, 2);
COMMAND_DECLARE(StoreDiv, 2);
COMMAND_DECLARE_FN(RecallAdd, 2);
COMMAND_DECLARE_FN(RecallSub, 2);
COMMAND_DECLARE_FN(RecallMul, 2);
COMMAND_DECLARE_FN(RecallDiv, 2);
COMMAND_DECLARE_FN(Increment, 1);
COMMAND_DECLARE_FN(Decrement, 1);
COMMAND_DECLARE_SPECIAL(Copy, algebraic, 2,
                        PREC_DECL(WHERE);
                        SYMARGS);
COMMAND_DECLARE(Purge,1);
COMMAND_DECLARE(PurgeAll,1);
SYMBOL_DECLARE(Vars);
COMMAND_DECLARE_FN(TVars, 1);

SYMBOL_DECLARE(Mem);
SYMBOL_DECLARE(FreeMemory);
SYMBOL_DECLARE(SystemMemory);
COMMAND_DECLARE(GarbageCollect,0);
COMMAND_DECLARE(GarbageCollectorStatistics,0);

COMMAND_DECLARE(Home,0);                // Return to home directory
COMMAND_DECLARE(CurrentDirectory, 0);   // Return the current directory
SYMBOL_DECLARE(Path);                   // Return a list describing current path
COMMAND_DECLARE(CrDir,1);               // Create a directory
COMMAND_DECLARE(UpDir,0);               // Move one directory up
COMMAND_DECLARE(PgDir,1);               // Purge directory
COMMAND_DECLARE(Order,1);               // Reorder variables in directory


struct VariablesMenu : menu
// ----------------------------------------------------------------------------
//   The variables menu is a bit special
// ----------------------------------------------------------------------------
//   The VariablesMenu shows variables in the current menu
//   For each variable, the function key evaluates it, shift recalls it,
//   and xshift stores it. In program mode, the function key shows the name
//   for evaluation purpose, and shifted, shows it between quotes
{
    VariablesMenu(id type = ID_VariablesMenu) : menu(type) {}

    static uint count_variables();
    static void list_variables(info &mi);

public:
    OBJECT_DECL(VariablesMenu);
    MENU_DECL(VariablesMenu);
};

SPECIAL_MENU_DECLARE(variable_menu_execute);
SPECIAL_MENU_DECLARE(variable_menu_recall);
SPECIAL_MENU_DECLARE(variable_menu_store);



// ============================================================================
//
//   Flag commands
//
// ============================================================================

COMMAND_DECLARE(SetFlag,1);
COMMAND_DECLARE(ClearFlag,1);
COMMAND_DECLARE(FlipFlag,1);
#define FLAG_TEST_DECLARE(fn)                           \
    COMMAND_DECLARE_SPECIAL(fn, algebraic, 1,           \
                            PREC_DECL(FUNCTION);        \
                            SYMARGS;);
FLAG_TEST_DECLARE(TestFlagSet);
FLAG_TEST_DECLARE(TestFlagClear);
FLAG_TEST_DECLARE(TestFlagClearThenClear);
FLAG_TEST_DECLARE(TestFlagClearThenSet);
FLAG_TEST_DECLARE(TestFlagSetThenClear);
FLAG_TEST_DECLARE(TestFlagSetThenSet);
SYMBOL_DECLARE(FlagsToBinary);
COMMAND_DECLARE(BinaryToFlags,1);

#endif // VARIABLES_H
