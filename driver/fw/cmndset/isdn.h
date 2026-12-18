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
*   Filename:       isdn.h
*   %date_modified: Tue Nov 20 11:36:07 2007 %
*   Description:    All definitions global to ISDN facility
*****************************************************************************/

#ifndef ISDN_H
#define ISDN_H

/* Facility                   */
#define  MILL_FACILITY_ISDN                     0x0E

/* Event                      */
#define  ISDN_CONTROL_TXRX_STARTED_EVENT        0x02
#define  ISDN_CONTROL_TXRX_FINISHED_EVENT       0x03
#define  ISDN_RESET_EVENT                       0x04

/* Request                    */
#define  ISDN_RESET_REQUEST                     0x02

/* Start/Finish               */
#define  ISDN_CONTROL_TXRX_MODE                 0x02

/* Variable/Parameter         */
#define  ISDN_VERSION_PAR                       0x02
#define  ISDN_ENDIAN_PAR                        0x03
#define  ISDN_INTERFACE_VERSION_PAR             0x04

#endif
