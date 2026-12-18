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
*   Filename:       atmodem.h
*   %date_modified: Tue Nov 20 11:35:37 2007 %
*   Description:    All definitions global to the AT Modem facility definitions global to the Admin facility
*****************************************************************************/

 
#ifndef ATMODEM_H
#define ATMODEM_H

/* Facility                   */
#define  MILL_FACILITY_AT_MODEM                0x03

/* Event                      */
#define  AT_MODEM_STATUS_EVENT                 0x02
#define  AT_MODEM_LINE_STATUS_EVENT            0x03
#define  AT_MODEM_FLOW_STATUS_EVENT            0x04
#define  AT_MODEM_RCV_FLUSH_COMPLETE_EVENT     0x05
#define  AT_MODEM_TRANSMITTER_EMPTY_EVENT      0x06
#define  AT_MODEM_STARTED_EVENT                0x07
#define  AT_MODEM_FINISHED_EVENT               0x08

/* Request                    */
#define  AT_MODEM_STATUS_REG_REQUEST           0x02
#define  AT_MODEM_FLOW_STATUS_REQUEST          0x03
#define  AT_MODEM_TRANSMIT_FLUSH_REQUEST       0x04
#define  AT_MODEM_RECEIVE_FLUSH_REQUEST        0x05
#define  AT_MODEM_TRANSMITTER_EMPTY_REQUEST    0x06

/* Start/Finish               */
#define  AT_MODEM_MODE                         0x02

/* Variable/Parameter         */
#define  AT_MODEM_BPS_RATE_VAR                 0x02
#define  AT_MODEM_LINE_CONTROL_VAR             0x03
#define  AT_MODEM_XON_CHAR_VAR                 0x04
#define  AT_MODEM_XOFF_CHAR_VAR                0x05
#define  AT_MODEM_CTRL_REG_VAR                 0x06
#define  AT_MODEM_HNDSHK_FLOW_CTRL_VAR         0x07
#define  AT_MODEM_XON_LIMIT_VAR                0x08
#define  AT_MODEM_XOFF_LIMIT_VAR               0x09
#define  AT_MODEM_STATUS_PAR                   0x0A
#define  AT_MODEM_LINE_STATUS_PAR              0x0B
#define  AT_MODEM_HOLD_REASONS_PAR             0x0C
#define  AT_MODEM_CHARS_RECEIVED_PAR           0x0D
#define  AT_MODEM_CHARS_TRANSMITTED_PAR        0x0E

/* Defines For Tagged Values  */
#define  AT_MODEM_DATA_5_DEF                   0x00
#define  AT_MODEM_DATA_6_DEF                   0x01
#define  AT_MODEM_DATA_7_DEF                   0x02
#define  AT_MODEM_DATA_8_DEF                   0x03
#define  AT_MODEM_DATA_MASK_DEF                0x03
#define  AT_MODEM_STOP_1_DEF                   0x00
#define  AT_MODEM_STOP_1_5_DEF                 0x04
#define  AT_MODEM_STOP_2_DEF                   0x04
#define  AT_MODEM_STOP_MASK_DEF                0x04
#define  AT_MODEM_PARITY_NONE_DEF              0x00
#define  AT_MODEM_PARITY_ODD_DEF               0x08
#define  AT_MODEM_PARITY_EVEN_DEF              0x18
#define  AT_MODEM_PARITY_MARK_DEF              0x28
#define  AT_MODEM_PARITY_SPACE_DEF             0x38
#define  AT_MODEM_PARITY_MASK_DEF              0x38
#define  AT_MODEM_BREAK_DEF                    0x40
#define  AT_MODEM_DTR_DEF                      0x01
#define  AT_MODEM_RTS_DEF                      0x02
#define  AT_MODEM_OUT1_DEF                     0x04
#define  AT_MODEM_OUT2_DEF                     0x08
#define  AT_MODEM_DTR_MASK_DEF                 0x03
#define  AT_MODEM_DTR_CTRL_DEF                 0x01
#define  AT_MODEM_DTR_HNKSHK_DEF               0x02
#define  AT_MODEM_CTS_HNKSHK_DEF               0x08
#define  AT_MODEM_DSR_HNDSHK_DEF               0x10
#define  AT_MODEM_DCD_HNDSHK_DEF               0x20
#define  AT_MODEM_HANDSHAKE_MASK_DEF           0x38
#define  AT_MODEM_DSR_SENSITIVITY_DEF          0x40
#define  AT_MODEM_ERROR_ABORT_DEF              0x8000
#define  AT_MODEM_CTRL_INVALID_DEF             0x7F84
#define  AT_MODEM_AUTO_TRANSMIT_DEF            0x10000
#define  AT_MODEM_AUTO_RECEIVE_DEF             0x20000
#define  AT_MODEM_ERROR_CHAR_DEF               0x40000
#define  AT_MODEM_NULL_STRIPPING_DEF           0x80000
#define  AT_MODEM_BREAK_CHAR_DEF               0x100000
#define  AT_MODEM_RTS_MASK_DEF                 0xC00000
#define  AT_MODEM_RTS_CTRL_DEF                 0x400000
#define  AT_MODEM_RTS_HNDSHK_DEF               0x800000
#define  AT_MODEM_TRANSMIT_TOGGLE_DEF          0xC00000
#define  AT_MODEM_XOFF_CONTINUE_DEF            0x80000000
#define  AT_MODEM_FLOW_INVALID_DEF             0x7F200000
#define  AT_MODEM_INBAND_FC_OUT_DEF            0x1000000
#define  AT_MODEM_INBAND_FC_IN_DEF             0x2000000
#define  AT_MODEM_MSR_DCTS_DEF                 0x01
#define  AT_MODEM_MSR_DDRS_DEF                 0x02
#define  AT_MODEM_MSR_TERI_DEF                 0x04
#define  AT_MODEM_MSR_DDCD_DEF                 0x08
#define  AT_MODEM_MSR_CTS_DEF                  0x10
#define  AT_MODEM_MSR_DSR_DEF                  0x20
#define  AT_MODEM_MSR_RI_DEF                   0x40
#define  AT_MODEM_MSR_DCD_DEF                  0x80
#define  AT_MODEM_ERROR_OVERRUN_DEF            0x02
#define  AT_MODEM_ERROR_PARITY_DEF             0x04
#define  AT_MODEM_ERROR_FRAMING_DEF            0x08
#define  AT_MODEM_ERROR_BREAK_DEF              0x10
#define  AT_MODEM_TX_WAITING_FOR_CTS_DEF       0x01
#define  AT_MODEM_TX_WAITING_FOR_DSR_DEF       0x02
#define  AT_MODEM_TX_WAITING_FOR_DCD_DEF       0x04
#define  AT_MODEM_TX_WAITING_FOR_XON_DEF       0x08
#define  AT_MODEM_TX_WAITING_ON_BREAK_DEF      0x10
#define  AT_MODEM_RX_WAITING_FOR_DSR_DEF       0x20
#define  AT_MODEM_TX_WAITING_XOFF_SENT_DEF     0x40


#endif
