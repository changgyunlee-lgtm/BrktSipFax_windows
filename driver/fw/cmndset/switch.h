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
*   Filename:       switch.h
*   %date_modified: Wed Jun 10 10:19:18 2015 %
*   Description:    All definitions global to the Call Switch facility
*****************************************************************************/

#ifndef SWITCH_H
#define SWITCH_H

/* Facility                   */
#define  MILL_FACILITY_CALL_SW                       0x07

/* Event                      */
#define  CALL_SW_PCM_CONN_REPLY_EVENT                0x02
#define  CALL_SW_RESOURCE_LIST_EVENT                 0x03
#define  CALL_SW_CONN_LIST_EVENT                     0x04
#define  CALL_SW_SINGLE_CONN_EVENT                   0x05

/* Request                    */
#define  CALL_SW_PCM_CONN_REQUEST                    0x02
#define  CALL_SW_RESOURCE_LIST_REQUEST               0x03
#define  CALL_SW_CLEAR_CONNECTIONS_REQUEST           0x04
#define  CALL_SW_QUERY_CONN_REQUEST                  0x05
#define  CALL_SW_QUERY_SINGLE_CONN_REQUEST           0x06

/* Variable/Parameter         */
#define  CALL_SW_CONN_MODE_PAR                       0x03
#define  CALL_SW_PCM_CONN_SOURCE_PAR                 0x04
#define  CALL_SW_PORT_TYPE_PAR                       0x05
#define  CALL_SW_PORT_UNIT_PAR                       0x06
#define  CALL_SW_PORT_STREAM_PAR                     0x07
#define  CALL_SW_PORT_STREAM_SLOT_PAR                0x08
#define  CALL_SW_PCM_CONN_DEST_PAR                   0x09
#define  CALL_SW_PCM_CONN_REPLY_PAR                  0x0A
#define  CALL_SW_PORT_DESC_PAR                       0x0C
#define  CALL_SW_UNIT_PAR                            0x0D
#define  CALL_SW_STREAM_PAR                          0x0E
#define  CALL_SW_SLOT_PAR                            0x0F
#define  CALL_SW_PORT_CLASS_PAR                      0x10
#define  CALL_SW_CONN_NUMBER_PAR                     0x11
#define  CALL_SW_LOCAL_IP_PAR                        0x12
#define  CALL_SW_REMOTE_IP_PAR                       0x13
#define  CALL_SW_LOCAL_UDP_PORT_PAR                  0x14
#define  CALL_SW_REMOTE_UDP_PORT_PAR                 0x15
#define  CALL_SW_LOCAL_PORT_PAR                      0x16
#define  CALL_SW_REMOTE_PORT_PAR                     0x17
#define  CALL_SW_MAX_BIT_RATE_PAR                    0x18
#define  CALL_SW_PACKET_SIZE_PAR                     0x19
#define  CALL_SW_ERROR_CORRECTION_TYPE_PAR           0x1A
#define  CALL_SW_REDUNDANCY_CTRL_PAR                 0x1B
#define  CALL_SW_REDUNDANCY_IMAGE_PAR                0x1C
#define  CALL_SW_T38_VERSION_PAR                     0x1D
#define  CALL_SW_FILL_BIT_REMOVAL_PAR                0x1E
#define  CALL_SW_MMR_TRANSCODING_PAR                 0x1F
#define  CALL_SW_JBIG_TRANSCODING_PAR                0x20
#define  CALL_SW_DATA_RATE_MANAGEMENT_PAR            0x21
#define  CALL_SW_MAX_BUFFER_PAR                      0x22
#define  CALL_SW_MAX_DATAGRAM_PAR                    0x23
#define  CALL_SW_T38T30_FASTNOTIFY_PAR               0x24
#define  CALL_SW_DCHAN_VAR                           0x25
#define  CALL_SW_BCHAN_VAR                           0x26
#define  CALL_SW_MEDIA_TYPE_VAR                      0x27
#define  CALL_SW_LOCAL_RTP_IP_PAR                    0x28
#define  CALL_SW_REMOTE_RTP_IP_PAR                   0x29
#define  CALL_SW_LOCAL_RTP_PORT_PAR                  0x2A
#define  CALL_SW_REMOTE_RTP_PORT_PAR                 0x2B
#define  CALL_SW_LOCAL_RTCP_IP_PAR                   0x2C
#define  CALL_SW_REMOTE_RTCP_IP_PAR                  0x2D
#define  CALL_SW_LOCAL_RTCP_PORT_PAR                 0x2E
#define  CALL_SW_REMOTE_RTCP_PORT_PAR                0x2F
#define  CALL_SW_CODEC_PAR                           0x30
#define  CALL_SW_FRAME_DURATION_PAR                  0x31
#define  CALL_SW_SILENCE_CTRL_PAR                    0x32
#define  CALL_SW_FRAME_REPLACEMENT_PAR               0x33
#define  CALL_SW_JITTER_DEPTH_PAR                    0x35
#define  CALL_SW_REORDER_ENABLE_PAR                  0x36
#define  CALL_SW_TOS_PAR                             0x37
#define  CALL_SW_T38_TOS_PAR                         0x38
#define  CALL_SW_IP_DEBUG_LEV_VAR                    0x39
#define  CALL_SW_LOCAL_IPV6_PAR                      0x3A
#define  CALL_SW_REMOTE_IPV6_PAR                     0x3B
#define  CALL_SW_LOCAL_RTP_IPV6_PAR                  0x3C
#define  CALL_SW_REMOTE_RTP_IPV6_PAR                 0x3D
#define  CALL_SW_LOCAL_RTCP_IPV6_PAR                 0x3E
#define  CALL_SW_REMOTE_RTCP_IPV6_PAR                0x3F
#define  CALL_SW_LOCAL_SCOPEID_PAR                   0x40
#define  CALL_SW_REMOTE_SCOPEID_PAR                  0x41
#define  CALL_SW_LOCAL_RTP_SCOPEID_PAR               0x42
#define  CALL_SW_REMOTE_RTP_SCOPEID_PAR              0x43
#define  CALL_SW_LOCAL_RTCP_SCOPEID_PAR              0x44
#define  CALL_SW_REMOTE_RTCP_SCOPEID_PAR             0x45
#define  CALL_SW_KEEP_IP_PORT_OPEN_PAR               0x46
#define  CALL_SW_BYPASS_RESET_PAR                    0x47
#define  CALL_SW_IAF_MAX_DATA_RATE_PAR               0x48

// SRTP
#define  CALL_SW_SRTP_SRTP_ENABLE_PAR                0x49

// SRTP Key
#define  CALL_SW_SRTP_KEY_NUM_PAR                    0x4A
#define  CALL_SW_SRTP_LIFE_TIME_HIGH_PAR             0x4B
#define  CALL_SW_SRTP_LIFE_TIME_LOW_PAR              0x4C
#define  CALL_SW_SRTCP_LIFE_TIME_PAR                 0x4D
#define  CALL_SW_SRTP_MKI_LENGTH_PAR                 0x4E
#define  CALL_SW_SRTP_MKI_VALUE_PAR                  0x4F
#define  CALL_SW_SRTP_MASTER_KEY_LENGTH_PAR          0x50
#define  CALL_SW_SRTP_MASTER_KEY_PAR                 0x51
#define  CALL_SW_SRTP_MASTER_SALT_KEY_LENGTH_PAR     0x52
#define  CALL_SW_SRTP_MASTER_SALT_KEY_PAR            0x53

// SRTP TX
#define  CALL_SW_SRTP_TX_NUM_KEYS_PAR                0x54
#define  CALL_SW_SRTP_TX_MODE_PAR                    0x55
#define  CALL_SW_SRTP_TX_MODE_IMMEDIATE              0x1
#define  CALL_SW_SRTP_TX_MODE_WAITFOREXPIRATION      0x2
#define  CALL_SW_SRTP_TX_KEY_PAR                     0x56
#define  CALL_SW_SRTP_TX_CRYPTO_SUITE_PAR            0x57
#define  CALL_SW_SRTP_TX_AES_CM_128_HMAC_SHA1_80     0x1
#define  CALL_SW_SRTP_TX_AES_CM_128_HMAC_SHA1_32     0x2
#define  CALL_SW_SRTP_TX_AES_CM_256_HMAC_SHA1_80     0x3
#define  CALL_SW_SRTP_TX_AES_CM_256_HMAC_SHA1_32     0x4
#define  CALL_SW_SRTP_TX_KEY_DERIVATION_RATE_PAR     0x58
#define  CALL_SW_SRTP_TX_WINDOWS_SIZE_HINT_PAR       0x59
#define  CALL_SW_SRTP_TX_UNENCRYPTED_FLAG_PAR        0x5A
#define  CALL_SW_SRTCP_TX_UNENCRYPTED_FLAG_PAR       0x5B
#define  CALL_SW_SRTP_TX_UNAUTHENTICATED_FLAG_PAR    0x5C
#define  CALL_SW_SRTP_TX_LIFETIME_THRESHOLD_PAR      0x5D

// SRTP RX
#define  CALL_SW_SRTP_RX_NUM_KEYS_PAR                0x5E
#define  CALL_SW_SRTP_RX_MODE_PAR                    0x5F
#define  CALL_SW_SRTP_RX_MODE_IMMEDIATE              0x1
#define  CALL_SW_SRTP_RX_MODE_WAITFOREXPIRATION      0x2
#define  CALL_SW_SRTP_RX_KEY_PAR                     0x60
#define  CALL_SW_SRTP_RX_CRYPTO_SUITE_PAR            0x61
#define  CALL_SW_SRTP_RX_AES_CM_128_HMAC_SHA1_80     0x1
#define  CALL_SW_SRTP_RX_AES_CM_128_HMAC_SHA1_32     0x2
#define  CALL_SW_SRTP_RX_AES_CM_256_HMAC_SHA1_80     0x3
#define  CALL_SW_SRTP_RX_AES_CM_256_HMAC_SHA1_32     0x4
#define  CALL_SW_SRTP_RX_KEY_DERIVATION_RATE_PAR     0x63
#define  CALL_SW_SRTP_RX_WINDOWS_SIZE_HINT_PAR       0x64
#define  CALL_SW_SRTP_RX_UNENCRYPTED_FLAG_PAR        0x65
#define  CALL_SW_SRTCP_RX_UNENCRYPTED_FLAG_PAR       0x66
#define  CALL_SW_SRTP_RX_UNAUTHENTICATED_FLAG_PAR    0x67

// RFC 2833/4733 related
#define  CALL_SW_DTMF_PAYLOAD_TYPE_PAR               0x68
#define  CALL_SW_DTMF_PAYLOAD_TYPE_DEF               0x02  // Set default to a reserved value (2), which should never be received as a RTP packet payload type

// Do not use 0x62 and 0x77 for the above defines since they are already in use in callsw_main.c
//#define  COMMON_HOST_CONTEXT_PAR                   0x62
//#define  COMMON_DEBUG_CONTROL_VAR                  0x77





/* Defines For Tagged Values  */
#define  CALL_SW_DISCONNECT_DEF                      0x00
#define  CALL_SW_TRANSMIT_ONLY_DEF                   0x01
#define  CALL_SW_RECEIVE_ONLY_DEF                    0x02
#define  CALL_SW_FULL_DUPLEX_DEF                     0x03
#define  CALL_SW_DUPLEX_AND_SIGNALING_DEF            0x07
#define  CALL_SW_SDINV_TRANSMIT_ONLY_DEF             0x09
#define  CALL_SW_SDINV_RECEIVE_ONLY_DEF              0x0A
#define  CALL_SW_SDINV_FULL_DUPLEX_DEF               0x0B
#define  CALL_SW_SDINV_DUPLEX_AND_SIGNALING_DEF      0x0F
#define  CALL_SW_PORT_CHANNEL_DEF                    0x00
#define  CALL_SW_PORT_RESERVE_DEF                    0x01
#define  CALL_SW_PORT_MVIP_DEF                       0x02
#define  CALL_SW_PORT_PEB_DEF                        0x03
#define  CALL_SW_PORT_SCBUS_DEF                      0x04
#define  CALL_SW_PORT_H100_DEF                       0x05
#define  CALL_SW_PORT_T1_DEF                         0x06
#define  CALL_SW_PORT_E1_DEF                         0x07
#define  CALL_SW_PRI_T1_DEF                          0x08
#define  CALL_SW_PRI_E1_DEF                          0x09
#define  CALL_SW_AT_MODEM_DEF                        0x0A
#define  CALL_SW_PORT_BRI_DEF                        0x0B
#define  CALL_SW_PORT_ANALOG_LOOP_START_DEF          0x0C
#define  CALL_SW_PORT_ANALOG_DID_DEF                 0x0D
#define  CALL_SW_PORT_BUS_DEF                        0x0E
#define  CALL_SW_PORT_NETWORK_DEF                    0x0F
#define  CALL_SW_PORT_WILD_DEF                       0x10
#define  CALL_SW_PORT_PAT_GEN_DEF                    0x11
#define  CALL_SW_SUCCESS_DEF                         0x00
#define  CALL_SW_GENERIC_FAILURE_DEF                 0x01
#define  CALL_SW_UNKNOWN_CONN_MODE_DEF               0x02
#define  CALL_SW_UNKNOWN_PORT_TYPE_DEF               0x03
#define  CALL_SW_INVALID_PORT_TYPE_DEF               0x04
#define  CALL_SW_UNKNOWN_PORT_UNIT_DEF               0x05
#define  CALL_SW_INVALID_PORT_UNIT_DEF               0x06
#define  CALL_SW_INVALID_PORT_STREAM_DEF             0x07
#define  CALL_SW_INVALID_STREAM_SLOT                 0x08
#define  CALL_SW_INVALID_STREAM_SLOT_DEF             0x08
#define  CALL_SW_SLOT_ALREADY_ASSIGNED_DEF           0x09
#define  CALL_SW_SLOT_NOT_ASSIGNED_DEF               0x0A
#define  CALL_SW_UDP_TL_CLASS_DEF                    0x12
#define  CALL_SW_MODIFY_DEF                          0x40
#define  CALL_SW_DISCONN_DEF                         0x80
#define  CALL_SW_BIT_RATE_2400_DEF                   0x00
#define  CALL_SW_BIT_RATE_4800_DEF                   0x01
#define  CALL_SW_BIT_RATE_7200_DEF                   0x02
#define  CALL_SW_BIT_RATE_9600_DEF                   0x03
#define  CALL_SW_BIT_RATE_12000_DEF                  0x04
#define  CALL_SW_BIT_RATE_14400_DEF                  0x05
#define  CALL_SW_BIT_RATE_16800_DEF                  0x06
#define  CALL_SW_BIT_RATE_19200_DEF                  0x07
#define  CALL_SW_BIT_RATE_21600_DEF                  0x08
#define  CALL_SW_BIT_RATE_24000_DEF                  0x09
#define  CALL_SW_BIT_RATE_26400_DEF                  0x0A
#define  CALL_SW_BIT_RATE_28800_DEF                  0x0B
#define  CALL_SW_BIT_RATE_31200_DEF                  0x0C
#define  CALL_SW_BIT_RATE_33600_DEF                  0x0D
#define  CALL_SW_REDUNDANCY_DEF                      0x06
#define  CALL_SW_FEC_DEF                             0x07
#define  CALL_SW_LOCAL_TCF_DEF                       0x08
#define  CALL_SW_TRANSFERRED_TCF_DEF                 0x09
#define  CALL_SW_PSTN_DEF                            0x0A
#define  CALL_SW_IP_DEF                              0x0B
#define  CALL_SW_PORT_UDPTL_DEF                      0x0C
#define  CALL_SW_DISCONNECT_MODE_DEF                 0x80
#define  CALL_SW_NO_T38_LICENSE_DEF                  0x0B
#define  CALL_SW_PORT_RTP_DEF                        0x13
#define  CALL_SW_IP_PORT_INUSE_DEF                   0x14
#define  CALL_SW_INVALID_CONN_MODE_DEF               0x15
#define  CALL_SW_IP_PORT_REUSE_DEF                   0x16
#define  CALL_SW_PORT_RTCP_DEF                       0x17
#define  CALL_SW_ULAW64_DEF                          0x00
#define  CALL_SW_ALAW64_DEF                          0x08
#define  CALL_SW_FRAME_REPLACEMENT_SILENCE_DEF       0x0
#define  CALL_SW_FRAME_REPLACEMENT_PREVIOUS_DEF           0x1
#define  CALL_SW_FRAME_REPLACEMENT_PREVIOUS_HALF_AMP_DEF  0x2
#define  CALL_SW_SILENCE_CTRL_INBAND_DEF                  0xED
#define  CALL_SW_SILENCE_CTRL_SUPPRESS_DEF                0xEC

/* Defines For Capabilities  */
#define  CALL_SW_CAP_IPV4_DEF                        0x01
#define  CALL_SW_CAP_IPV6_DEF                        0x02

#endif




