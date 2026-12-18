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
*   Filename:       line.h
*   %date_modified: Fri Nov 21 16:02:52 2014 %
*   Description:    
*
*****************************************************************************/


#ifndef _line_h_
#define _line_h_

#pragma pack(1)

#define MAX_IDSTRING            20
#define MAX_IDSTRING_LEN        20
#define MAX_FONTS               32
#define MILL_DEFAULT_FONT_ENTRY 31
#define NUM_DEBUG_CTL           4

/* Note: Initialization is done for a structure of this type. Some compilers
   have bugs with initialization of structures if packing is used and
   there are word-sized elements which do not begin on word boundaries...
   So all word sized elements come first. */
struct user_config_params {
    struct {
        unsigned facility;
        unsigned debug_var;
        unsigned debug_val;
    } debug_control[NUM_DEBUG_CTL];
    unsigned record_beep_dur;
    unsigned record_beep_freq;
    unsigned max_timeout;
    unsigned eff_pt_caps;
    unsigned country_code;
    unsigned iaf_max_bit_rate;
    int max_pagelist_len;
    unsigned int voice_timeout;
    int ced_override;
    int cabs_override;
    int dtmf_harmonic;
    unsigned dtmf_record_silthr;
    unsigned silcompr_start;
    unsigned silcompr_middle;
    unsigned restrict_res;
    unsigned cp_silence_duration;
    unsigned reorder_busy_max_dur;
    unsigned reorder_busy_min_dur;
    unsigned busy_min_dur;
    unsigned T4_recv_timer;
    unsigned T4_xmit_timer;
    unsigned T2_timer;
    unsigned flag_timer;
    unsigned T4_increment;
    char id_string[MAX_IDSTRING + 4];
    char *font_files[MAX_FONTS];
    unsigned char error_mult;
    unsigned char error_thresh;
    unsigned char error_enable;
    unsigned char voice_silence_thresh; /* voice : silence threshold */
    unsigned char voice_silence_wait;   /* voice : silence wait */
    unsigned char wink_or_immediate;
    unsigned char nrings;
    unsigned char did_digits;   /* Max is 127 digits plus null terminator */
    unsigned char tone_or_pulse;        /* 1 = pulse; 0 = tone; */
    unsigned char switch_hook;
    unsigned char v_lp_break;
    char bt_cparm[256];
    unsigned char ecm_enable;
    unsigned char max_width;
    unsigned char width_res_behavior;
    char callctrl_file[256];
    char pcpm_table_file[256];
    unsigned char did_variable;
    unsigned char line_compression;
#ifndef NO_BFT
    unsigned char bft_rcv_cap;
#endif
    unsigned char afe_config_valid;
    unsigned char afe_config_bytes[3];
    unsigned char subpwdsep;
    unsigned char dtmf_playoff;
    unsigned char dtmf_twist;
    char dtmf_thresh_voice;
    unsigned char btnsf;
    unsigned char min_length;
    unsigned char missing_wait;
    unsigned char agc;
    char v_play_gain;
    unsigned char busy_dt_ct;
    unsigned char v_record_gain;
    unsigned char play_preemph;
    unsigned char play_drc;
    unsigned char play_cdm;
    unsigned char dtmf_play_snr;
    unsigned char dtmf_rdelta;
    unsigned char v34_2400_baud_ctrl;
    unsigned char v34_ci_enable;
    unsigned char dtmf_skip_init;
    char dtmf_back_noise;
    unsigned char v34_enable;
    unsigned char adpcm_exp;
    unsigned char line_encoding;
    unsigned char badline_behavior;
    unsigned char underrun_ctrl;
    unsigned char error_mult_rtp;
    unsigned char rtp_enable;
    unsigned char dtmf_in_to_in_ratio_idle;
    unsigned char dtmf_in_to_out_ratio_idle;
    unsigned char dtmf_hi_to_lo_twist_idle;
    unsigned char dtmf_lo_to_hi_twist_idle;
    unsigned char dtmf_in_to_in_ratio_play;
    unsigned char dtmf_in_to_out_ratio_play;
    unsigned char dtmf_hi_to_lo_twist_play;
    unsigned char dtmf_lo_to_hi_twist_play;
    unsigned char dtmf_min_on_idle;
    unsigned char dtmf_min_off_idle;
    unsigned char dtmf_min_on_play;
    unsigned char dtmf_min_off_play;
    unsigned char v34_transmit_only;
    unsigned char v34_interpolator_flag;
    unsigned char dtmf_scalefactor;
    unsigned char v34_control_delay;
    unsigned char ud_reset_timer;
    unsigned char t38fillbit_enable;
    unsigned char t38_v21preamble_repeat;
    unsigned char v34_max_bit_rate;
    unsigned char allow_zero_lines;
    unsigned char iaf_enable;
    unsigned char post_dialing_enable;
    unsigned char T4_timer_mode;
    unsigned char cp_low_to_high_min;
    unsigned char cp_high_to_low_min;
    char xmt_level_override;
    char rcv_level_override;
};

/* Above values are all printed by shoparam.c via MillLineDumpStructure(). */

#pragma pack()


#endif
