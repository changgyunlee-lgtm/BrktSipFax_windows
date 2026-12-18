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
*   Filename:       ppcmds.h
*   %date_modified: Mon Nov 19 17:10:33 2007 %
*   Description:
*
*****************************************************************************/

struct facility_info {
    char *facility_name;
    char **tag_list;
    unsigned num_tags;
    char **mode_list;
    unsigned num_modes;
    char **event_list;
    unsigned num_events;
    char **request_list;
    unsigned num_requests;
};

extern char *verb_list[];
extern unsigned num_verbs;
extern struct facility_info facility_list[];
extern unsigned num_facilities;
extern struct facility_info com_fac;

char *_mill_print_cmd_info(char *str,unsigned facility,unsigned char *cmd_buf,
                           unsigned len,unsigned limit_len,int show_values,
                           int show_data, int show_len, int *err);

char *_mill_print_cmd_info_parsed(char *str,unsigned char *hard_limit,
                                  unsigned facility,unsigned verb,
                                  unsigned bit_len,unsigned specifier,
                                  unsigned char *tag_ptr,unsigned tag_len,
                                  int show_values,int show_data,int show_len,
                                  int *err);


#define FAC_LIST_SIZE 0x7f
void _mill_pp_init_tables(char *dir_name, int is_static);
