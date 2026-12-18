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
*   Filename:       ip_cc.h
*   %date_modified: Mon Sep 21 21:40:32 2015 %
*   Description:    All definitions global to the IP_CC facility
*
*****************************************************************************/

#ifndef IP_CC_H
#define IP_CC_H

/* Facility                   */
#define  MILL_FACILITY_IP_CC                    0x13

/* Event                      */
#define IP_CC_SETUP_IND_EVENT                   0x01
#define IP_CC_SETUP_ACK_EVENT                   0x02
#define IP_CC_CONN_ACK_EVENT                    0x03
#define IP_CC_CONNECT_EVENT                     0x04
#define IP_CC_ALERTING_EVENT                    0x05
#define IP_CC_HOLD_EVENT                        0x06
#define IP_CC_RETRIEVE_EVENT                    0x07
#define IP_CC_HOLD_ACK_EVENT                    0x08
#define IP_CC_RETRIEVE_ACK_EVENT                0x09
#define IP_CC_DISCONNECT_EVENT                  0x0A
#define IP_CC_CLEAR_EVENT                       0x0B
#define IP_CC_RELEASE_EVENT                     0x0C
#define IP_CC_ERROR_EVENT                       0x0D
#define IP_CC_CP_EVENT                          0x0E
#define IP_CC_RECONFIGURE_EVENT                 0x0F
#define IP_CC_RING_DETECT_ENABLED_EVENT         0x10
#define IP_CC_OUTBOUND_STARTED_EVENT            0x11
#define IP_CC_IP_PORT_BUSY_EVENT                0x12
#define IP_CC_TONE_START_COMMAND_EVENT          0x13
#define IP_CC_TONE_FINISH_COMMAND_EVENT         0x14
#define IP_CC_MEDIA_NEGOTIATED_EVENT            0x15
#define IP_CC_PROCEEDING_EVENT                  0x16
#define IP_CC_INBOUND_SIP_HEADERS_EVENT         0x17
#define IP_CC_HOST_STATUS_NOTIFY_STARTED_EVENT  0x18
#define IP_CC_HOST_STATUS_NOTIFY_FINISHED_EVENT 0x19
#define IP_CC_HOST_STATUS_NOTIFY_EVENT          0x1A
#define IP_CC_HOST_STATUS_CHANGE_NOTIFY_EVENT   0x1B
#define IP_CC_PROCEEDING_HEADERS_EVENT          0x1C


/* Request                    */
#define IP_CC_RING_DETECT_REQUEST               0x01
#define IP_CC_SETUP_REQUEST                     0x02
#define IP_CC_RELEASE_REQUEST                   0x03
#define IP_CC_CLEAR_REQUEST                     0x04
#define IP_CC_SEND_ALERTING_REQUEST             0x05
#define IP_CC_CONNECT_REQUEST                   0x06
#define IP_CC_HOLD_REQUEST                      0x07
#define IP_CC_RETRIEVE_REQUEST                  0x08
#define IP_CC_TRANSFER_REQUEST                  0x09
#define IP_CC_USER_MSG_REQUEST                  0x0A
#define IP_CC_RECONFIGURE_REQUEST               0x0B
#define IP_CC_IP_PORT_AVAILABLE_REQUEST         0x0C
#define IP_CC_SET_ACTIVE_REQUEST                0x0D
#define IP_CC_TONE_STARTED_NOTIFY_REQUEST       0x0E
#define IP_CC_TONE_FINISHED_NOTIFY_REQUEST      0x0F
#define IP_CC_NEGOTIATE_MEDIA_REQUEST           0x10
#define IP_CC_RESET_REQUEST                     0x11
#define IP_CC_SET_CAPABILITIES_REQUEST          0x12
#define IP_CC_SET_USER_SIP_HEADERS_REQUEST      0x13
#define IP_CC_HOST_STATUS_REQUEST               0x14
#define IP_CC_HOST_STATUS_NOTIFY_REQUEST        0x15

/* Start/Finish               */

/* Variable/Parameter         */
#define IP_CC_CALL_STATE_PAR                    0x01
#define IP_CC_USER_REF_PAR                      0x02
#define IP_CC_STACK_REF_PAR                     0x03
#define IP_CC_IE_COUNT_PAR                      0x04
#define IP_CC_IE_DATA_PAR                       0x05
#define IP_CC_BOST_CHANNEL_PAR                  0x06
#define IP_CC_BOST_MODULE_PAR                   0x07
#define IP_CC_TRANSFER_STACK_REF_PAR            0x08
#define IP_CC_CALLED_ADDRESS_PAR                0x09
#define IP_CC_CALLING_ADDRESS_PAR               0x0A
#define IP_CC_DIVERT_ADDRESS_PAR                0x0B
#define IP_CC_CAUSE_CODE_PAR                    0x0C
#define IP_CC_USER_MSG_PAR                      0x0D
#define IP_CC_CALL_TYPE_PAR                     0x0E
#define IP_CC_COMMAND_CODE_PAR                  0x0F
#define IP_CC_MEDIA_IP_ADDRESS_PAR              0x10
#define IP_CC_MEDIA_AUDIO_IP_PORT_NUM_PAR       0x11
#define IP_CC_MEDIA_IMAGE_IP_PORT_NUM_PAR       0x12
#define IP_CC_ERROR_CODE_PAR                    0x13
#define IP_CC_NEEDS_CALL_PROGRESS_PAR           0x14
#define IP_CC_TONE_DURATION_PAR                 0x15
#define IP_CC_TONE_FREQUENCY_PAR                0x16
#define IP_CC_MEDIA_TYPE_PAR                    0x17
#define IP_CC_T38_CONNECT_PAR                   0x18
#define IP_CC_GENERATE_CED_PAR                  0x19
#define IP_CC_CALL_PROTOCOL_PAR                 0x1A
#define IP_CC_FAX_PASSTHROUGH_PAR               0x1B
#define IP_CC_PRESENTATION_PAR                  0x1C
#define IP_CC_SCREENING_PAR                     0x1D
#define IP_CC_DIVERT_REASON_PAR                 0x1E
#define IP_CC_DIVERT_COUNTER_PAR                0x1F
#define IP_CC_ORIGINAL_PARTY_PAR                0x20
#define IP_CC_ORIGINAL_REASON_PAR               0x21
#define IP_CC_NAME_IDENT_PAR                    0x22
#define IP_CC_NAME_CHAR_SET_PAR                 0x23
#define IP_CC_REFERRED_ID_PAR                   0x24
#define IP_CC_SUBCAUSE_CODE_PAR                 0x25
#define IP_CC_CAUSE_LOCATION_PAR                0x26
#define IP_CC_MEDIA_IP_FAMILY_PAR               0x27
#define IP_CC_MEDIA_IP_ADDRESS2_PAR             0x28
#define IP_CC_MEDIA_IP_FAMILY2_PAR              0x29
#define IP_CC_MEDIA_IP_PREFERENCE_PAR           0x2A
#define IP_CC_MEDIA_IP_SCOPE_ID_PAR             0x2B
#define IP_CC_CALL_TRANSPORT_PAR                0x2C
#define IP_CC_IAF_SUPPORTED_PAR                 0x2D
#define IP_CC_IAF_MAX_BIT_RATE_PAR              0x2E
#define IP_CC_SIP_HEADER_NAME_PAR               0x2F
#define IP_CC_SIP_HEADER_VALUE_PAR              0x30
#define IP_CC_FAX_MEDIA_FEATURE_TAG_PAR         0x31
#define IP_CC_FALLBACK_RTP_REINVITE_PAR         0x32
#define IP_CC_SIP_HEADER_DATA_LEN_PAR           0x33
#define IP_CC_SIP_HEADER_DATA_FLAGS_PAR         0x34
#define IP_CC_SIP_HEADER_DATA_PAR               0x35
#define IP_CC_HOST_STATUS_NOTIFY_TYPE_PAR       0x36
#define IP_CC_HOST_STATUS_GATEWAY_STATUS_PAR    0x37
#define IP_CC_HOST_STATUS_GATEWAY_RESPONSE_PAR  0x38
#define IP_CC_SIP_CALL_ID_PAR                   0x39
#define IP_CC_RETRY_NUMBER_PAR                  0x3A


/* Defines For Tagged Values  */
#define IP_CC_WAIT_FOR_CALL_DEF                 0x01
#define IP_CC_INBOUND_DETECTED_DEF              0x02
#define IP_CC_OUTBOUND_STARTED_DEF              0x03
#define IP_CC_OUTBOUND_INITIATED_DEF            0x04
#define IP_CC_OUTBOUND_ALERTING_DEF             0x05
#define IP_CC_INBOUND_ANSWERING_DEF             0x06
#define IP_CC_ACTIVE_DEF                        0x07
#define IP_CC_CLEARING_DEF                      0x08
#define IP_CC_IDLE_DEF                          0x09
#define IP_CC_RELEASING_DEF                     0x0A
#define IP_CC_MEDIA_IN_OFFER_RECEIVED_DEF       0x0B
#define IP_CC_MEDIA_IN_OFFER_ANSWERED_DEF       0x0C
#define IP_CC_MEDIA_OUT_QUERY_DEVICE_DEF        0x0D
#define IP_CC_MEDIA_OUT_OFFER_SENT_DEF          0x0E
#define IP_CC_MEDIA_NEGOTIATED_DEF              0x0F
#define IP_CC_MEDIA_NEGOTIATED_ACK_DEF          0x10
#define IP_CC_MEDIA_WAIT_RENEGOTIATE_DEF        0x11
#define IP_CC_MEDIA_CONNECTING_DEF              0x12
#define IP_CC_MEDIA_CONNECTED_DEF               0x13
#define IP_CC_MEDIA_CLEARING_DEF                0x14
#define IP_CC_MEDIA_IDLE_DEF                    0x15
#define IP_CC_MEDIA_FAILED_DEF                  0x16
#define IP_CC_MEDIA_SETUP_IMAGE_CONNECT_DEF     0x17
#define IP_CC_MEDIA_SETUP_AUDIO_CONNECT_DEF     0x18
#define IP_CC_DNS_LOOKUP_INITIATED_DEF          0x19
#define IP_CC_OUTBOUND_PROCEEDING_DEF           0x1A
#define IP_CC_SETTING_USER_HEADERS_DEF          0x1B
#define IP_CC_MEDIA_MODIFYING_DEF               0x1C

/* IP_CC Host Module Notifications */
#define IP_CC_NOTIFY_GATEWAY_STATUS_DEF         0x01
#define IP_CC_GATEWAY_STATUS_DOWN_DEF           0x00
#define IP_CC_GATEWAY_STATUS_UP_DEF             0x01

#endif
