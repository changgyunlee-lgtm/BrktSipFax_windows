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
*   Filename:       millver.h
*   %date_modified: Mon Jun 23 14:16:17 2008 %
*   Description:    Component version information
*
*****************************************************************************/

#ifndef _mill_ver_h
#define _mill_ver_h

#include "sdk_version.h"

/* Overall driver version number. This is separate from the PIPR version
   number. */
#define MILL_V1                 SDK_MAJOR_VERSION
#define MILL_V2                 SDK_MIDDLE_VERSION
#define MILL_V3                 SDK_MINOR_VERSION
#define MILL_V4                 SDK_BUILD_NUMBER
/* Numerical combined version in the form 50401 for 5.4.1 */
#define MILL_VER_NUM            (SDK_MAJOR_VERSION * 10000 + \
                                 SDK_MIDDLE_VERSION * 100 + \
                                 SDK_MINOR_VERSION)
/* Version string in the form "A.B.C" */
#define MILL_VERSION2(a,b,c)     #a "." #b "." #c
#define MILL_VERSION1(a,b,c)     MILL_VERSION2(a,b,c)
#define MILL_DRIVER_VERSION      MILL_VERSION1(MILL_V1, MILL_V2, MILL_V3)

#define DRIVER_MAJOR_VERSION    MILL_V1
#define DRIVER_MIDDLE_VERSION   MILL_V2
#define DRIVER_MINOR_VERSION    MILL_V3
#define DRIVER_BUILD_NUMBER     MILL_V4

/*  Create version string in the format "1.2.3 Build 4"
    (major.middle.minorBbuild) */
#define MILL_DRIVER_VERSION_STR2(a,b,c,d)   #a "." #b "." #c " Build " #d
#define MILL_DRIVER_VERSION_STR1(a,b,c,d)   MILL_DRIVER_VERSION_STR2(a,b,c,d)
#define MILL_DRIVER_VERSION_STR             MILL_DRIVER_VERSION_STR1(MILL_V1, MILL_V2, MILL_V3, MILL_V4)

/* Build number. */
#define MILL_BUILD_NUM          SDK_BUILD_NUMBER

#define MILL_COPYRIGHT_STR      "Copyright ?1989-2008 Dialogic Corporation"

#endif
