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
*   Filename:       component_version.h
*   %date_modified: Mon Nov 12 17:03:36 2007 %
*   Description:    
*   This file contains the version information for one SDK component.
*
*   USAGE NOTE:
*    Before including this file, you must define:
*      #define COMPONENT_NAME  <component_name>   (no double quotes)
*      #define <component_name>_MAJOR_VERSION  <number>
*      #define <component_name>_MIDDLE_VERSION <number>
*      #define <component_name>_MINOR_VERSION  <number>
*
*    Example:
*      #define COMPONENT_NAME  BSMI
*      #define BSMI_MAJOR_VERSION  2
*      #define BSMI_MIDDLE_VERSION 0
*      #define BSMI_MINOR_VERSION  5
*
*****************************************************************************/


#ifndef _component_version_h
#define _component_version_h


#include "sdk_version.h"


/* Create <component_name>_MAJOR_VERSION, <component_name>_MIDDLE_VERSION,
          <component_name>_MINOR_VERSION */

#define C_MAJ_VER2(b)   b##_MAJOR_VERSION
#define C_MAJ_VER1(a)   C_MAJ_VER2(a)
#define C_MAJ_VER       C_MAJ_VER1(COMPONENT_NAME)

#define C_MID_VER2(b)   b##_MIDDLE_VERSION
#define C_MID_VER1(a)   C_MID_VER2(a)
#define C_MID_VER       C_MID_VER1(COMPONENT_NAME)

#define C_MIN_VER2(b)   b##_MINOR_VERSION
#define C_MIN_VER1(a)   C_MIN_VER2(a)
#define C_MIN_VER       C_MIN_VER1(COMPONENT_NAME)

/* Create string for COMPONENT_NAME */
#define VER_STRINGIZE2(b)       #b
#define VER_STRINGIZE1(a)       VER_STRINGIZE2(a)
#define COMPONENT_NAME_STR      VER_STRINGIZE1(COMPONENT_NAME)


/*  Create version string in the format "1.2.3B4"
    (major.middle.minorBbuild) */
#define C_VERSION2(a,b,c,d)     #a "." #b "." #c "B" #d
#define C_VERSION1(a,b,c,d)     C_VERSION2(a,b,c,d)
#define COMPONENT_VERSION       C_VERSION1(C_MAJ_VER, C_MID_VER, C_MIN_VER, SDK_BUILD_NUMBER)

/*  Create version string in the format "1.2.3B4.5"
    (major.middle.minorBbuild.autonumber) */
#define C_VERSION_AUTO2(a,b,c,d,e)      #a "." #b "." #c "B" #d "." #e
#define C_VERSION_AUTO1(a,b,c,d,e)      C_VERSION_AUTO2(a,b,c,d,e)
#define COMPONENT_VERSION_AUTO          C_VERSION_AUTO1(C_MAJ_VER, C_MID_VER, C_MIN_VER, SDK_BUILD_NUMBER, SDK_AUTO_NUMBER)


/*  Version string for the component: */
static char sdk_component_version_str[] = "$(@)SDKV:" SDK_VERSION_AUTO "@-@COM:" COMPONENT_NAME_STR "@-@CV:" COMPONENT_VERSION_AUTO "@-@DT:" __DATE__ "@-@TM:" __TIME__ "@-@BRKT(@)$";


#endif          /* include once */
