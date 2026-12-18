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
*   Filename:       dumphist.h
*   %date_modified: Mon Nov 19 17:10:33 2007 %
*   Description:
*
*****************************************************************************/


void _mill_dump_history (DR_HANDLE *mill_fd,FILE *f,int module,int channel,
                         int entries,struct mill_ver *dr_ver,int raw_dump,
                         int continuous_output);

void _mill_clear_history (DR_HANDLE *mill_fd,int module,int channel);

void _mill_dump_hist_file (FILE *in_f,unsigned start_pos,FILE *out_f,
                           int force_ver,unsigned pkt_ver);
