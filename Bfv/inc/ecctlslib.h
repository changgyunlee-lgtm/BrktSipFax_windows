/**********@@@SOFT@@@WARE@@@COPY@@@RIGHT@@@**********************************
* DIALOGIC CONFIDENTIAL
*
* Copyright (C) 1990-2017 Dialogic Corporation. All Rights Reserved.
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
*   Filename:       ecctlslib.h
*   %date_modified: Thu Jan 14 17:31:44 2016 %
*   Description:    This is the header file for Enhanced Call Control (ECC)
*                   SIP over TLS functionality.  It is necessary because
*                   winsock.h was being included in brktsip along with winsock2.h
*                   when ecclib.h was included.
*
*****************************************************************************/



#ifndef _ecctlslib_h
#define _ecctlslib_h


typedef enum TLSMethod
{
    TLS_SSL_V2 = 0,
        /* SSL version 1. */
    TLS_SSL_V3,
        /* SSL version 2. */
    TLS_TLS_V1,
        /* TLS version 1.0. */
    TLS_TLS_V1_1,
        /* TLS version 1.1. */
    TLS_TLS_V1_2,
        /* TLS version 1.2 */
    TLS_TLS_V1_3
        /* TLS version 1.3 */
} TLSMethod;

typedef enum SipEnabledDisabled
{
    SIP_Disabled = 0,
    SIP_Enabled
}  SipEnabledDisabled;
 
#endif
