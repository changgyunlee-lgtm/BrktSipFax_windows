/**********@@@SOFT@@@WARE@@@COPY@@@RIGHT@@@**********************************
* DIALOGIC CONFIDENTIAL
*
* Copyright (C) 1990-2008 Dialogic Corporation. All Rights Reserved.
* The source code contained or described herein and all documents related
* to the source code ("Material") are owned by Dialogic Corporation or its
* suppliers or licensors. Title to the Material remains with Dialogic Corporation
* or its suppliers and licensors. The Material contains trade secrets and
* proprietary and confidential information of Dialogic or its suppliers and
* licensors. The Material is protected by worldwide copyright and trade secret
* laws and treaty provisions. No part of the Material may be used, copied,
* reproduced, modified, published, uploaded, posted, transmitted, distributed,
* or disclosed in any way without Dialogic's prior express written permission.
*
* No license under any patent, copyright, trade secret or other intellectual
* property right is granted to or conferred upon you by disclosure or delivery
* of the Materials, either expressly, by implication, inducement, estoppel or
* otherwise. Any license under such intellectual property rights must be
* express and approved by Dialogic in writing.
*
***********************************@@@SOFT@@@WARE@@@COPY@@@RIGHT@@@**********/
/****************************************************************************
*
*   Filename:       misc.h
*   %date_modified: Mon Nov 12 17:03:35 2007 %
*   Description:    
*
*****************************************************************************/


#define PCX_UPPER_Y_OFF         6
#define PCX_LOWER_Y_OFF         10
#define PCX_WIDTH_OFF           66
#define DCX_ID                  987654321L
#define DCX_MAX_PAGES           1023

#if defined(MSDOS) || defined(CDOS) || defined(WINNT) || defined(__OS2__) || defined(WIN95)
#define USES_FAT_FILESYSTEM
#endif

#define MAX_BOARDS 16
#define MAX_CHANS_PER_BOARD 253
#define MAX_NUM_UNITS (MAX_BOARDS * MAX_CHANS_PER_BOARD)

#if defined(MILL_LITTLE_ENDIAN) && defined(MILL_BIG_ENDIAN)
Error, both endian symbols defined.
#elif defined(MILL_BIG_ENDIAN)
#define BYTE_SWAP_SHORT(v) \
    v = (((unsigned short)((v) & 0xff)) << 8) | \
        (((unsigned short)((v) & 0xff00)) >> 8);
#define BYTE_SWAP_LONG(v) \
    v = (((unsigned)((v) & 0xff)) << 24) | \
        (((unsigned)((v) & 0xff00)) << 8) | \
        (((unsigned)((v) & 0xff0000)) >> 8) | \
        (((unsigned)((v) & 0xff000000)) >> 24);
M_APIE1 int M_APIE2 _mill_fread_short(void *buf,unsigned size,
                                      unsigned num,FILE *fp);
M_APIE1 int M_APIE2 _mill_fwrite_short(void *buf,unsigned size,
                                       unsigned num,FILE *fp);
M_APIE1 int M_APIE2 _mill_fread_long(void *buf,unsigned size,
                                     unsigned num,FILE *fp);
M_APIE1 int M_APIE2 _mill_fwrite_long(void *buf,unsigned size,
                                      unsigned num,FILE *fp);
#elif defined(MILL_LITTLE_ENDIAN)
#define _mill_fread_short fread
#define _mill_fwrite_short fwrite
#define _mill_fread_long fread
#define _mill_fwrite_long fwrite
#else
Error, endian symbol not defined.
#endif
