#ifndef _PCIHDR_H
#define _PCIHDR_H
/*
 *                     OpenBIOS - free your system!
 *                            ( PCI headers )
 *
 *  This program is part of a free implementation of the IEEE 1275-1994
 *  Standard for Boot (Initialization Configuration) Firmware.
 *
 *  Copyright (C) 2001-2005 Stefan Reinauer
 *  Copyright (C) 2006 coresystems GmbH
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; version 2 of the License.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA, 02110-1301 USA
 *
 */

/* **************************************************************************
 *
 *      PCI Header and PCI Data Structures, as defined in
 *              PCI FIRMWARE SPECIFICATION, REV. 3.
 *      taken from openbios/utils/romheaders/romheaders.c
 *
 *      (C) Copyright 2005 IBM Corporation.  All Rights Reserved.
 *      Module Author:  David L. Paktor    dlpaktor@us.ibm.com
 *
 *
 **************************************************************************** */


/* **************************************************************************
 *
 *      Structures:
 *          rom_header_t        Type definition for a PCI ROM Header
 *          pci_data_t          Type definition for a PCI Data Header
 *      
 *
 *      Macros:
 *          PCI_DATA_HDR                 Construct the PCI Data Header signature
 *                                           as an integer.  Use this to create
 *                                           a constant, in order to allow its
 *                                           value to be calculated at compile-
 *                                           -time rather than at run-time.
 *          BIG_ENDIAN_WORD_FETCH        Fetch a big-endian word from 2
 *                                           unsigned chars in sequence.
 *          LITTLE_ENDIAN_WORD_FETCH     ...... little-endian word from 2 ....
 *          BIG_ENDIAN_LONG_FETCH        ...... big-endian long from 4 ...
 *          LITTLE_ENDIAN_LONG_FETCH     ...... little-endian long from 4 ....
 *          LITTLE_ENDIAN_TRIPLET_FETCH  ...... little-endian triplet from 3 ...
 *          CLASS_CODE_FETCH             Special fetch for Class-Code triplet
 *          BIG_ENDIAN_WORD_STORE        Store an integer into 2 unsigned
 *                                           chars in big-endian sequence
 *          LITTLE_ENDIAN_WORD_STORE     ..... into 2 ... little-endian ...
 *          BIG_ENDIAN_LONG_STORE        ..... into 4 ... big-endian  ... 
 *          LITTLE_ENDIAN_LONG_STORE     ..... into 4 ... little-endian ...
 *          LITTLE_ENDIAN_TRIPLET_STORE  .....   3 ... little-endian triplet ...
 *          CLASS_CODE_STORE             Special store for Class-Code triplet
 *
 **************************************************************************** */

/* **************************************************************************
 *
 *      Still to be done:
 *          The "Endian" macros are beginning to appear to be more
 *              generally useful that previously thought, and should,
 *              perhaps, be moved into types.h
 *
 **************************************************************************** */

#include "types.h"
/*  Construct the PCI Data Header signature as an integer   */
#define PCI_DATA_HDR (u32) ( ('P' << 24) | ('C' << 16) | ('I' << 8) | 'R' )

#ifndef bswap_16
#define bswap_16(x) \
	((((x) >> 8) & 0xff) | (((x) & 0xff) << 8))
#endif

#define little_word(x)  bswap_16(x)

/*  These are mnemonics for the programmer.  The compiler doesn't care...   */
#define le_u16(x) u8  x[2]
#define be_u16(x) u8  x[2]
#define le_u32(x) u8  x[4]
#define be_u32(x) u8  x[4]

/* Wire byte order is independent of the build host. Widen before
 * shifting, and evaluate each pointer and value exactly once. */
static inline u16 fcode_get_be16(const u8 *p)
{
    return ((u16)p[0] << 8) | p[1];
}

static inline u16 fcode_get_le16(const u8 *p)
{
    return ((u16)p[1] << 8) | p[0];
}

static inline u32 fcode_get_be32(const u8 *p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) |
           ((u32)p[2] << 8) | p[3];
}

static inline u32 fcode_get_le32(const u8 *p)
{
    return ((u32)p[3] << 24) | ((u32)p[2] << 16) |
           ((u32)p[1] << 8) | p[0];
}

static inline u32 fcode_get_le24(const u8 *p)
{
    return ((u32)p[2] << 16) | ((u32)p[1] << 8) | p[0];
}

static inline void fcode_put_be16(u8 *p, u16 v)
{
    p[0] = (u8)(v >> 8);
    p[1] = (u8)v;
}

static inline void fcode_put_le16(u8 *p, u16 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
}

static inline void fcode_put_be32(u8 *p, u32 v)
{
    p[0] = (u8)(v >> 24);
    p[1] = (u8)(v >> 16);
    p[2] = (u8)(v >> 8);
    p[3] = (u8)v;
}

static inline void fcode_put_le32(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
    p[3] = (u8)(v >> 24);
}

static inline void fcode_put_le24(u8 *p, u32 v)
{
    p[0] = (u8)v;
    p[1] = (u8)(v >> 8);
    p[2] = (u8)(v >> 16);
}

/* Preserve the public spelling used by toke, detok and ROM utilities. */
#define BIG_ENDIAN_WORD_FETCH(x) fcode_get_be16(x)
#define LITTLE_ENDIAN_WORD_FETCH(x) fcode_get_le16(x)
#define BIG_ENDIAN_LONG_FETCH(x) fcode_get_be32(x)
#define LITTLE_ENDIAN_LONG_FETCH(x) fcode_get_le32(x)
#define LITTLE_ENDIAN_TRIPLET_FETCH(x) fcode_get_le24(x)
#define BIG_ENDIAN_WORD_STORE(dest,x) fcode_put_be16((dest), (u16)(x))
#define LITTLE_ENDIAN_WORD_STORE(dest,x) fcode_put_le16((dest), (u16)(x))
#define BIG_ENDIAN_LONG_STORE(dest,x) fcode_put_be32((dest), (u32)(x))
#define LITTLE_ENDIAN_LONG_STORE(dest,x) fcode_put_le32((dest), (u32)(x))
#define LITTLE_ENDIAN_TRIPLET_STORE(dest,x) fcode_put_le24((dest), (u32)(x))
#define LE_U24(x) u8 x[3]
#define class_code_u24(x) u8 x[3]
#define CLASS_CODE_FETCH(x) LITTLE_ENDIAN_TRIPLET_FETCH(x)
#define CLASS_CODE_STORE(dest,x) LITTLE_ENDIAN_TRIPLET_STORE(dest,x)

typedef struct {
    be_u16(signature);
    /*
     * PCI firmware reserves bytes 02h-17h for processor-specific data.
     * For Open Firmware code type 1, PCI Bus Binding rev. 2.1 section 9
     * assigns bytes 02h-03h to the little-endian FCode program pointer.
     * Overlay that binding-specific name without changing the generic ROM
     * header layout used by other code types and by romheaders.
     */
    union {
        u8 reserved[0x16];
        le_u16(fcode_ptr);
    };
    le_u16(data_ptr);
    le_u16(padd);
} rom_header_t;


typedef struct {
    be_u32	(signature);
    le_u16	(vendor);
    le_u16	(device);
    le_u16	(vpd);
    le_u16	(dlen);
    u8	 drevision;
    class_code_u24	(class_code);
    le_u16	(ilen);
    le_u16	(irevision);
    u8	code_type;
    u8	last_image_flag;
    u16	reserved_2;
} pci_data_t;

#define PCI_DATA_STRUCT_REV  0

/*  Prototypes for functions exported from  devsupp/pci/classcodes.c   */
char *pci_device_class_name( u32 code);
char *pci_code_type_name(u8 code);



#endif   /*  _PCIHDR_H   */
