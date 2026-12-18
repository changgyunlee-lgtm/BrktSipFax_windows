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
*   Filename:       dialdb.h
*   %date_modified: Mon Nov 12 17:03:34 2007 %
*   Description:    Check for _dialdb_h_ to avoid defining all this stuff.
*   Done because of QNX 2 restrictions.
*
*****************************************************************************/


#ifndef _dialdb_h_
#define _dialdb_h_

#pragma pack(1)

#define MAX_PHONE_SIZE 80

/* Times in the dialdb structure are the standard UNIX long time() format */
/* For 64-bit platforms, only the lower 32-bits are used */
struct dialdb {
    char phone_num[MAX_PHONE_SIZE];     /* Phone number, compacted form */
    unsigned next_dial_time;    /* Next valid dial time */
    unsigned reference_time;    /* Time of entry in database */
    unsigned short wrong_count; /* Count of wrong calls to number */
    unsigned short unsucc_count;/* Count of unsuccessful calls to number */
    unsigned short total_count; /* Count of calls to number when two limits
                                   are in effect. */
    unsigned short flags;       /* Status of number */
};

#define DLFLG_LAST_WRONG        0x0001
#define DLFLG_LAST_UNSUCC       0x0002
#define DLFLG_BLACK_MANUAL      0x0004
#define DLFLG_BLACK_WRONG       0x0008
#define DLFLG_BLACK_UNSUCC      0x0010
#define DLFLG_BLACK_SUM         0x0020
#define DLFLG_NOT_FIRST_CALL    0x0040
#define DLFLG_WR_LMT            0x0080
#define DLFLG_UNS_LMT           0x0100
#define DLFLG_SUM_LMT           0x0200

#define DL_REASON_NONE          0
#define DL_REASON_WRONG_DELAY   1
#define DL_REASON_UNSUCC_DELAY  2
#define DL_REASON_BLACK_PRE     3
#define DL_REASON_BLACK_MANUAL  4
#define DL_REASON_BLACK_WRONG   5
#define DL_REASON_BLACK_UNSUCC  6
#define DL_REASON_BLACK_SUM     7
#define DL_REASON_WRONG_LMT     8
#define DL_REASON_UNSUCC_LMT    9
#define DL_REASON_SUM_LMT       10
#define DL_REASON_TRK_UNS_DELAY 11
#define DL_REASON_UNKNOWN       99


#pragma pack()

#endif
