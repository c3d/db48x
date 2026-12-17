// ****************************************************************************
//  files.cc                                                      DB48X project
// ****************************************************************************
//
//   File Description:
//
//
//
//
//
//
//
//
//
//
// ****************************************************************************
//   (C) 2023 Christophe de Dinechin <christophe@dinechin.org>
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

#include "files.h"

#include "array.h"
#include "dmcp.h"
#include "file.h"
#include "graphics.h"
#include "grob.h"
#include "list.h"
#include "program.h"
#include "runtime.h"
#include "settings.h"


// ============================================================================
//
//   Storing an object to disk
//
// ============================================================================

bool files::store(text_p name, object_p value, cstring defext) const
// ----------------------------------------------------------------------------
//   Check if the name ends in 'B' for binary, otherwise use source format
// ----------------------------------------------------------------------------
{
    files_g fs = this;

    size_t len  = 0;
    utf8   path = name->value(&len);
    if (!len || !path)
    {
        rt.invalid_file_name_error();
        return false;
    }

    // Select format based on extension
    size_t extpos = len;
    while (extpos > 0 && path[extpos-1] != '.')
        extpos--;
    if (!extpos)
    {
        text_g nmg = text_g(name)
            + text_g(text::make(".")) + text_g(text::make(defext));
        return fs->store(nmg, value, "48s");
    }

    // Check how to save
    cstring ext = cstring(path + extpos);

    // Save as binary?
    if (strncasecmp(ext, "48b", 3) == 0)
        return fs->store_binary(name, value);

    // Save as text?
    if (strncasecmp(ext, "txt", 3) == 0)
    {
        if (text_p txt = value->as<text>())
            return fs->store_text(name, txt);
        return fs->store_text(name, value->as_text(true));
    }

    // Save as comma-separated value
    if (strncasecmp(ext, "csv", 3) == 0)
    {
        id ty = value->type();
        if (is_array_or_list(ty))
            return fs->store_list(name, list_p(value));
    }

    // Save as BMP
    if (strncasecmp(ext, "bmp", 3) == 0)
    {
        if (value->is_graph())
            return fs->store_grob(name, grob_p(value));
        text_g fname = name;
        if (grob_p grob = value->graph())
            return fs->store_grob(fname, grob);
    }

    // Default to saving as source
    return fs->store_source(name, value);
}


// The checksum we use for all commands
static uint32_t computed_checksum = 0;
static byte     file_magic[]      = FILE_MAGIC;


static uint32_t id_checksum()
// ----------------------------------------------------------------------------
//   A checksum of all ID names, used to identify changes in binary format
// ----------------------------------------------------------------------------
{
    if (computed_checksum == 0)
    {
        for (uint i = 0; i < object::NUM_IDS; i++)
            for (utf8 p = object::fancy(object::id(i)); *p; p++)
                computed_checksum = 0x1081 * computed_checksum ^ *p;
    }
    return computed_checksum;
}


bool files::store_binary(text_p name, object_p value) const
// ----------------------------------------------------------------------------
//  Store object in binary format
// ----------------------------------------------------------------------------
{
    if (value)
    {
        file f(filename(name, true), file::WRITING);
        if (f.valid())
        {
            uint32_t checksum = id_checksum();
            if (f.write(cstring(file_magic), sizeof(file_magic))    &&
                f.write(cstring(&checksum), sizeof(checksum))       &&
                f.write(cstring(value), value->size()))
                return true;
        }
        rt.error(f.error());
    }
    return false;
}


bool files::store_source(text_p name, object_p value) const
// ----------------------------------------------------------------------------
//   Store object in source format
// ----------------------------------------------------------------------------
{
    if (value)
    {
        file f(filename(name, true), file::WRITING);
        if (f.valid())
        {
            renderer r(f);
            value->render(r);
            return true;
        }
        rt.error(f.error());
    }
    return false;
}


bool files::store_text(text_p name, text_p value) const
// ----------------------------------------------------------------------------
//   Stores a text value directly
// ----------------------------------------------------------------------------
{
    if (value)
    {
        file f(filename(name, true), file::WRITING);
        if (f.valid())
        {
            size_t len = 0;
            utf8   txt    = value->value(&len);
            if (f.write(cstring(txt), len))
                return true;
        }
        rt.error(f.error());
    }
    return false;
}


bool files::store_list(text_p name, list_p value) const
// ----------------------------------------------------------------------------
//   Store a list or array in CSV format, using ';' as separator
// ----------------------------------------------------------------------------
{
    if (value)
    {
        file f(filename(name, true), file::WRITING);
        if (f.valid())
        {
            renderer r(f);
            bool ok = true;
            for (object_p row : *value)
            {
                if (list_p li = row->as_array_or_list())
                {
                    bool first = true;
                    for (object_p col : *li)
                    {
                        if (!first)
                            ok = f.write(";", 1);
                        if (ok)
                            col->render(r);
                        first = false;
                        if (!ok)
                            break;
                    }
                    if (ok)
                        ok = f.write("\n", 1);
                }
                else
                {
                    row->render(r);
                    if (ok)
                        ok = f.write("\n", 1);
                }
                if (!ok)
                    break;
            }
            if (ok)
                return true;
        }
        rt.error(f.error());
    }
    return false;

}


object_p files::recall(text_p name, cstring defext) const
// ----------------------------------------------------------------------------
//    Recall an object from disk
// ----------------------------------------------------------------------------
{
    files_g fs = this;

    size_t len  = 0;
    utf8   path = name->value(&len);
    if (!len || !path)
    {
        rt.invalid_file_name_error();
        return nullptr;
    }

    // Select format based on extension
    size_t extpos = len;
    while (extpos > 0 && path[extpos-1] != '.')
        extpos--;
    if (!extpos)
    {
        text_g nmg = text_g(name)
            + text_g(text::make(".")) + text_g(text::make(defext));
        return fs->recall(nmg, "48s");
    }

    // Check the format of the file
    cstring ext = cstring(path + extpos);

    // Load from binary?
    if (strncasecmp(ext, "48b", 3) == 0)
        return fs->recall_binary(name);

    // Load from text?
    if (strncasecmp(ext, "txt", 3) == 0)
        return fs->recall_text(name);

    // Load from comma-separated value
    if (strncasecmp(ext, "csv", 3) == 0)
        return fs->recall_list(name, true);

    // Load from BMP
    if (strncasecmp(ext, "bmp", 3) == 0)
        return fs->recall_grob(name);

    // Default to loading from source
    return fs->recall_source(name);
}


object_p files::recall_binary(text_p name) const
// ----------------------------------------------------------------------------
//   Recall an object from binary file
// ----------------------------------------------------------------------------
{
    if (rt.allocated())
    {
        rt.unable_to_allocate_error();
        return nullptr;
    }

    file f(filename(name), file::READING);
    if (f.valid())
    {
        scribble scr;
        uint32_t checksum = id_checksum();
        char     buf[sizeof(file_magic)];
        uint32_t check = 0;
        char     c;
        size_t   sz;
        object_p result;
        if (!f.read(buf, sizeof(file_magic)))
            goto err;
        if (memcmp(buf, file_magic, sizeof(file_magic)) != 0)
        {
            rt.invalid_magic_number_error();
            return nullptr;
        }
        if (!f.read((char *) &check, sizeof(checksum)))
            goto err;
        if (check != checksum)
        {
            rt.incompatible_binary_error();
            return nullptr;
        }

        while (true)
        {
            if (!f.read(&c, 1))
                break;
            byte *ptr = scr.allocate(1);
            *ptr = c;
        }

        sz = rt.allocated();
        result = rt.temporary();
        if (result->type() >= NUM_IDS || result->size() != sz)
        {
            rt.invalid_object_in_file_error();
            return nullptr;
        }

        return result;

    err:
        rt.error(f.error());
    }
    return nullptr;
}


object_p files::recall_source(text_p name) const
// ----------------------------------------------------------------------------
//   Recall an object from source file
// ----------------------------------------------------------------------------
{
    {
        file prog(filename(name), file::READING);
        if (!prog.valid())
        {
            rt.error(prog.error());
            return nullptr;
        }

        // Loop on the input file and process it as if it was being typed
        uint bytes = 0;
        rt.clear();
        prog.transliterate();
        for (unicode c = prog.get(); c; c = prog.get())
        {
            byte buffer[4];
            size_t count = utf8_encode(c, buffer);
            rt.insert(bytes, buffer, count);
            bytes += count;
        }
    }

    // End of file: execute the command we typed
    size_t edlen = rt.editing();
    if (edlen)
    {
        text_g edstr = rt.close_editor();
        if (edstr)
        {
            gcutf8 editor = edstr->value();
            bool dc = Settings.DecimalComma();
            Settings.DecimalComma(false);
            object_p obj = object::parse(editor, edlen);
            Settings.DecimalComma(dc);
            return obj;
        }
    }

    rt.invalid_object_error();
    return nullptr;
}


text_p files::recall_text(text_p name) const
// ----------------------------------------------------------------------------
//   Recall text from a text file
// ----------------------------------------------------------------------------
{
    file f(filename(name), file::READING);
    if (!f.valid())
    {
        rt.error(f.error());
        return nullptr;
    }

    // Loop on the input file and process it as if it was being typed
    size_t bytes = 0;
    rt.clear();
    for (unicode c = f.get(); c; c = f.get())
    {
        byte buffer[4];
        size_t count = utf8_encode(c, buffer);
        rt.insert(bytes, buffer, count);
        bytes += count;
    }

    // End of file: execute the command we typed
    return rt.close_editor(false);
}


// Number of lines of a CSV file gathered into one object while reading
static const size_t CSV_CHUNK = 32;


static bool csv_pack(size_t count)
// ----------------------------------------------------------------------------
//   Replace the top items of the stack by one list holding them in order
// ----------------------------------------------------------------------------
{
    scribble scr;
    for (size_t r = 0; r < count; r++)
        if (!scr.append(rt.stack(count + ~r)))
            return false;
    list_g chunk = list::make(object::ID_list, scr.scratch(), scr.growth());
    return chunk && rt.drop(count) && rt.push(+chunk);
}


list_p files::recall_list(text_p name, bool as_array) const
// ----------------------------------------------------------------------------
//  Recall list from a CSV file
// ----------------------------------------------------------------------------
//  The lines read are kept on the stack, gathered by groups, and assembled
//  at the end in the scratchpad, each group being released once copied.
//  Appending each line to the result copied the result every time, which
//  took a time growing as the square of the number of lines and needed
//  twice the size of the result; and when one of these copies ran out of
//  memory, the lines read so far were silently lost.
//  An empty cell gives an empty name, wherever it is in the line.
{
    file f(filename(name), file::READING);
    if (!f.valid())
    {
        if (!rt.error())
            rt.error(f.error());
        return nullptr;
    }

    id       ty      = as_array ? ID_array : ID_list;
    size_t   depth   = rt.depth();
    bool     inplace = rt.allocated() == 0;
    object_g item    = nullptr;
    list_g   row     = nullptr;
    int      cols    = 0;
    int      kcols   = -1;
    bool     intxt   = false;
    bool     ineqn   = false;
    uint     paren   = 0;
    uint     brack   = 0;
    uint     curly   = 0;
    uint     nonsp   = 0;
    size_t   lines   = 0;       // Lines read so far
    size_t   pending = 0;       // Lines on the stack not yet gathered
    size_t   relist  = 0;       // Lines to turn into lists at the end
    bool     ok      = true;
    bool     eof     = false;

    // Loop on the input file and process it as if it was being typed
    size_t   bytes  = 0;
    rt.clear();
    while (ok && !eof)
    {
        unicode c = f.get();
        if (!c)
        {
            // A last line without a line ending is a line all the same
            eof = true;
            if (!nonsp && !row)
                break;
            c = '\n';
        }
        else
        {
            switch(c)
            {
            case '(':       paren++; break;
            case ')':       paren--; break;
            case '[':       brack++; break;
            case ']':       brack--; break;
            case '{':       curly++; break;
            case '}':       curly--; break;
            case '"':       intxt = !intxt; break;
            case '\'':      ineqn = !ineqn; break;
            }
        }
        bool sepok = eof ||
            (!paren && !brack && !curly && !intxt && !ineqn);

        if (sepok && (c == ',' || c == ';' || c == '\n'))
        {
            // The text of the cell ends with a null character, which is
            // not parsed: a parser that looks one character ahead then
            // finds the end, and not what happens to follow in memory
            text_p parsed = rt.close_editor(true);
            if (!parsed)
            {
                ok = false;
                break;
            }
            size_t len    = 0;
            utf8   txt    = parsed->value(&len);
            if (len)
                len--;
            if (nonsp)
                item = object::parse(txt, len);
            else
                item = +symbol::make("");;
            nonsp = 0;
            if (!item)
            {
                if (!rt.error())
                    rt.syntax_error();
                ok = false;
                break;
            }

            bool sep = c == ';' || c == ',';
            if (row || sep)
            {
                // The item may move while the list is allocated: the
                // pointer to it must be one the garbage collector updates
                gcbytes b  = byte_p(+item);
                size_t  sz = item->size();
                list_g  li = list::make(ty, b, sz);
                if (li)
                    row = row ? row + li : li;
                if (!li || !row)
                {
                    ok = false;
                    break;
                }
                if (sep)
                    cols++;
            }
            if (c == '\n')
            {
                // Check if we have a rectangular input
                if (kcols < 0)
                    kcols = cols;
                if (cols != kcols && ty != ID_list)
                {
                    // If not, the lines read so far become lists, which
                    // is done when assembling them, and so does this one
                    ty = ID_list;
                    relist = lines;
                    if (row)
                    {
                        size_t  sz = 0;
                        gcbytes b  = byte_p(row->objects(&sz));
                        row = list::make(b, sz);
                        if (!row)
                        {
                            ok = false;
                            break;
                        }
                    }
                }

                // A row of several columns, or the only value of the line
                object_g line = row ? object_p(+row) : +item;
                if (!rt.push(line))
                {
                    ok = false;
                    break;
                }
                lines++;
                if (++pending == CSV_CHUNK)
                {
                    ok = csv_pack(pending);
                    pending = 0;
                }
                row = nullptr;
                cols = 0;
            }
            rt.clear();
            bytes = 0;
        }
        else
        {
            byte buffer[4];
            size_t count = utf8_encode(c, buffer);
            if (rt.insert(bytes, buffer, count) != count)
            {
                ok = false;
                break;
            }
            bytes += count;
            if (!isspace(c))
                nonsp++;
        }
    }
    rt.clear();
    if (ok && pending)
        ok = csv_pack(pending);

    // Assemble the lines in the scratchpad, group after group. A group is
    // taken off the stack once copied, so that its memory can be reclaimed
    // while the scratchpad grows: the result then only needs to fit once.
    list_p result = nullptr;
    if (ok)
    {
        scribble scr;
        size_t   groups = rt.depth() - depth;
        for (size_t g = 0; g < groups && ok; g++)
        {
            size_t slot  = groups + ~g;
            list_g group = list_p(rt.stack(slot));
            size_t gsz   = 0;
            byte_p gbase = byte_p(group->objects(&gsz));
            if (g * CSV_CHUNK >= relist)
            {
                // No line to convert: copy the lines of the group at once
                gcbytes src = gbase;
                ok = scr.append(gsz, src) != nullptr;
            }
            else
            {
                // Lines read as arrays before the input was found not to
                // be rectangular become lists. Pointers into the group are
                // computed again for each line: appending may move it.
                size_t index = g * CSV_CHUNK;
                for (size_t offs = 0; offs < gsz && ok; index++)
                {
                    gbase = byte_p(group->objects(&gsz));
                    object_p obj  = object_p(gbase + offs);
                    size_t   osz  = obj->size();
                    list_p   lobj = index < relist
                        ? obj->as_array_or_list()
                        : nullptr;
                    if (lobj)
                    {
                        size_t  psz = 0;
                        gcbytes src = byte_p(lobj->objects(&psz));
                        size_t  hsz = leb128size(ID_list) + leb128size(psz);
                        if (byte *hdr = scr.allocate(hsz))
                        {
                            hdr = leb128(hdr, ID_list);
                            leb128(hdr, psz);
                            ok = scr.append(psz, src) != nullptr;
                        }
                        else
                        {
                            ok = false;
                        }
                    }
                    else
                    {
                        gcbytes src = byte_p(obj);
                        ok = scr.append(osz, src) != nullptr;
                    }
                    offs += osz;
                }
            }
            if (ok)
                ok = rt.stack(slot, static_object(ID_True));
        }
        if (ok)
        {
            rt.drop(groups);
            size_t total = scr.growth();
            if (inplace)
            {
                // The scratchpad holds nothing else: put the header in
                // front of the lines, and it becomes the result as it is
                size_t hsz = leb128size(ty) + leb128size(total);
                if (scr.allocate(hsz))
                {
                    byte *base = scr.scratch();
                    memmove(base + hsz, base, total);
                    base = leb128(base, ty);
                    leb128(base, total);
                    result = list_p(rt.temporary());
                }
            }
            else
            {
                result = list::make(ty, scr.scratch(), total);
            }
        }
    }
    if (result)
        return result;

    // Something failed, most likely for lack of memory: say so
    rt.drop(rt.depth() - depth);
    if (!rt.error())
        rt.out_of_memory_error();
    return nullptr;
}


bool files::purge(text_p name) const
// ----------------------------------------------------------------------------
//   Purge a file (unlink it)
// ----------------------------------------------------------------------------
{
    text_p path = filename(name);
    return file::unlink(path);
}


static inline size_t find_colon(utf8 txt, size_t len)
// ----------------------------------------------------------------------------
//   Check if there is a colon after letters/digits, e.g. A: or SDCARD:
// ----------------------------------------------------------------------------
{
    utf8 start = txt;
    while (len--)
    {
        char c = *txt++;
        if (c == ':')
            return txt - start;
        if (!isalnum(c))
            break;
    }
    return 0;
}


static inline bool is_path_separator(char c)
// ----------------------------------------------------------------------------
//   Check path separator
// ----------------------------------------------------------------------------
{
    return c == '/' || c == '\\';
}


text_p files::filename(text_p fname, bool writing) const
// ----------------------------------------------------------------------------
//   Build a filename from given input
// ----------------------------------------------------------------------------
// In order to work in the simulator case, absolute paths are treated as
// being relative to current working directory.
// We also accept "pools", like C: or SD:, which are turned to directories
{
    text_g path = this;
    text_g name = fname;

    // If name is an absolute path, use it directly
    size_t len  = 0;
    utf8   txt  = name->value(&len);

    // Check if we have C: or SDCARD:, if so, turn it to a base path
    bool   in_pool = false;
    if (size_t colon = find_colon(txt, len))
    {
        if (colon + 1 < len)
        {
            path = text::make(txt, colon - 1);
            txt += colon;
            len -= colon;
            in_pool = true;
            name = text::make(txt, len);
            txt = name->value(&len);
        }
    }

    // Check if we have an absolute path
    bool absolute = len > 0 && is_path_separator(*txt);
    if (absolute)
    {
        txt++;
        len--;

        // Turn config:/constants.csv into config/constants.csv
        if (in_pool)
            absolute = false;
        name = text::make(txt, len);
    }

    // Check if length of this one is zero or if it's just '/'
    size_t plen = 0;
    utf8   ptxt = path->value(&plen);
    if (plen == 0 || (plen == 1 && is_path_separator(*ptxt)))
        absolute = true;

    // Build the path if necessary
    if (!absolute)
    {
        text_g sep = text::make("/", 1);
        name = path + sep + name;
    }

    // Make sure that we do not evade the sandbox
    uint depth = 0;
    char last = 0;
    txt = name->value(&len);
    for (utf8 p = txt; len--; p++)
    {
        byte c = *p;
        if (c == '.')
        {
            if (last == '.')
            {
                if (!depth)
                {
                    rt.invalid_path_error();
                    return nullptr;
                }
                depth--;
            }
        }
        if (is_path_separator(c))
        {
            if (last != '.' && !is_path_separator(last))
            {
                depth++;

                // If we want to write, make sure all directories exist
                if (writing)
                {
                    // Hack: overwrite '/' with 0 to null-terminate string
                    byte *term = (byte *) p;
                    save<byte> ssep(*term, 0);
                    check_create_dir(cstring(txt));
                }
            }
        }
        last = c;
    }

    return name;
}



// ============================================================================
//
//    BMP file management
//
// ============================================================================

template <typename Int>
struct le
// ----------------------------------------------------------------------------
//   Little endian representation for a type
// ----------------------------------------------------------------------------
{
    static constexpr union bytes
    {
        byte bytes[sizeof(Int)];
        Int  value;
    } byte_order = { .value = Int(0x0706050403020100ULL) };

    le() : value(0)
    {
    }

    le(Int v) : value(swap(v))
    {
    }

    operator Int()
    {
        return swap(value);
    }

    le &operator=(Int x)
    {
        value = swap(x);
        return *this;
    }

    Int swap(Int x)
    {
        bytes b = { .value = x };
        for (uint i = 0; i < sizeof(Int); i++)
            std::swap(b.bytes[i], b.bytes[byte_order.bytes[i]]);
        return b.value;
    }

    Int value;
} PACKED;

// Shortcut for the commonly used types in Windows BMP files
using u32 = le<uint32_t>;
using u16 = le<uint16_t>;
using s32 = le<int32_t>;
using s16 = le<int16_t>;
using bmsize = blitter::size;


struct bmp_core_hdr
// ----------------------------------------------------------------------------
//   Initial bitmap header for Windows 2.0 (12 bytes)
// ----------------------------------------------------------------------------
{
    u32 hdrSize;                // Header size, must be 12
    u16 width;                  // Bitmap width
    u16 height;                 // Bitmap height
    u16 planes;                 // Color planes (must be 1)
    u16 bitsPerPixel;           // Number of bits per pixel
} PACKED;


struct bmp_info_hdr
// ----------------------------------------------------------------------------
//   Windows NT, 3.1 info header, most common
// ----------------------------------------------------------------------------
{
    u32 hdrSize;                // Header size, must be 40
    s32 width;                  // Width of the bitmap
    s32 height;                 // Height of the bitmap
    u16 planes;                 // Color planes (must be 1)
    u16 bitsPerPixel;           // Bits per pixel (1 for DB48X)
    u32 compression;            // Compression method (must be zero for DB48X)
    u32 imageSize;              // Size of image data (DM32 sts 12480, 416x240)
    s32 hResolution;            // Horizontal resolution (2835 pix/m = 72ppp)
    s32 vResolution;            // Vertical resolution (2835 pix/m = 72ppp)
    u32 numColors;              // Number of colors in palette (2 for DB48X)
    u32 impColors;              // Important colors, whatever that means
} PACKED;


struct bmp
// ----------------------------------------------------------------------------
//   Structure of a BMP file header
// ----------------------------------------------------------------------------
{
    char sig[2];                // 'B', 'M'
    u32  size;                  // File size
    char reserved[4];           // Reserved
    u32  pixOffset;             // Offset to pixel array
    union
    {
        u32  hdrSize;           // Header size
        bmp_core_hdr core;      // Old-style
        bmp_info_hdr info;      // More modern style
    } PACKED;
} PACKED;



bool files::store_grob(text_p name, grob_p value) const
// ----------------------------------------------------------------------------
//   Store a graphic object as a BMP
// ----------------------------------------------------------------------------
{
    if (value)
    {
        file f(filename(name, true), file::WRITING);
        if (f.valid())
        {
            // The bitmap grob only works with HP-compatible GROBs
            if (value->type() != ID_grob)
                if (rt.push(value))
                    if (run<ToHPGrob>() == object::OK)
                        if (object_p obj = rt.pop())
                            if (grob_p asgrob = obj->as<grob>())
                                value = asgrob;

            bmsize  width      = 0;
            bmsize  height     = 0;
            size_t  datalen    = 0;
            byte_p  pixels     = value->pixels(&width, &height, &datalen);
            size_t  sstride    = datalen / height;
            size_t  dstride    = (width + 31) / 32 * 4;
            size_t  pixsize    = dstride * height;
            byte    palette[8] = { 0, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0x00 };
            size_t  fsize      = sizeof(bmp) + sizeof(palette) + pixsize;

            bmp     b
            {
                .sig       = { 'B', 'M' },
                .size      = fsize,
                .reserved  = { 0, 0, 0, 0 },
                .pixOffset = sizeof(bmp) + sizeof(palette),
                .info      =
                {
                    .hdrSize      = sizeof(bmp_info_hdr),
                    .width        = width,
                    .height       = height,
                    .planes       = 1,
                    .bitsPerPixel = 1,
                    .compression  = 0,
                    .imageSize    = pixsize,
                    .hResolution  = 2835,
                    .vResolution  = 2835,
                    .numColors    = 2,
                    .impColors    = 2
                }
            };

            bool ok = true;
            if (ok)
                ok = f.write((const char *) &b, sizeof(b));
            if (ok)
                ok = f.write((const char *) palette, sizeof(palette));

            char zero = 0;
            for (uint r = height; r --> 0 && ok; )
            {
                byte_p scan = pixels + sstride * r;
                char *src = (char *) scan + sstride;
                for (uint c = 0; c < sstride && ok; c++)
                    ok = f.write(--src, 1);
                for (uint c = sstride; c < dstride; c++)
                    ok = f.write(&zero, 1);
            }

            if (ok)
                return true;
        }
        rt.error(f.error());
    }
    return false;
}


// Private BMP compression code ('XBP1') used by tools/bmp-pack.py for the
// help images: each row is XORed with the row above, then PackBits-coded
static const uint32_t BMP_XOR_PACKBITS = 0x31504258;


grob_p files::recall_grob(text_p name) const
// ----------------------------------------------------------------------------
//  Recall graphic object from a BMP file
// ----------------------------------------------------------------------------
{
    file f(filename(name), file::READING);
    bool ok = f.valid();
    bmp b{};

    if (ok)
        ok = f.read((char *) &b, sizeof(b));
    bool packed = ok && b.info.compression == BMP_XOR_PACKBITS;
    if (ok)
        ok = (b.sig[0] == 'B' && b.sig[1] == 'M' &&
              b.hdrSize == sizeof(bmp_info_hdr) &&
              b.info.planes == 1 &&
              b.info.bitsPerPixel == 1 &&
              (b.info.compression == 0 || packed) &&
              (b.info.numColors == 2 || b.info.numColors == 0));

    char palette[8] = { 0 };
    if (ok)
        ok = f.read(palette, sizeof(palette));

    if (ok)
    {
        grob_p g = grob::make(b.info.width, b.info.height);
        ok = g != nullptr;

        if (ok)
        {
            bmsize     width   = 0;
            bmsize     height  = 0;
            size_t     datalen = 0;
            byte_p     pixels  = g->pixels(&width, &height, &datalen);
            size_t     dstride = datalen / height;
            size_t     sstride = b.info.imageSize / height;

            ok = int(width) == b.info.width && int(height) == b.info.height;
            char ignore;
            if (packed)
            {
                // Decode on the fly: row holds the previous row, XORed in
                // place with the next one; a PackBits run may span rows
                byte row[256] = { 0 };
                uint run    = 0;
                bool repeat = false;
                char value  = 0;
                ok = ok && sstride <= sizeof(row) && dstride <= sstride;
                for (uint r = height; r --> 0 && ok; )
                {
                    for (uint c = 0; c < sstride && ok; c++)
                    {
                        if (!run)
                        {
                            char header = 0;
                            ok = f.read(&header, 1);
                            byte h = byte(header);
                            repeat = h >= 128;
                            run = repeat ? 257 - h : h + 1;
                            if (ok && repeat)
                                ok = f.read(&value, 1);
                        }
                        if (ok && !repeat)
                            ok = f.read(&value, 1);
                        run--;
                        row[c] ^= byte(value);
                    }
                    byte *scan = (byte *) pixels + dstride * r;
                    byte *dst = scan + dstride;
                    for (uint c = 0; c < dstride; c++)
                        *--dst = row[c];
                }
            }
            else
            {
                for (uint r = height; r --> 0 && ok; )
                {
                    byte *scan = (byte *) pixels + dstride * r;
                    char *dst = (char *) scan + dstride;
                    for (uint c = 0; c < dstride && ok; c++)
                        ok = f.read(--dst, 1);
                    for (uint c = dstride; c < sstride; c++)
                        ok = f.read(&ignore, 1);
                }
            }
        }

        if (ok)
            return g;
    }

    if (!rt.error())
    {
        if (!f.valid())
            rt.error(f.error());
        if (!rt.error())
            rt.invalid_bitmap_file_error();
    }
    return nullptr;
}
