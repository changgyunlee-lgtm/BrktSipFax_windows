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
*   Filename:       vtty.h
*   %date_modified: Tue Nov 20 11:36:45 2007 %
*   Description:    All definitions global to the Tele Ctrl facility
*****************************************************************************/

#ifndef VTTY_H
#define VTTY_H

/* Facility                   */
#define  MILL_FACILITY_VTTY                                 0x0D

/* Event                      */
#define  VTTY_STARTED_EVENT                                 0x02
#define  VTTY_FINISHED_EVENT                                0x03
#define  VTTY_BUSY_EVENT                                    0x04

/* Start/Finish               */
#define  VTTY_INTERACTIVE_MODE                              0x02
//added by %%ght 11/19/04: to define different START mode for vtty merged to CLI
//need to be used by the cmd.specifier
#define  VTTY_INTERNAL_MFG_MODE								0x03
#define  VTTY_INTERNAL_TECH_MODE                            0x04
#define  VTTY_INTERNAL_DEV_MODE                             0x05

#endif
