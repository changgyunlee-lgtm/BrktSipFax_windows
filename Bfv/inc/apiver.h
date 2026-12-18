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
*   Filename:       apiver.h
*   %date_modified: Mon Jun 23 14:18:41 2008 %
*   Description:    This file defines the API version information.
*
*****************************************************************************/


#ifndef _api_ver_h
#define _api_ver_h

#include "sdk_version.h"

#define API_V1                  SDK_MAJOR_VERSION
#define API_V2                  SDK_MIDDLE_VERSION
#define API_V3                  SDK_MINOR_VERSION
#define API_V4                  SDK_BUILD_NUMBER
/* Numerical combined version in the form 0500000401 for 5.4.1 */
/* This allows for a fully combined format of MMIIImmmnn, where
   MM is the major version, at most 21,
   mmm is the middle version, at most 999,
   nn is the minor version, at most 99,
   III is the interface number, at most 999.
 */
#define API_VER_NUM             (SDK_MAJOR_VERSION * 100000000 + \
                                 SDK_MIDDLE_VERSION * 100 + \
                                 SDK_MINOR_VERSION)
/* Version string in the form "A.B.C" */
#define API_VERSION2(a,b,c)     #a "." #b "." #c
#define API_VERSION1(a,b,c)     API_VERSION2(a,b,c)
#define API_VERSION             API_VERSION1(API_V1, API_V2, API_V3)

// define version
#define BFV_API_MAJOR_VERSION       API_V1
#define BFV_API_MIDDLE_VERSION      API_V2
#define BFV_API_MINOR_VERSION       API_V3
#define BFV_API_BUILD_NUMBER        API_V4

/* Component Version number */
#define BFV_API_VERSION2(a,b,c,d)   #a "." #b "." #c " Build " #d
#define BFV_API_VERSION1(a,b,c,d)   BFV_API_VERSION2(a,b,c,d)
#define BFV_API_VERSION             BFV_API_VERSION1(API_V1, API_V2, API_V3, API_V4)

/* Build number */
#define MILL_API_BUILD_NUM      SDK_BUILD_NUMBER

#define MILL_API_COPYRIGHT_STR  "Copyright ?1989-2008 Dialogic Corporation"

#define BROOKTROUT_MILLENNIAL

#endif
