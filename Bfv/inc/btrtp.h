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
*   Filename:       btrtp.h
*   %date_modified: Mon Nov 12 17:03:39 2007 %
*   Description:    Defines the provided RTP fuctions
*
*****************************************************************************/

#ifndef _btrtp_h
#define _btrtp_h

#define BfvRtpEventGet MillRtpEventGet
#define BfvRtpEventControl MillRtpEventControl
#define BfvRtcpReportSend MillRtcpReportSend
#define BfvRtcpReportParse MillRtcpReportParse 

//
// Defines
//
#define RTP_MAX_CSRC                15           // for RTP, maximum number of Contributing Sources
#define RTP_MAX_RTCP_SDES_ITEMS     8            // max number of sdes items we will report
#define RTP_MAX_RTCP_BYE_REASON     256          
#define RTP_MAX_SDES_TEXT           255          // maximum text length for SDES, not including null terminator
#define QOS_MAX_METRICS             16
#define RTP_MAX_RTCP_APP_DATA       1500
#define BYE_TEXT_LEN                256
#define BLOCK_DATA_MAX              1500
//
// RTCP definitions
//
typedef enum
{
    RTCP_UNDEFINED  = 0,
    RTCP_SR         = 200,
    RTCP_RR         = 201,
    RTCP_SDES       = 202,
    RTCP_BYE        = 203,
    RTCP_APP        = 204
} rtp_rtcp_type_t;

#define RTP_EVENT_FIRST                         0x00000001
#define RTP_EVENT_RTCP_ALL                      0x00000001
#define RTP_EVENT_RTCP_SRRR                     0x00000002
#define RTP_EVENT_RTCP_SDES                     0x00000004
#define RTP_EVENT_RTCP_BYE                      0x00000008
#define RTP_EVENT_RTCP_APP                      0x00000010
#define RTP_EVENT_JITTER_FRAME_INCORRECT_ORDER  0x00000020
#define RTP_EVENT_JITTER_FRAME_OVERDUE          0x00000040
#define RTP_EVENT_JITTER_OVERFLOW               0x00000080
#define RTP_EVENT_JITTER_UNDERFLOW              0x00000100
#define RTP_EVENT_RTP_PAYLOAD_CHANGE            0x00000200
#define RTP_EVENT_PACKET_STATS                  0x00000400
#define RTP_EVENT_LAST                          RTP_EVENT_PACKET_STATS
#define RTP_EVENT_ALL                           0xFFFFFFFF

typedef unsigned int rtp_event_type_t;

//
// sdes
//
typedef enum
{
    RTCP_SDES_END   = 0,
    RTCP_SDES_CNAME = 1,
    RTCP_SDES_NAME  = 2,
    RTCP_SDES_EMAIL = 3,
    RTCP_SDES_PHONE = 4,
    RTCP_SDES_LOC   = 5,
    RTCP_SDES_TOOL  = 6,
    RTCP_SDES_NOTE  = 7,
    RTCP_SDES_PRIV  = 8
} rtp_rtcp_sdes_type_t;

typedef struct
{
    short item_type;
    short item_length;
    char* item_text;
} rtp_rtcp_sdes_item;

typedef struct
{
    unsigned csrc;                                             // [OUT]
    int total_items;                                           // [OUT]
    rtp_rtcp_sdes_item sdes_item[RTP_MAX_RTCP_SDES_ITEMS];     // [OUT]
} rtp_rtcp_sdes_chunk;

//
// reception report
//
typedef struct
{
    int ssrc;                                   // [OUT] data source being reported
    unsigned frac_lost;                         // [OUT] lost since last SR/RR
    unsigned last_seq;                          // [OUT] extended last sequence number received
    unsigned jitter;                            // [OUT] interarrival jitter
    unsigned lsr;                               // [OUT] last SR packet from this source
    unsigned dlsr;                              // [OUT] delay since last SR packet
} rtp_rtcp_rr;

// sender report (packetType=RTCP_SR)
struct sr
{
    unsigned ssrc;                              // [OUT] sender generating this report
    unsigned ntp_seconds;                       // [OUT] NTP timestamp
    unsigned ntp_fraction;                      // [OUT] ..
    unsigned rtp_timestamp;                     // [OUT] RTP timestamp
    unsigned num_packets_sent;                  // [OUT] packets sent
    unsigned num_bytes_sent;                    // [OUT] bytes sent
    rtp_rtcp_rr sr_item[31];
};

// reception report (packetType=RTCP_RR)
struct rr
{                                               
    unsigned ssrc;                              // [OUT] sender generating this report
    rtp_rtcp_rr rr_item[31];                    // [OUT]
};

// source description (packetType=RTCP_SDES)
struct sdes
{
    rtp_rtcp_sdes_chunk sdes_chunk[31];
    
};

// source description (packetType=RTCP_SDES)
struct sdes_send
{
    rtp_rtcp_sdes_type_t sdes_type;
    char                 sdes_text[255];
    
};

// bye (packetType=RTCP_BYE)
struct bye
{
    unsigned ssrc[31];                          // [IN/OUT] list of sender and contributing sources
    short reason_length;                        // [IN/OUT] length of disconnect reason
    char reason[RTP_MAX_RTCP_BYE_REASON];       // [IN/OUT] reason for the disconnection
};

// application specific (packetType=RTCP_APP)
struct app
{
    int app_data_len;
    char app_data[RTP_MAX_RTCP_APP_DATA];
};

//
// RTCP report structure
//
// Note: this is the expanded report structure, used between the API and the application
//       the API compresses/decompresses this data when communicating with the PPC
struct rtp_rtcp
{
    int version;                                // version of RTP/RTCP
    int pad_flag;                               // whether RTCP packet contained padding octets
    int report_count;                           // number of internal parts in report
    int packet_length;                          // length of RTCP packet in 32-bit words
    rtp_rtcp_type_t packet_type;                // [IN/OUT] RTCP packet type
    union
    {
        struct sr        u_sr;
        struct rr        u_rr;
        struct sdes      u_sdes;
        struct sdes_send u_sdes_send;
        struct bye       u_bye;
        struct app       u_app;
    } u_reports;

    // internal use only
    char block_data[BLOCK_DATA_MAX];
    char* block_data_ref;
    int block_data_length;
};

struct rtp_packet_stats
{
    unsigned num_packets;                       // [OUT]
    unsigned num_octets;                        // [OUT]
    unsigned num_packets_lost;                  // [OUT] (receive only)
    unsigned interarrival_jitter;               // [OUT] (receive only) estimate of the statistical variance of the RTP interarrival time in milliseconds.
                                                // detailed computational algorithms found in RFC1889.
    unsigned avg_transmission_delay;            // [OUT] (receive only) estimate of network latency in milliseconds.
                                                // detailed definition in RFC1889 and RFC2705 2.3.5 (pg 48).
};

//
// RTP header structure
//
struct rtp_rtp_header
{
    unsigned payload_type;                      // [OUT] payload type
    unsigned seq_num;                           // [OUT] sequence number
    unsigned timestamp;                         // [OUT] timestamp
    unsigned contrib_count;                     // [OUT] contributor count
    unsigned csrc[RTP_MAX_CSRC];                // [OUT] list of contributing sources
};

//
// event report
//
struct rtp_event
{
    rtp_event_type_t event_type;                // [IN/OUT] type of event, e.g. RTP_QOS_RVALUE

    union
    {
        struct rtp_rtp_header rtp_header;       // [OUT]
        struct rtp_rtcp rtcp_data;              // [OUT]
        struct rtp_packet_stats packet_stats;   // [OUT]
    } u;
};

//
// Event controls argument structure
//
struct args_rtp_event_control
{
    // Input fields:
    MILL_LINE *dest_lp;                         // [IN] alternate reply destination
    unsigned timeout;                           // [IN] Time to block (in ms) when waiting for an event when using BfvRtpGetEvent()
    int event_enable;                           // [IN] 0 to disable, 1 to enable
    int event_module_num;                       // [OUT]
    int event_channel_num;                      // [OUT]
    struct rtp_event event_info;

    // Results:
    RES res;
};

#endif /*_btrtp_h */

#ifdef MILL_DO_PROTOS

B_APIE1 int B_APIE2 MillRtpEventGet (MILL_LINE *lp, struct args_rtp_event_control *args);
B_APIE1 int B_APIE2 MillRtpEventControl (MILL_LINE *lp, struct args_rtp_event_control *args);
B_APIE1 int B_APIE2 MillRtcpReportSend(MILL_LINE* lp,struct args_rtp_event_control *args);
B_APIE1 int B_APIE2 MillRtcpReportParse(MILL_LINE *lp, struct args_rtp_event_control *args);

#endif
