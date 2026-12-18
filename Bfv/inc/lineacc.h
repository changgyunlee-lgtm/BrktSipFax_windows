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
*   Filename:       lineacc.h
*   %date_modified: Mon Nov 12 17:03:34 2007 %
*   Description:    Line Structure access functions. Documented only as macros.
*
*****************************************************************************/


M_APIE1 enum line_state * M_APIE2 MillLineStateAccess(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillLineUnitGet(MILL_LINE *lp);
M_APIE1 MILL_ADDR M_APIE2 MillLineDestAddrGet(MILL_LINE *lp);
M_APIE1 MILL_ADDR M_APIE2 MillLineAppAddrGet(MILL_LINE *lp);
M_APIE1 MILL_ADDR * M_APIE2 MillLineSrcAddrAccess(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillLineCapCheck(MILL_LINE *lp,unsigned cap);
M_APIE1 AOC_INFO * M_APIE2 MillLineAocInfoGet(MILL_LINE *lp);
M_APIE1 FAX_RES ** M_APIE2 MillLineFaxResAccess(MILL_LINE *lp);
M_APIE1 struct dcs_info * M_APIE2 MillLineDcsGet(MILL_LINE *lp);
M_APIE1 struct dis_dtc_info * M_APIE2 MillLineDisDtcGet(MILL_LINE *lp);
M_APIE1 unsigned * M_APIE2 MillLinePageCtAccess(MILL_LINE *lp);
M_APIE1 M_CB1 int (* M_CB2 * M_APIE2 MillLinePriReqFuncAccess(MILL_LINE *lp))
     (MILL_LINE *lp,char *arg);
M_APIE1 char ** M_APIE2 MillLinePriReqArgAccess(MILL_LINE *lp);
M_APIE1 M_CB1 void (* M_CB2 * M_APIE2
                    MillLinePageComplFuncAccess(MILL_LINE *lp))
     (MILL_LINE *lp,int stage,char *arg);
M_APIE1 char ** M_APIE2 MillLinePageComplArgAccess(MILL_LINE *lp);
M_APIE1 struct user_config_params * M_APIE2 MillLineConfigStructAccess
     (MILL_LINE *lp);
M_APIE1 struct country_phone_info * M_APIE2 MillLinePhoneStructAccess
     (MILL_LINE *lp);
M_APIE1 unsigned char * M_APIE2 MillLineAlertCtlAccess(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillSizeGet(void);
M_APIE1 M_CB1 void (* M_CB2 * M_APIE2
                    MillLineIncomingCmdFuncAccess(MILL_LINE *lp))
     (MILL_LINE *lp,struct args_packet *args);
M_APIE1 unsigned M_APIE2 MillLineErrorIntrGet(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillLineErrorIntrDataSizeGet(MILL_LINE *lp);
M_APIE1 unsigned char *M_APIE2 MillLineErrorIntrDataGet(MILL_LINE *lp);
M_APIE1 char *M_APIE2 MillLineErrorIntrMsgGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillLineIntrOverrunGet(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillLineFontDownloaded(MILL_LINE *lp,
                                                unsigned font_no,
                                                struct args_fax *args);

M_APIE1 int M_APIE2 MillFirmBootRomMajorGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmBootRomMiddleGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmBootRomMinorGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmBootRomBuildGet(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillFirmBootRomAutoNumGet(MILL_LINE *lp);
M_APIE1 char * M_APIE2 MillFirmBootRomDateGet(MILL_LINE *lp);
M_APIE1 char * M_APIE2 MillFirmBootRomCommentGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmCtrlProcMajorGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmCtrlProcMiddleGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmCtrlProcMinorGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmCtrlProcBuildGet(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillFirmCtrlProcAutoNumGet(MILL_LINE *lp);
M_APIE1 char * M_APIE2 MillFirmCtrlProcDateGet(MILL_LINE *lp);
M_APIE1 char * M_APIE2 MillFirmCtrlProcCommentGet(MILL_LINE *lp);
M_APIE1 int M_APIE2 MillFirmDspMajorGet(MILL_LINE *lp, int n);
M_APIE1 int M_APIE2 MillFirmDspMiddleGet(MILL_LINE *lp, int n);
M_APIE1 int M_APIE2 MillFirmDspMinorGet(MILL_LINE *lp, int n);
M_APIE1 int M_APIE2 MillFirmDspBuildGet(MILL_LINE *lp, int n);
M_APIE1 unsigned M_APIE2 MillFirmDspAutoNumGet(MILL_LINE *lp, int n);
M_APIE1 char * M_APIE2 MillFirmDspDateGet(MILL_LINE *lp, int n);
M_APIE1 char * M_APIE2 MillFirmDspCommentGet(MILL_LINE *lp, int n);
M_APIE1 int M_APIE2 MillFirmNumDspsGet(MILL_LINE *lp);

M_APIE1 void ** M_APIE2 MillLinePrivateUserDataAccess(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillLineDriverVersionGet(MILL_LINE *lp);

M_APIE1 int M_APIE2 MillLineVadStateGet(MILL_LINE *lp);
M_APIE1 unsigned M_APIE2 MillLineVadBPGet(MILL_LINE *lp);

M_APIE1 unsigned M_APIE2 MillLineFaxT30RcvMcfFskGet(MILL_LINE *lp);
