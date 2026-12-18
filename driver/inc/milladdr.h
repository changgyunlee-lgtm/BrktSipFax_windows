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
*   Filename:       milladdr.h
*   %date_modified: Mon Nov 30 17:52:54 2015 %
*   Description:
*
*****************************************************************************/

#ifndef M_ADDR_DEFINED
#define M_ADDR_DEFINED

#ifdef PKTV0_OR_V1
#ifdef M_KERNEL
extern unsigned char M_ADDR_WILDCARD;
extern unsigned char M_ADDR_MASK;
#else
extern unsigned _mill_pkt_version;
#if defined(MILL_API_H) && !defined(MILL_SOURCE_COMPILE)
#define _mill_pkt_version _mill_pkt_version_exp
#endif
#define M_ADDR_WILDCARD \
    ((_mill_pkt_version == 0) ? ((unsigned)0x7F) : ((unsigned)0xFF))
#define M_ADDR_MASK \
    ((_mill_pkt_version == 0) ? ((unsigned)0x7F) : ((unsigned)0xFF))
#endif
#else
#define M_ADDR_WILDCARD                 ((unsigned char)0xFF)
#define M_ADDR_MASK                     ((unsigned char)0xFF)
#endif
#define M_ADDR_MAX_COMPONENT_VALUE      (M_ADDR_WILDCARD - 1)
#define DENSE_APP_MODULE (M_ADDR_WILDCARD - 1)

/* As long as multiple packet versions are supported, the values
   of the macros M_ADDR_WILDCARD, M_ADDR_MASK, and
   M_ADDR_MAX_COMPONENT_VALUE are not valid until after the first driver
   access. */

/* This one is an upper limit no matter which packet version is in use */
#define M_ADDR_COMPONENT_UPPER_LIM      0xFE


#pragma pack (1)
struct m_mill_addr {
    unsigned char mm_bFacility;
    unsigned char mm_bChannel;
    unsigned char mm_bModule;
    unsigned char mm_bMachine;
};
#pragma pack ()

typedef struct m_mill_addr MILL_ADDR;

#endif
