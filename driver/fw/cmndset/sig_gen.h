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
*   Filename:       sig_gen.h
*   %date_modified: Tue Nov 20 11:36:25 2007 %
*   Description:    All definitions global to the Signal Gen facility
*****************************************************************************/

#ifndef SIG_GEN_H
#define SIG_GEN_H

/* Facility                   */ 
#define  MILL_FACILITY_SIGNAL_GENERATION        0x06

/* Event                      */ 
#define  SIG_GEN_TONE_STARTED_EVENT             0x02
#define  SIG_GEN_DTMF_STARTED_EVENT             0x02
#define  SIG_GEN_DTMF_FINISHED_EVENT            0x03
#define  SIG_GEN_TONE_FINISHED_EVENT            0x03
#define  SIG_GEN_CP_STARTED_EVENT               0x04
#define  SIG_GEN_CP_FINISHED_EVENT              0x05
#define  SIG_GEN_TONE_PAT_STARTED_EVENT         0x06
#define  SIG_GEN_TONE_PAT_FINISHED_EVENT        0x07

/* Start/Finish               */ 
#define  SIG_GEN_DTMF_MODE                      0x02
#define  SIG_GEN_TONE_MODE                      0x02
#define  SIG_GEN_CP_MODE                        0x03
#define  SIG_GEN_TONE_PAT_MODE                  0x04

/* Variable/Parameter         */ 
#define  SIG_GEN_SIGNAL_LENGTH_PAR              0x02
#define  SIG_GEN_TONE_POST_SILENCE_PAR          0x03
#define  SIG_GEN_DTMF_POST_SILENCE_PAR          0x03
#define  SIG_GEN_TONE_VALUE_PAR                 0x04
#define  SIG_GEN_DTMF_VALUE_PAR                 0x04
#define  SIG_GEN_CP_VALUE_PAR                   0x05
#define  SIG_GEN_TONE_GROUP_PAR                 0x06
#define  SIG_GEN_TONE_DESC_PAR                  0x07
#define  SIG_GEN_FREQUENCY_PAR                  0x08
#define  SIG_GEN_ATTEN_PAR                      0x09
#define  SIG_GEN_COUNT_PAR                      0x0A
#define  SIG_GEN_DTMF_LOW_LEVEL_VAR             0x0B
#define  SIG_GEN_DTMF_HIGH_LEVEL_VAR            0x0C
#define  SIG_GEN_DATA_LEVEL_VAR                 0x0D
#define  SIG_GEN_TONE_GEN_TYPE_PAR              0x0E
#define  SIG_GEN_LEVEL_PAR                      0x0F

/* Defines For Tagged Values  */ 
#define  SIG_GEN_DIALTONE_DEF                   0x01
#define  SIG_GEN_RING_DEF                       0x02
#define  SIG_GEN_BUSY_DEF                       0x03
#define  SIG_GEN_REORDER_DEF                    0x04
#define  SIG_GEN_CAP_MF_DEF                     0x01
#define  SIG_GEN_CAP_CP_DEF                     0x02
#define  SIG_GEN_CAP_PATTERN_DEF                0x04
#define  SIG_GEN_DTMF_12_TONE_DEF               0x0C
#define  SIG_GEN_DTMF_16_TONE_DEF               0x10
#define  SIG_GEN_R1_TONE_DEF                    0x11
#define  SIG_GEN_R2_FORWARD_TONE_DEF            0x12
#define  SIG_GEN_R2_BACKWARD_TONE_DEF           0x13
#define  SIG_GEN_NAMED_TONE_DEF                 0x15
#define  SIG_GEN_NAMED_TONE_ANSAM_DEF           0x1
#endif
