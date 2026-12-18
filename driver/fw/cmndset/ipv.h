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
*   Filename:       ipv.h
*   %date_modified: Tue Nov 20 11:36:02 2007 %
*   Description:    All definitions global to the IP Voice facility
*****************************************************************************/

#ifndef IPV_H
#define IPV_H

/* Facility               */ 
#define  MILL_FACILITY_IP_VOICE                 0x0A

/* Event                  */ 
#define  IPV_HOST_MODE_STARTED_EVENT             0x02
#define  IPV_HOST_MODE_FINISHED_EVENT            0x03
#define  IPV_RTP_MODE_STARTED_EVENT              0x04
#define  IPV_RTP_MODE_FINISHED_EVENT             0x05
#define  IPV_IVR_MODE_STARTED_EVENT              0x06
#define  IPV_IVR_MODE_FINISHED_EVENT             0x07
#define  IPV_HOST_FRAME_TICK_EVENT               0x08
#define  IPV_RTP_FRAME_TICK_EVENT                0x09
#define  IPV_IVR_FRAME_TICK_EVENT                0x0A

/* Start/Finish           */ 
#define  IPV_HOST_MODE                           0x02
#define  IPV_RTP_MODE                            0x03
#define  IPV_IVR_MODE                            0x04

/* Variable/Parameter     */ 
#define  IPV_VOICE_SUBCHANNEL_VAR                0x02
#define  IPV_START_MESSAGE_PAR                   0x03
#define  IPV_BITSTREAM_ADDR_PAR                  0x04
#define  IPV_CMD_ADDR_PAR                        0x05
#define  IPV_DEBUG_ADDR_PAR                      0x06
#define  IPV_DSP_VERSION_PAR                     0x07
#define  IPV_EVENT_FRAME_PAR                     0x96
#define  IPV_BITSTREAM_TO_HOST_PAR               0x97

/* defines                */
#define IPV_START_GATEWAY_DEF                            0x86
#define IPV_START_TRACE_DEF                              0x87
#define IPV_START_HOST_DATA_READY_DEF                    0x89


#endif
