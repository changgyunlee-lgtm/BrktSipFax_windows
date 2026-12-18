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
*   Filename:       parsepkt.h
*   %date_modified: Mon Nov 19 17:10:33 2007 %
*   Description:
*
*****************************************************************************/

/* Portable way to declare an item as unaligned. */
#ifndef MILL_UNALIGNED
#ifdef _WIN64
#define MILL_UNALIGNED UNALIGNED
#else
#define MILL_UNALIGNED
#endif
#endif

unsigned _mill_parseextbyte(unsigned char * MILL_UNALIGNED *pkt);
unsigned _mill_parseextshort(unsigned char * MILL_UNALIGNED *pkt);
unsigned _mill_parsenbytes(unsigned char * MILL_UNALIGNED *pkt,unsigned n);
#ifdef PKTV0_OR_V1
int _mill_getcmdfrompkt(unsigned char *pkt_buf,unsigned len,
                        MILL_UNALIGNED unsigned *flags,
                        MILL_ADDR *dest_addr,MILL_ADDR *src_addr,
                        MILL_UNALIGNED unsigned *facility,
                        unsigned char * MILL_UNALIGNED *cmd_ptr,
                        MILL_UNALIGNED unsigned *cmd_len,int sent);
#else
int _mill_getcmdfrompkt(unsigned char *pkt_buf,unsigned len,
                        MILL_UNALIGNED unsigned *flags,
                        MILL_ADDR *dest_addr,MILL_ADDR *src_addr,
                        MILL_UNALIGNED unsigned *facility,
                        unsigned char * MILL_UNALIGNED *cmd_ptr,
                        MILL_UNALIGNED unsigned *cmd_len);
#endif
int _mill_parsepktheader(unsigned char * MILL_UNALIGNED *pkt_buf,unsigned len,
                         MILL_UNALIGNED unsigned *stored_len,
                         MILL_UNALIGNED unsigned *flags,
                         MILL_ADDR *dest_addr,MILL_ADDR *src_addr);
int _mill_parsecmd(unsigned char *cmd_buf, unsigned cmd_len,
                   MILL_UNALIGNED unsigned *cmd_verb,
                   MILL_UNALIGNED unsigned *bit_len,
                   MILL_UNALIGNED unsigned *cmd_specifier,
                   unsigned char * MILL_UNALIGNED *tag_ptr,
                   MILL_UNALIGNED unsigned *total_tag_len);
int _mill_gettaggedvalues(unsigned char * MILL_UNALIGNED *tag_ptr,
                          MILL_UNALIGNED unsigned *total_tag_len,
                          MILL_UNALIGNED unsigned *tag_len,
                          MILL_UNALIGNED unsigned *tag_id,
                          MILL_UNALIGNED unsigned *tag_type,
                          MILL_UNALIGNED unsigned *tag_data_len,
                          unsigned char * MILL_UNALIGNED *tag_data_ptr,
                          unsigned cmd_verb);
int _mill_parsetaggedvalueint(unsigned char * MILL_UNALIGNED *tag_data_ptr,
                              MILL_UNALIGNED unsigned *tag_data_len,
                              unsigned tag_type,
                              MILL_UNALIGNED unsigned *int_size,
                              int *result);

#ifdef PKTV0_OR_V1
extern unsigned _mill_pkt_version;
#endif
