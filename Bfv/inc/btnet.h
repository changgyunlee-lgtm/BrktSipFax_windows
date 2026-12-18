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
*   Filename:       api_sys.h
*   %date_modified: Fri Oct  8 23:59:25 2010 %
*   Description:    This file contains various system-dependent includes or
*   defines which are used by applications (and possibly the API source).
*
*****************************************************************************/


#ifndef BT_NET_H
#define BT_NET_H

#include "btmib.h"

#pragma pack(1)

struct bt_in_addr
{
    union
    {
        struct {
            unsigned char s_b1, s_b2, s_b3, s_b4;
        } S_un_b;
        struct {
            unsigned short s_w1, s_w2;
        } S_un_w;
        unsigned int S_addr;
        unsigned long S_junk;     // To maintain union/structure size
    } S_un;
};

struct bt_sockaddr_in
{
    short sin_family;
    unsigned short sin_port;
    struct bt_in_addr sin_addr;
    char sin_zero[8];
};

#define BT_MAC_ADDR_LEN         6
#define BT_IP_ADDR_LEN          4
#define BT_IPV6_ADDR_LEN        16

struct bt_in6_addr
{
    union
    {
        unsigned char _S6_u8[16];
        unsigned int  _S6_u32[4];
        bt_uint64      _S6_u64[2];
    } _S6_un;
};

struct bt_sockaddr_in6
{
    short          sin6_family;   /* AF_INET6 */
    unsigned short sin6_port;     /* transport layer port # */
    unsigned int   sin6_flowinfo; /* reserved */
    struct bt_in6_addr sin6_addr; /* IPv6 Address */
    unsigned int   sin6_scope_id; /* set of interfaces for a scope */
};

#define _BT_SS_MAXSIZE    128  /* Implementation specific max size */
#define _BT_SS_ALIGNSIZE  (sizeof(bt_int64)) /* Implementation specific desired alignment */
#define _BT_SS_PAD1SIZE   (_BT_SS_ALIGNSIZE - (sizeof(bt_uint8) + sizeof(bt_sa_family_t)))
#define _BT_SS_PAD2SIZE   (_BT_SS_MAXSIZE - (sizeof(bt_sa_family_t) + _BT_SS_PAD1SIZE + _BT_SS_ALIGNSIZE))

typedef unsigned short bt_sa_family_t;

struct bt_sockaddr_storage
{
    bt_uint8     __ss_len;        /* address length */
    bt_sa_family_t  __ss_family;     /* address family */
    /* Following fields are implementation specific */
    char         __ss_pad1[_BT_SS_PAD1SIZE];
                  /* 6 byte pad, this is to make implementation */
                  /* specific pad up to alignment field that */
                  /* follows explicit in the data structure */
    bt_int64     __ss_align;
                  /* field to force desired structure */
                  /* storage alignment */
    char         __ss_pad2[_BT_SS_PAD2SIZE];
                  /* 112 byte pad to achieve desired size, */
                  /* _BT_SS_MAXSIZE value minus size of ss_len, */
                  /* __ss_family, __ss_pad1, __ss_align fields is 112 */
};


#define BT_AF_INET      IP_FAMILY_IPV4    /* Internet IPv4 Address Family */
#define BT_AF_INET6     IP_FAMILY_IPV6    /* Internet IPv6 Address Family */


/* All new fields for an argument structure must be added to the end of
   the structure. Compatibility support must also be added to appropriate
   internal source files, as well.
*/

struct args_network_config {
    RES res;
    MCONST char *configFile;
    unsigned configType;
    unsigned unit;
    unsigned ARPflush;
    unsigned set_trunkType;
    unsigned trunkType;
    unsigned set_trunkMember1;
    unsigned trunkMember1;
    unsigned set_trunkMember2;
    unsigned trunkMember2;
    unsigned set_enableDHCP;
    unsigned enableDHCP;
    unsigned set_localAddr;
    struct bt_sockaddr_in localAddr;
    unsigned set_localNetmask;
    struct bt_sockaddr_in localNetmask;
    unsigned set_gateway1;
    struct bt_sockaddr_in gateway1;
    unsigned set_serviceType;
    unsigned serviceType;
    unsigned serviceTypeHint;
    unsigned set_speed;
    unsigned speed;
    unsigned set_duplex;
    unsigned duplex;
    unsigned set_flowControl;
    unsigned flowControl;
    unsigned set_ARPTimeout;
    unsigned ARPTimeout;
    unsigned char MAC[BT_MAC_ADDR_LEN];
};

/* All new fields for an argument structure must be added to the end of
   the structure. Compatibility support must also be added to appropriate
   internal source files, as well.
*/

struct args_network_query {
    RES res;
    unsigned unit;
    unsigned report_mask;
    IF_MIB intrf;
    ENet_MIB ethernet;
    IP_MIB ip;
    ICMP_MIB icmp;
    IPRouting_MIB routing;
    ARP_MIB arp;
    UDP_MIB udp;
};

/* All new fields for an argument structure must be added to the end of
   the structure. Compatibility support must also be added to appropriate
   internal source files, as well.
*/


#pragma pack()

#endif


#ifdef MILL_DO_PROTOS

B_APIE1 int B_APIE2 MillNetworkConfigSet(MILL_LINE *lp,
                                         struct args_network_config *args);
B_APIE1 int B_APIE2 MillNetworkConfigGet(MILL_LINE *lp,
                                         struct args_network_config *args);
B_APIE1 int B_APIE2 MillNetworkConfigSave(MILL_LINE *lp,
                                          struct args_network_config *args);
B_APIE1 int B_APIE2 MillNetworkQuery(MILL_LINE *lp,
                                     struct args_network_query *args);

#endif
