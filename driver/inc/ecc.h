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
*   Filename:       ecc.h
*   %date_modified: Thu Jun 26 10:21:02 2014 %
*   Description:    All definitions global to the ECC facility
*
*****************************************************************************/

#ifndef ECC_H
#define ECC_H

/* Facility                   */
#define  MILL_FACILITY_ECC                      0x12

/* Event                      */
#define  ECC_BCHANNEL_STATE_CHANGE_EVENT        0x01
#define  ECC_COMMAND_ERROR_EVENT                0x02
#define  ECC_EVENT_MONITOR_STARTED_EVENT        0x03
#define  ECC_EVENT_MONITOR_FINISHED_EVENT       0x04
#define  ECC_MASTER_READY_EVENT                 0x05
#define  ECC_STATUS_MONITOR_STARTED_EVENT       0x06
#define  ECC_STATUS_MONITOR_FINISHED_EVENT      0x07
#define  ECC_STATUS_UPDATE_EVENT                0x08
#define  ECC_MODULE_INFO_EVENT                  0x09
#define  ECC_FLASH_HOOK_SENT_EVENT              0x0A
#define  ECC_CALL_ON_HOLD_EVENT                 0x0B
#define  ECC_CALL_RETRIEVED_EVENT               0x0C
#define  ECC_TRANSFER_COMPLETED_EVENT           0x0D
#define  ECC_CAPABILITIES_EVENT                 0x0E
#define  ECC_PORT_CONFIG_EVENT                  0x0F
#define  ECC_LOOP_CUR_LOST_EVENT                0x10
#define  ECC_CALL_DIVERTED_EVENT                0x11
#define  ECC_CALL_DIVERT_TIMEOUT_EVENT          0x12
#define  ECC_CALL_DIVERT_REJECTED_EVENT         0x13
#define  ECC_MEDIA_NEGOTIATED_EVENT             0x14
#define  ECC_CONNECT_EVENT                      0x15

/* Request                    */
#define  ECC_RING_DETECT_REQUEST                0x01
#define  ECC_MAKE_CALL_REQUEST                  0x02
#define  ECC_ANSWER_CALL_REQUEST                0x03
#define  ECC_DROP_CALL_REQUEST                  0x04
#define  ECC_BCHANNEL_STATE_REQUEST             0x05
#define  ECC_SET_ACTIVE_REQUEST                 0x06
#define  ECC_SLAVE_CONNECT_REQUEST              0x07
#define  ECC_MODULE_INFO_REQUEST                0x08
#define  ECC_FLASH_HOOK_REQUEST                 0x09
#define  ECC_HOLD_CALL_REQUEST                  0x0A
#define  ECC_RETRIEVE_CALL_REQUEST              0x0B
#define  ECC_COMPLETE_TRANSFER_REQUEST          0x0C
#define  ECC_GET_CAPABILITIES_REQUEST           0x0D
#define  ECC_GET_PROTOCOL_REQUEST               0x0E
#define  ECC_DIVERT_CALL_REQUEST                0x0F
#define  ECC_FORWARD_DIVERT_REQUEST             0x10
#define  ECC_SEND_ALERTING_REQUEST              0x11
#define  ECC_STATIC_RING_DETECT_REQUEST         0x12
#define  ECC_NEGOTIATE_MEDIA_REQUEST            0x13
#define  ECC_EVENT_FILTER_REQUEST               0x14
#define  ECC_SET_CAPABILITIES_REQUEST           0x15
#define  ECC_SET_USER_SIP_HEADERS_REQUEST       0x16
#define  ECC_GET_SIP_HEADERS_REQUEST            0x17

/* Start/Finish               */
#define  ECC_EVENT_MONITOR_MODE                 0x01
#define  ECC_STATUS_MONITOR_MODE                0x02

/* Variable/Parameter         */
#define  ECC_MODULE_ID_PAR                      0x01
#define  ECC_TRUNK_ID_PAR                       0x02
#define  ECC_CALLED_PARTY_PAR                   0x03
#define  ECC_CALLING_PARTY_PAR                  0x04
#define  ECC_PRESENTATION_PAR                   0x05
#define  ECC_SCREENING_PAR                      0x06
#define  ECC_ENQUIRY_PAR                        0x07
#define  ECC_CALL_PROTOCOL_PAR                  0x08
#define  ECC_CALL_TYPE_PAR                      0x09
#define  ECC_ANSWER_CODE_PAR                    0x0A
#define  ECC_IDLE_CAUSE_PAR                     0x0B
#define  ECC_RING_MODE_PAR                      0x0C
#define  ECC_CHANNEL_ID_PAR                     0x0D
#define  ECC_COMMAND_ID_PAR                     0x0E
#define  ECC_ERROR_CODE_PAR                     0x0F
#define  ECC_BCHANNEL_STATE_PAR                 0x10
#define  ECC_BCHANNEL_ENABLED_PAR               0x11
#define  ECC_PORT_ID_PAR                        0x12
#define  ECC_BCHANNEL_ID_PAR                    0x13
#define  ECC_NEEDS_CALL_PROGRESS_PAR            0x14
#define  ECC_AOC_TYPE_PAR                       0x15
#define  ECC_AOC_CURRENCY_MULTI_PAR             0x16
#define  ECC_AOC_CHARGE_PAR                     0x17
#define  ECC_REDIRECT_PARTY_PAR                 0x18
#define  ECC_ORIGINAL_PARTY_PAR                 0x19
#define  ECC_CALLED_PARTY_SUB_ADDR_PAR          0x1A
#define  ECC_CALLING_PARTY_SUB_ADDR_PAR         0x1B
#define  ECC_AUTO_RESET_PAR                     0x1C
#define  ECC_REDIRECT_REASON_PAR                0x1D
#define  ECC_LAYER1_STATE_PAR                   0x1E
#define  ECC_LAYER2_STATE_PAR                   0x1F
#define  ECC_PORT_INFO_PAR                      0x20
#define  ECC_NUM_BCHANNEL_PAR                   0x21
#define  ECC_START_BCHANNEL_PAR                 0x22
#define  ECC_END_BCHANNEL_PAR                   0x23
#define  ECC_SECOND_CHANNEL_ID_PAR              0x24
#define  ECC_SECOND_MODULE_ID_PAR               0x25
#define  ECC_SECOND_PORT_ID_PAR                 0x26
#define  ECC_SECOND_BCHANNEL_ID_PAR             0x27
#define  ECC_TRANSFER_TYPE_PAR                  0x28
#define  ECC_TRANSFER_GROUP_PAR                 0x29
#define  ECC_CALLS_ON_HOLD_PAR                  0x2A
#define  ECC_IE_COUNT_PAR                       0x2B
#define  ECC_IE_DATA_PAR                        0x2C
#define  ECC_IDLE_CAUSE_LOCATION_PAR            0x2D
#define  ECC_PORT_CONFIG_PAR                    0x2E
#define  ECC_NETWORK_ALARM_PAR                  0x2F
#define  ECC_NETWORK_ERROR_PAR                  0x30
#define  ECC_SD_REMOTE_ANSWER_HACK_PAR          0x31
#define  ECC_LINE_ENCODING_PAR                  0x32
#define  ECC_NAME_IDENT_PAR                     0x33
#define  ECC_NAME_CHAR_SET_PAR                  0x34
#define  ECC_REDIRECT_COUNTER_PAR               0x35
#define  ECC_REDIRECT_ORIGINAL_REASON_PAR       0x36
#define  ECC_CONNECTED_NUM_PAR                  0x37
#define  ECC_MONITOR_FACILITY_PAR               0x38
#define  ECC_MONITOR_CHANNEL_PAR                0x39
#define  ECC_MONITOR_MODULE_PAR                 0x3A
#define  ECC_MONITOR_MACHINE_PAR                0x3B
#define  ECC_OVERRIDE_CALLING_PLAN_PAR          0x3C
#define  ECC_OVERRIDE_CALLING_TYPE_PAR          0x3D
#define  ECC_MEDIA_TYPE_PAR                     0x3E
#define  ECC_T38_CONNECT_PAR                    0x3F
#define  ECC_GENERATE_CED_PAR                   0x40
#define  ECC_FAX_PASSTHROUGH_PAR                0x41
#define  ECC_EVENT_FILTER_PAR                   0x42
#define  ECC_EVENT_FILTER_ENABLE_PAR            0x43
#define  ECC_REFERRED_ID_PAR                    0x44
#define  ECC_IDLE_SUBCAUSE_PAR                  0x45
#define  ECC_IPV6_SUPPORTED_PAR                 0x46
#define  ECC_CONNECTED_NUM_TYPE_PAR             0x47
#define  ECC_CONNECTED_NUM_PLAN_PAR             0x48
#define  ECC_CONNECTED_NUM_PRESENTATION_PAR     0x49
#define  ECC_CONNECTED_NUM_SCREENING_PAR        0x4A
#define  ECC_TRANSPORT_TYPE_PAR                 0x4B
#define  ECC_CP_VALUE_PAR                       0x4C
#define  ECC_IAF_SUPPORTED_PAR                  0x4D
#define  ECC_IAF_MAX_BIT_RATE_PAR               0x4E
#define  ECC_SIP_HEADER_NAME_PAR                0x4F
#define  ECC_SIP_HEADER_VALUE_PAR               0x50
#define  ECC_FAX_MEDIA_FEATURE_TAG_PAR          0x51
#define  ECC_FALLBACK_RTP_REINVITE_PAR          0x52
#define  ECC_SIP_HEADER_DATA_LEN_PAR            0x53
#define  ECC_SIP_HEADER_DATA_FLAGS_PAR          0x54
#define  ECC_SIP_HEADER_DATA_PAR                0x55
#define  ECC_OVERRIDE_CALLED_PLAN_PAR           0x56
#define  ECC_OVERRIDE_CALLED_TYPE_PAR           0x57
#define  ECC_SIP_CALL_ID_PAR                    0x58
#define  ECC_RETRY_NUMBER_PAR                   0x59

/* Defines For Tagged Values  */
#define  ECC_CALL_TYPE_DEFAULT_DEF              0x00
#define  ECC_CALL_TYPE_VOICE_DEF                0x01
#define  ECC_CALL_TYPE_MODEM_DEF                0x02
#define  ECC_CALL_TYPE_AUTO_DEF                 0x63
#define  ECC_ERROR_OK_DEF                       0x00
#define  ECC_ERROR_TRUNK_OOS_DEF                0x01
#define  ECC_ERROR_BAD_DIALSTRING_DEF           0x02
#define  ECC_ERROR_COMMS_DEF                    0x03
#define  ECC_ERROR_MODULE_NOT_FOUND_DEF         0x04
#define  ECC_ERROR_CHANNEL_NOT_FOUND_DEF        0x05
#define  ECC_ERROR_INVALID_STATE_DEF            0x06
#define  ECC_ERROR_SYSTEM_DEF                   0x07
#define  ECC_ERROR_GLARE_DEF                    0x08
#define  ECC_ERROR_NON_SUPPORTED_FEATURE_DEF    0x09
#define  ECC_ERROR_BADPARAMETER_DEF             0x0A
#define  ECC_CP_NONE_DEF                        0x00
#define  ECC_CP_FAIL_ONLY_DEF                   0x01
#define  ECC_CP_FULL_DEF                        0x02
#define  ECC_STATE_DOWN_DEF                     0x00
#define  ECC_STATE_RUNNING_DEF                  0x01
#define  ECC_XFER_NONE                          0x00
#define  ECC_XFER_SINGLE                        0x01
#define  ECC_XFER_TWO_CHAN                      0x02
#define  ECC_XFER_ALL                           0x03
#define  ECC_XFER_TWO_CHAN_NEEDS_NAILUP         0x04
#define  ECC_DIVERT_NONE                        0x00
#define  ECC_DIVERT_UNCONDITIONAL               0x01
#define  ECC_DIVERT_BUSY                        0x02
#define  ECC_DIVERT_NO_RESPONSE                 0x03
#define  ECC_LAYER_1_DEF                        0x00
#define  ECC_LAYER_2_DEF                        0x01
#define  ECC_PORT_DOWN_DEF                      0x00
#define  ECC_PORT_RUNNING_DEF                   0x01
#define  ECC_ALARM_NONE_DEF                     0x00
#define  ECC_ALARM_LOS_DEF                      0x01
#define  ECC_ALARM_RAI_DEF                      0x02
#define  ECC_ALARM_AIS_DEF                      0x04
#define  ECC_ERROR_NONE_DEF                     0x0000
#define  ECC_ERROR_FRAMING_DEF                  0x0001
#define  ECC_ERROR_CRC_DEF                      0x0002
#define  ECC_ERROR_BPV_DEF                      0x0004
#define  ECC_ERROR_SLIP_DEF                     0x0008
#define  ECC_ERROR_Q1_POWER_DEF                 0x0010
#define  ECC_ERROR_Q2_POWER_DEF                 0x0020
#define  ECC_ERROR_Q3_POWER_DEF                 0x0040
#define  ECC_ERROR_Q4_POWER_DEF                 0x0080
#define  ECC_ERROR_Q5_POWER_DEF                 0x0100
#define  ECC_ERROR_Q6_POWER_DEF                 0x0200

#endif
