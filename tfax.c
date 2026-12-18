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
*   Filename:       tfax.c
*   %date_modified: Tue Oct  8 11:25:30 2013 %
*   Description:    Sample fax send/recv demonstrates TIFF faxcall i/f
*   The tfax program uses the TIFF-F file fax sending and receiving routines
*   to send and receive facsimiles.
*
*****************************************************************************/


#include "btlib.h"
#include "iisdn.h"
#include <string.h>

typedef int BOOL;
#define TRUE 1
#define FALSE 0

#define MAX_SPEED_4800  1
#define MAX_SPEED_9600  2
#define MAX_SPEED_14400 3
#define MAX_SPEED_33600 4

int done;
BOOL send_mode = FALSE, recv_mode = FALSE;
int expect_another;

char g_szLineState[128];



void process_results BT_ARGS((BTLINE *lp,FAX_RES *fres,time_t duration));
void process_aoc BT_ARGS((BTLINE *lp));
void process_call_info BT_ARGS((CALL_RES *call_res));
void dowork(BTLINE *lp, char *name, char *snum);

int SendFax( BTLINE *lp, char* pszTifImgName, int nEcmYN, char* pszLocalId, int nStartPageForSend, char* pszRemoteFaxId, int* pnSenfPageCnt, char* pszFaxHangup, char* pszErrMsg);

void GetLineState(BTLINE *lp, INT8 pnLineState, char* pszLineStateName);
int dump_func BT_ARGS((TFILE *tp,struct ifd_field *ifd,char *arg));
int MonitorCallProgress BT_ARGS((BTLINE *lp, char *arg));
void Process_InCall_Info BT_ARGS((CALL_RES *call_res, char* pszAni, char* pszDnis));
int GetPageCntOfTiff(const char* pszTiffName, char* pszErrMsg);
char* PrintCallState(int nCallState);
void GetFaxResult(BTLINE *lp, FAX_RES *fres, int* pbEcmYN, char* pszFormat, char* pszSpeed, char* pszMediaType, char* pszFinalPhase);
int ProcessCallDropRelease(BTLINE *lp, struct args_cc* pArgsCC);
int SetT30Param(BTLINE *lp, int nModType, int nCompressType, int nTxGain, int nRxGain, char* pszErrMsg);
char * Print_PriCauseVaule(int causeVal);
char* GetT30HangupCode(int nLineStatusCode, int nDir);

void
usage()
{
    printf("usage: tfax [-u <unitno>] [-v] -s <phoneno> <tiff_file>\n");
    printf("or:    tfax [-u <unitno>] [-v] -r <tiff_file>\n");
    printf("\tu = unit number (fax card)\n");
    printf("\ts = send mode\n");
    printf("\tr = receive mode\n");
    printf("\tv = turn on API debug mode\n");
    exit( 1 );
}

int
main(int argc, char **argv)
{
    extern int optind;
    extern char *optarg;
    int c;
    BTLINE *lp = NULL;
    int unit;
    char *name;
    char *snum;
    struct args_line_admin args;
    struct args_debug_mode args_debug;
    BTERR bterr;
	struct args_tiff hTiff;
	TFILE * phTiffFile;

	int nPageCntOfTiff;
	char szErrMsg[256];
	
    
    BT_API_SET_VER();
    
    unit = 0;
    snum = ",1234";
    
    while ( (c = getopt( argc, argv, "u:s:rv" )) != EOF )
    {
        switch ( c )
        {
          case 'u':
            unit = atoi( optarg );
            break;
          case 's':
            send_mode = TRUE;
            snum = optarg;
            break;
          case 'r':
            recv_mode = TRUE;
            break;
          case 'v':
            BT_ZERO(args_debug);
            args_debug.mode = DEBUG_ALL;
            args_debug.options = API_DBG_MODE_SET;
            BfvDebugModeSetAdv(&args_debug);
            break;
          default:
            usage();
        }
    }
    
    if ( optind+1 != argc || (!send_mode && !recv_mode) )
        usage();

    name = argv[ optind ];

	
    
    BT_ZERO(args);
    args.unit = unit;
	// args.calling_p_num ="0223456543";
    lp = BfvLineAttach(&args);
    if ( lp == NULL )
    {
        BfvErrorMessage(lp,&args.res,&bterr);
        printf ("BfvLineAttach: %s\n",bterr.long_msg);
        exit(1);
    }
    
    dowork(lp,name,snum);
    
    return(0);
}


int GetPageCntOfTiff(const char* pszTiffName, char* pszErrMsg)
{
	struct args_tiff hTiff;
	TFILE *tp = NULL;
	BTERR bterr;

	int nTmp;

	int nPageNum;

	BT_ZERO(hTiff);
	hTiff.fname = (char*)pszTiffName;
	hTiff.fmode = "r"; 
	tp = BfvTiffOpen(&hTiff);
	if (tp == NULL) {
		BfvErrorMessage(NULL,&hTiff.res, &bterr);
		sprintf (pszErrMsg,"BfvTiffOpen: %s",bterr.long_msg);
		return(-1);
	}
	//printf("Tiff file %s opened. Bytes revd=%d.\n", pszTiffName,tp->bytes_reversed);

	nPageNum = 0;
	for(;;)
	{
		hTiff.tp = tp;
		hTiff.func = dump_func;
		nTmp = BfvTiffReadIFD(&hTiff);
		if(nTmp == 0) { break; }
		if (nTmp < 0) {
			BfvErrorMessage(NULL,&hTiff.res,&bterr);
			sprintf (pszErrMsg, "BfvTiffReadIFD() { nTmp=(%d): %s }", nTmp, bterr.long_msg);
			BT_ZERO(hTiff);
			hTiff.tp = tp;
			BfvTiffClose(&hTiff);
			return(-1);
		}
		if (nTmp <= 0)
			break; 

		nPageNum++;
	}

	BT_ZERO(hTiff);
	hTiff.tp = tp;
	BfvTiffClose(&hTiff);
	return(nPageNum);
}


void GetLineState(BTLINE *lp, int* pnLineState, char* pszLineStateName)
{
	int nLineState; 

	if(!lp) { return; }

	nLineState = LINE_STATE(lp);

	*pnLineState = nLineState;

	switch(nLineState)
	{
	case LINE_STATE_AWAIT_TRAINING: strcpy(pszLineStateName, "LINE_STATE_AWAIT_TRAINING"); return;
	case LINE_STATE_CONNECTED: strcpy(pszLineStateName, "LINE_STATE_CONNECTED"); return;
	case LINE_STATE_FAX_MODE: strcpy(pszLineStateName, "LINE_STATE_FAX_MODE"); return;
	case LINE_STATE_HOLDUP: strcpy(pszLineStateName, "LINE_STATE_HOLDUP"); return;
	case LINE_STATE_IDLE: strcpy(pszLineStateName, "LINE_STATE_IDLE"); return;
	case LINE_STATE_NOLOOP: strcpy(pszLineStateName, "LINE_STATE_NOLOOP"); return;
	case LINE_STATE_OFF_HOOK: strcpy(pszLineStateName, "LINE_STATE_OFF_HOOK"); return;

	case LINE_STATE_RCV_INFO: strcpy(pszLineStateName, "LINE_STATE_RCV_INFO"); return;
	case LINE_STATE_RESETTING: strcpy(pszLineStateName, "LINE_STATE_RESETTING"); return;
	case LINE_STATE_RETAIN: strcpy(pszLineStateName, "LINE_STATE_RETAIN"); return;
	case LINE_STATE_RINGING: strcpy(pszLineStateName, "LINE_STATE_RINGING"); return;
	case LINE_STATE_TURNAROUND: strcpy(pszLineStateName, "LINE_STATE_TURNAROUND"); return;
	default: strcpy(pszLineStateName, "LINE_STATE_UNDEFINED"); return;
	}
}


int dump_func(TFILE *l_tp, struct ifd_field *ifd, char *arg)
{
	if (ifd == NULL)
		return(0);

	return(0);
}


int MonitorCallProgress(BTLINE *lp, char *arg)
{
	int nChIdx;
	struct args_telephone hBrktTel;

	nChIdx = LINE_UNIT_NUM(lp);

	printf("MonitorCallProgress( nChidx=%d) { start } \n", nChIdx);

	BT_ZERO(hBrktTel);
	while(BfvDataCP (lp, &hBrktTel) == 0)
	{
		if (hBrktTel.type == CP_TYPE_CED) {
			printf("BfvDataCP( nChidx=%d) { type=CP_TYPE_CED } \n", nChIdx);		
			return (0);
		}
	}

	return (0);
}



void Process_InCall_Info(CALL_RES *call_res, char* pszAni, char* pszDnis)
{
	if (strlen(call_res->called_party_number)) {
		printf("Called party number: \"%s\"\n", call_res->called_party_number);
		strcpy(pszDnis, call_res->called_party_number);
	}
	if (strlen(call_res->called_party_subaddress))
		printf("Called party subaddress: \"%s\"\n",
		call_res->called_party_subaddress);
	if (strlen(call_res->calling_party_number)) {
		printf("Calling party number: \"%s\"\n", call_res->calling_party_number);
		strcpy(pszAni, call_res->calling_party_number);
	}
	if (strlen(call_res->calling_party_subaddress))
		printf("Calling party subaddress: \"%s\"\n",
		call_res->calling_party_subaddress);
	if (strlen(call_res->redir_number))
		printf("Redirection number: \"%s\", reason %X\n",
		call_res->redir_number, call_res->redir_reason);
	if (strlen(call_res->sip_call_id))
		printf("SIP Call-ID: \"%s\"\n",
		call_res->sip_call_id);
}


void dowork(BTLINE *lp, char *name, char *snum)
{
    TFILE *tp = NULL;
    BTERR bterr;
    FAX_RES fres;
    time_t start_time = 0;
    struct args_line_admin args_admin;
//    struct args_telephone args_tel;
	struct args_cc args_cc_low;
    struct args_fax args_fax;
    struct args_tiff args_tiff;
	
	char szAni[MAX_DID];
	char szDnis[MAX_DID];

	int nLineState;
	int nSentFaxPagesCnt;

	int nPageCntOfTiff;

	char szHeader[128];
	char szErrMsg[256];
	char szFaxHangup[256];


	int nTmp;


	int nRet;
	char szRemoteFaxId[128];

	int nSentPageCnt;

	int nStartPageForSend;

	int nEcmUseYN;

	char* pszLocalId = "voicecommBrkt Ip-Fax";


    BT_ZERO(fres);
    
	
	

   

	
	
	
    
    BT_ZERO(args_admin);
    args_admin.config_file_name = "btcall.cfg";
	// args_admin.calling_p_num = "0223456543";
    if (BfvLineReset (lp, &args_admin) < 0)
    {
        BfvErrorMessage(lp,&args_admin.res,&bterr);
        fprintf (stderr, "BfvLineReset: %s: status %lX.\n",
                 bterr.long_msg,args_admin.reset_status);
        goto err_1;
    }
    
    if (!LINE_HAS_CAP(lp,CAP_FAX_XMIT))
    {
        fprintf (stderr, "unit %d does not support fax\n", LINE_UNIT_NUM(lp));
        goto err_1;
    }
    
    /* Set up fax result structure */
    LINE_FAX_RES(lp) = &fres;

    
    /*
     *   SSSS  EEEEE  N   N  DDDD
     *  S      E      NN  N  D   D
     *   SSS   EEEE   N N N  D   D
     *      S  E      N  NN  D   D
     *  SSSS   EEEEE  N   N  DDDD
     */

	memset(szFaxHangup, 0x00, sizeof(szFaxHangup));

    if ( send_mode )
    {
		int nWaitCallFlag;
		int nStartPageForSend;
		int nCurPage;


		BT_ZERO(args_cc_low);
		args_cc_low.mode = 1;
		BfvCallRingDetect(lp, &args_cc_low); 

		nWaitCallFlag = 0;
		for(;;)
		{
			if(nWaitCallFlag > 100) {
				printf( "인바운드 대기중에 걸리 요청이 왔다고 가정\n" );
				break;
			}
			BT_ZERO(args_cc_low);
			args_cc_low.timeout = 100;
			BfvCallWaitForSetup(lp, &args_cc_low);
			if (args_cc_low.res.status == BT_STATUS_OK)
			{
				if(args_cc_low.res.line_status == WAIT_FOR_CALL_TIMEOUT)
				{
					nWaitCallFlag++;
				}
				else {
					// 인바운드 : go-to inbound 처리					
					Process_InCall_Info(&args_cc_low.cres, szAni, szDnis);
					if(strcmp(szDnis, "12345") == 0) { 
						// 수신 거부 did이면  호 종료
						BT_ZERO(args_cc_low);
						args_cc_low.cause = IISDNcausNUM_CHANGED; // ISDN cause code 22 (0x16)
						BfvCallReject(lp, &args_cc_low);
						printf( "BfvCallReject() { cause=(%d) } \n", args_cc_low.cause );
						continue;
					}
					else {
						printf( "인바운드 수신 처리 \n" );
					}
				}
			}
			else if (args_cc_low.res.status == BT_STATUS_TIMEOUT) 
			{

			}
		}


		printf( "BfvCallSetup\n" );
		BT_ZERO(args_cc_low);
		args_cc_low.call_protocol_code = CALL_PROTOCOL_FAX;
		args_cc_low.phonenum = snum;
		args_cc_low.calling_party="028641234@192.168.0.87";
		//args.ie_count = 1;
		//args.ie_length = sizeof(ie_data);
		//args.ie_data = ie_data
		BfvCallSetup(lp, &args_cc_low); // low-level func : args_cc_tel의 조건으로 전화를 건다

		BT_ZERO(args_cc_low);
		args_cc_low.timeout = 30 * 1000;
		BfvCallWaitForAlerting(lp, &args_cc_low);
		if (args_cc_low.res.status != BT_STATUS_OK)
		{
			BfvErrorMessage(lp, &args_cc_low.res,&bterr);
			printf ("BfvCallWaitForAlerting: { status=(%d), cause=(%d), SIP subcause(RFC 3261)=(%d) }\n", args_cc_low.res.status, args_cc_low.cause, args_cc_low.subcause);
			printf("\t Q931 Cause (%d : %s) \n", args_cc_low.cause, Print_PriCauseVaule(args_cc_low.cause));
			goto err_2;
		}	

		memset(g_szLineState, 0x00, sizeof(g_szLineState));
		GetLineState(lp, &nLineState, g_szLineState);
		printf ("BfvCallWaitForAlerting() { nLineState=(%d : %s) } \n", nLineState, g_szLineState);

		BT_ZERO(args_cc_low);
		args_cc_low.call_protocol_code = CALL_PROTOCOL_FAX;
		if(args_cc_low.call_protocol_code != CALL_PROTOCOL_FAX) {
			// 단위 : ms, '0' 이면 forever ( CALL_PROTOCOL_RAW, CALL_PROTOCOL_VOICE, CALL_PROTOCOL_NO_RAW, user configuration parameter v_timeout is set to 0)
			args_cc_low.timeout = 30 * 1000; 	
		}
		else {
			// protocol_code == CALL_PROTOCOL_FAX
			args_cc_low.timeout = 0; 
		}
		printf ("BfvCallWaitForComplete() { timeout=(%d) } \n", args_cc_low.timeout);

		args_cc_low.func = MonitorCallProgress;
		printf ("BfvCallWaitForComplete() { func=(MonitorCallProgress) } \n");

		BfvCallWaitForComplete(lp, &args_cc_low);
		memset(g_szLineState, 0x00, sizeof(g_szLineState));
		GetLineState(lp, &nLineState, g_szLineState);
		if (args_cc_low.res.status != BT_STATUS_OK || nLineState != LINE_STATE_CONNECTED)
		{
			BfvErrorMessage(lp,&args_cc_low.res,&bterr);
			printf ("BfvCallWaitForComplete(): %s\n",bterr.long_msg);
			printf ("BfvCallWaitForComplete(): { cause=(%d), SIP subcause(RFC 3261)=(%d) }\n", args_cc_low.cause, args_cc_low.subcause);
			printf("\t Q931 Cause (%d : %s) \n", args_cc_low.cause, Print_PriCauseVaule(args_cc_low.cause));
			goto err_2;
		}
		else {

			printf ("BfvCallWaitForComplete() { status=(%d : %s) } \n", nLineState, g_szLineState);
		}


		/* Start timing after we detect Fax answer tone */
		start_time = time(NULL);


		// 필요시 t30값을 설정한다. ( 기본 설정으로 팩스송수신이 되지 않을 경우 )
		{
			int nModType;
			int nFaxCompressType;
			int nTxGain;
			int nRxGain;

			nModType = MAX_SPEED_33600;
			nFaxCompressType = LINECOMPR_MH;
			nTxGain = 2;
			nRxGain = 2;

			
			nRet = SetT30Param(lp, nModType, nFaxCompressType, nTxGain, nRxGain, szErrMsg);
			if(nRet < 0) {
				printf( "SetT30Param() { szErrMsg=(%s) } \n", szErrMsg);
			}
			else {
				printf( "SetT30Param() { nModType=(%d), nFaxCompressType=(%d), nTxGain=(%d), nRxGain=(%d) } \n", 
					nModType, nFaxCompressType, nTxGain, nRxGain);
			}
		}


		nStartPageForSend = 3;  // 멀티페이지 경우 시작페이지 설정
		nSentPageCnt = 0;	// 송신완료된것까지의 page
		nEcmUseYN = 1; // yes
		memset(szRemoteFaxId, 0x00, sizeof(szRemoteFaxId));
		memset(szErrMsg, 0x00, sizeof(szErrMsg));

		printf( "Start SendFax() { name=(%s), nEcmUseYN=(%d), pszLocalId=(%s), nStartPageForSend=(%d) } \n", name, nEcmUseYN, pszLocalId, nStartPageForSend);

		nRet = SendFax( lp, name, nEcmUseYN, pszLocalId, nStartPageForSend, szRemoteFaxId, &nSentPageCnt, szFaxHangup, szErrMsg);
		if(nRet == 1) {
			printf( "발송중 부분 페이지 전송 성공 { %dPage전송성공, szRemoteFaxId=(%s) } \n", nSentPageCnt, szRemoteFaxId);
			printf( "\t{ szFaxHangup=(%s) } \n", szFaxHangup);
		}
		else if(nRet == -1) {
			printf( "전송 실패 { szErrMsg=(%s) } \n", szErrMsg);
			printf( "\t{ szFaxHangup=(%s) } \n", szFaxHangup);
		}
		else {
			printf( "전송 성공  { nSentPageCnt=(%d), szRemoteFaxId=(%s) } \n", nSentPageCnt, szRemoteFaxId);
		}
    }
    
    /*
     *  RRRR   EEEEE   CCCC  V   V 
     *  R   R  E      C      V   V
     *  RRRR   EEEE   C      V   V
     *  R  R   E      C       V V
     *  R   R  EEEEE   CCCC    V
     */
    if ( recv_mode )
    {
        /*
         * Receive step 1:
         *      Wait for an incoming call
         */
        printf( "Wait for connection (ringing)\n" );
        BT_ZERO(args_cc_low);
		args_cc_low.mode = 1; // Enable incoming ring detection
		BfvCallRingDetect(lp, &args_cc_low);
		if (args_cc_low.res.status != BT_STATUS_OK || args_cc_low.res.line_status != WAIT_FOR_CALL_OK)
		{
			BfvErrorMessage(lp,&args_cc_low.res,&bterr);
			printf ("BfvCallRingDetect: %s\n",bterr.long_msg);
			goto err_1;
		}
		printf("Inbound : BfvCallRingDetect : Ring Detect \n");

		BT_ZERO(args_cc_low);
        BfvCallWaitForSetup (lp, &args_cc_low);
        if (args_cc_low.res.status != BT_STATUS_OK || args_cc_low.res.line_status != WAIT_FOR_CALL_OK)
        {
            BfvErrorMessage(lp,&args_cc_low.res,&bterr);
            printf ("BfvCallWaitForSetup: %s\n",bterr.long_msg);
            goto err_1;
        }
		printf("Inbound : BfvCallWaitForSetup() : Call Info Detect \n");

		BT_ZERO(args_cc_low);
		BfvCallAccept (lp, &args_cc_low);
		printf("Inbound : BfvCallAccept() : call answering \n");

		BT_ZERO(args_cc_low);
		args_cc_low.timeout = 100; 
		BfvCallWaitForAccept(lp, &args_cc_low);
		if (args_cc_low.res.status != BT_STATUS_OK || args_cc_low.res.line_status != WAIT_FOR_CALL_OK)
		{
			BfvErrorMessage(lp,&args_cc_low.res,&bterr);
			printf ("BfvCallAccept: %s\n",bterr.long_msg);
			goto err_1;
		}
		printf("Inbound : BfvCallWaitForAccept() : Call Answered : call connected \n");
        
        /* Start timing after we detect ringing */
        start_time = time(NULL);
        

		BT_ZERO(args_tiff);
		args_tiff.fname = name;
		args_tiff.fmode = send_mode ? "r" : "w";
		tp = BfvTiffOpen(&args_tiff);
		if (tp == NULL)
		{
			BfvErrorMessage(NULL,&args_tiff.res,&bterr);
			fprintf (stderr,"BfvTiffOpen: %s\n",bterr.long_msg);
			goto err_1;
		}
		printf ("BfvTiffOpen() { fname=(%s) } \n", name);

        
        /*
         * Receive step 3:
         *      Start receiving sequence
         */
        printf( "BfvFaxBeginReceive\n" );
        BT_ZERO(args_fax);
        if (BfvFaxBeginReceive(lp, &args_fax) < 0)
        {
            BfvErrorMessage(NULL,&args_fax.res,&bterr);
            printf ("BfvFaxBeginReceive: %s\n",bterr.long_msg);
            goto err;
        }
        
        /*
         * Receive step 4:
         *      Call BfvFaxGetRemoteInfo and BfvFaxWaitForTraining to talk to
         *      the remote fax and exchange info
         */
        printf( "BfvFaxGetRemoteInfo\n" );
        BfvFaxGetRemoteInfo(lp, &args_fax);
        if (args_fax.res.status != BT_STATUS_OK)
        {
            BfvErrorMessage(lp,&args_fax.res,&bterr);
            printf ("BfvFaxGetRemoteInfo: %s\n",bterr.long_msg);
            goto err;
        }
        else
            printf ("Remote ID: '%s'\n", args_fax.remote_info.remote_id );

        printf( "BfvFaxWaitForTraining\n" );
        BfvFaxWaitForTraining(lp, &args_fax);
        if (args_fax.res.status != BT_STATUS_OK)
        {
            BfvErrorMessage(lp,&args_fax.res,&bterr);
            printf ("BfvFaxWaitForTraining: %s\n",bterr.long_msg);
            goto err;
        }
        
        /*
         * Receive step 5:
         *      Call BfvFaxRcvPageTiff to receive pages one at a time
         */
        do
        {
            printf( "BfvFaxRcvPageTiff\n" );
            args_fax.r_tp = tp;
            expect_another = BfvFaxRcvPageTiff(lp,&args_fax);
            if (expect_another < 0)
            {
                BfvErrorMessage(lp,&args_fax.res,&bterr);
                printf ("BfvFaxRcvPageTiff: %s\n",bterr.long_msg);
                goto err;
            }
        }
        while ( expect_another );
        
        /*
         * Receive step 6:
         *      Wait for completion using BfvFaxEndReception.
         */
        printf( "BfvFaxEndReception\n" );
        if (BfvFaxEndReception(lp, &args_fax) < 0)
        {
            BfvErrorMessage(lp,&args_fax.res,&bterr);
            printf ("BfvFaxEndReception: %s\n",bterr.long_msg);
            goto err;
        }
        
        printf( "Done\n" );
    }
    
err:
	memset(g_szLineState, 0x00, sizeof(g_szLineState));
	GetLineState(lp, &nLineState, g_szLineState);

	printf ("GetLineState: { nLineState=(%d : %s) \n", nLineState, g_szLineState);
	printf ("{ status=(%d), cause=(%d), SIP subcause(RFC 3261)=(%d) }\n", args_cc_low.res.status, args_cc_low.cause, args_cc_low.subcause);
	printf("\t Q931 Cause (%d : %s) \n", args_cc_low.cause, Print_PriCauseVaule(args_cc_low.cause));

	{
		int nEcm;
		char szLineCode[32];
		char szSpeed[64];
		char szMediaType[64];
		char szFinalPhase[64];

		nEcm = 0;
		memset(szLineCode, 0x00, sizeof(szLineCode));
		memset(szSpeed, 0x00, sizeof(szSpeed));
		memset(szMediaType, 0x00, sizeof(szMediaType));
		memset(szFinalPhase, 0x00, sizeof(szFinalPhase));

		GetFaxResult(lp, &fres, &nEcm, szLineCode, szSpeed, szMediaType, szFinalPhase);
		printf ("GetFaxResult: { nEcm=(%d),  szLineCode=(%s), szSpeed=(%s), szMediaType=(%s), szFinalPhase=(%s) }\n", nEcm, szLineCode, szSpeed, szMediaType, szFinalPhase);
	}

    //process_results(lp,&fres,time(NULL) - start_time);
    
err_2:
    //BT_ZERO(args_tel);
    //BfvLineTerminateCall (lp, &args_tel);

	ProcessCallDropRelease(lp, &args_cc_low);
	/*
	BT_ZERO(args_cc_low);
	BfvCallStatus(lp,&args_cc_low); // Retrieves the channel’s current call state
	if (args_cc_low.res.status == BT_STATUS_OK && args_cc_low.state == BST_CONNECTED) {
		BT_ZERO(args_cc_low);
		args_cc_low.cause = IISDNcausNORML_CLR; 
		BfvCallDisconnect(lp,&args_cc_low);
		printf ("BfvCallDisconnect() \n");	
	}
	else {
		printf ("BfvCallStatus() { state=(%d : %s) }  \n", args_cc_low.state, PrintCallState(args_cc_low.state));	
	}


	BT_ZERO(args_cc_low);
	BfvCallWaitForRelease(lp,&args_cc_low);
	printf ("BfvCallWaitForRelease() \n", args_cc_low.cause);
	printf ("{ status=(%d), cause=(%d), cause_location=(%d), SIP subcause=(%d) }\n", args_cc_low.res.status, args_cc_low.cause, args_cc_low.cause_location, args_cc_low.subcause);
	*/

    process_aoc(lp);

err_1:
    BT_ZERO(args_admin);
    BfvLineDetach (lp, &args_admin);
    
    if (tp != NULL)
    {
        args_tiff.tp = tp;
        BfvTiffClose(&args_tiff);
    }
    
    done = 1;
}

char *
conf_vals(int conf)
{
    switch (conf)
    {
      case FSK_MCF_1:
      case FSK_MCF_2:
        return("MCF");
      case FSK_RTN_1:
      case FSK_RTN_2:
        return("RTN");
      case FSK_RTP_1:
      case FSK_RTP_2:
        return("RTP");
      case FSK_PIN_1:
      case FSK_PIN_2:
        return("PIN");
      case FSK_PIP_1:
      case FSK_PIP_2:
        return("PIP");
      case FSK_ERR_1:
      case FSK_ERR_2:
        return("ERR");
      default:
        return("?");
    }
}

void
process_results(BTLINE *lp, FAX_RES *fres, time_t duration)
{
    static char *bft_names[] =
        {NULL,"T.434","BTM",NULL,"DTM",NULL,NULL,NULL,"EDIFACT"};
    static char *bit_rates[] =
        {"2400 V.27","4800 V.27","7200 V.29","9600 V.29",
         "7200 V.17","9600 V.17","12000 V.17","14400 V.17",
         "12000 V.33","14400 V.33",
         "2400 V.34","4800 V.34","7200 V.34","9600 V.34","12000 V.34",
         "14400 V.34","16800 V.34","19200 V.34","21600 V.34","24000 V.34",
         "26400 V.34","28800 V.34","31200 V.34","33600 V.34"};
    static int ecm_vals[] = {0,256,64};
    static char *fmt_names[2][2] = {{"MH","MR"},{"MMR","MMR"}};
    static char *res_names[] =
        {"200Hx100V",
         "200Hx200V",
         "200Hx400V",
         "300Hx300V",
         "400Hx400V",
         "600Hx600V", 
         "1200Hx1200V",
         "300Hx600V",
         "400Hx800V",
         "600Hx1200V",
         "100Hx100V",
        };
    static char *width_names[] = {"A4","B4","A3"};
    static char *term_phase_names[] =
        {"PHASE_A","PHASE_B_PRE_MSG","PHASE_B_POST_MSG",
         "PHASE_C","PHASE_D","PHASE_E"};
    static char *ffom_names[] =
        {"UNDEF",
         "Compl MaxSp ErrFree",
         "Compl MaxSp Errored",
         "Compl MaxSp SevErrored",
         "Compl NonmaxSp ErrFree",
         "Compl NonmaxSp Errored",
         "Compl NonmaxSp SevErrored",
         "Incompl",
        };
    static char *media_type_names[] = {"TDM","TDM","T.38","RTP"};
#define NUM_BFT_NAMES (sizeof(bft_names)/sizeof(*bft_names))
#define NUM_BIT_RATES (sizeof(bit_rates)/sizeof(*bit_rates))
#define NUM_ECM_VALS (sizeof(ecm_vals)/sizeof(*ecm_vals))
#define NUM_FMT_NAMES1 (sizeof(fmt_names)/sizeof(*fmt_names))
#define NUM_FMT_NAMES2 (sizeof(*fmt_names)/sizeof(**fmt_names))
#define NUM_RES_NAMES (sizeof(res_names)/sizeof(*res_names))
#define NUM_WIDTH_NAMES (sizeof(width_names)/sizeof(*width_names))
#define NUM_TERM_PHASE_NAMES (sizeof(term_phase_names)/sizeof(*term_phase_names))
#define NUM_FFOM_NAMES (sizeof(ffom_names)/sizeof(*ffom_names))
#define NUM_MEDIA_TYPE_NAMES (sizeof(media_type_names)/sizeof(*media_type_names))

#define GET_STR_ENTRY_INT(arr,val,arr_size) \
    ((0 <= val && val < arr_size) ? arr[val] : "UNKNOWN")
#define GET_STR_ENTRY_UNS(arr,val,arr_size) \
    ((val < arr_size) ? arr[val] : "UNKNOWN")
#define GET_STR_STR_ENTRY_INT(arr,val1,val2,arr_size1,arr_size2) \
    ((0 <= val1 && val1 < arr_size1 && 0 <= val2 && val2 < arr_size2) \
      ? arr[val1][val2] : "UNKNOWN")
#define GET_STR_STR_ENTRY_UNS(arr,val1,val2,arr_size1,arr_size2) \
    ((val1 < arr_size1 && val2 < arr_size2) ? arr[val1][val2] : "UNKNOWN")
#define GET_INT_ENTRY_INT(arr,val,arr_size) \
    ((0 <= val && val < arr_size) ? arr[val] : -1)
#define GET_INT_ENTRY_UNS(arr,val,arr_size) \
    ((val < arr_size) ? arr[val] : -1)

    PAGE_RES *pageres;
    PAGE_RES *temp;
    int jj;
    int is_v34_page;
    int is_iaf_page = 0;
    unsigned iaf_initial_speed = 0;
    
    /* loop down the page res list */
    pageres = fres->reslist_head;
    jj = 1;
    while (pageres)
    {
        printf("Page %2d:  ", jj);
        if (pageres->bft_type)
            printf("BFT type %s  ",
                   GET_STR_ENTRY_UNS(bft_names,pageres->bft_type,
                                     NUM_BFT_NAMES));
        else
        {
            if (pageres->eff_page_type)
            {
                printf("EFF Page: ");
                if (pageres->eff_page_type & BT_EFF_JPEG_ENABLE)
                {
                    printf("JPEG(");
                    if (pageres->eff_page_type & BT_EFF_JPEG_FULLCOLOR)
                        printf("full color, ");
                    else
                        printf("grayscale, ");
                    if (pageres->eff_page_type & BT_EFF_JPEG_DEFAULT_TABLES)
                        printf("default tbls, ");
                    if (pageres->eff_page_type & BT_EFF_JPEG_12BIT)
                        printf("12bit, ");
                    else
                        printf("8bit, ");
                    if (pageres->eff_page_type & BT_EFF_JPEG_NOSUBSAMPLING)
                        printf("1:1:1, ");
                    else
                        printf("4:1:1, ");
                    if (pageres->eff_page_type & BT_EFF_JPEG_CUSTOM_ILLUMINANT)
                        printf("cust illum, ");
                    else
                        printf("std illum, ");
                    if (pageres->eff_page_type & BT_EFF_JPEG_CUSTOM_GAMUT)
                        printf("cust gamut");
                    else
                        printf("std gamut");
                    printf(")\n          ");
                }
                if (pageres->eff_page_type & BT_EFF_JBIG)
                {
                    printf("JBIG(");
                    if (pageres->eff_page_type & BT_EFF_JBIG_L0)
                        printf("L0");
                    else
                        printf("std");
                    printf(") ");
                }
                if (pageres->eff_page_type & BT_EFF_LOSSLESS)
                    printf("LOSSLESS COLOR ");
                if (pageres->eff_page_type & BT_EFF_PLANE_INTERLEAVE)
                    printf("PLANE_INTERLEAVE ");
                if (pageres->eff_page_type & BT_EFF_MRC_MASK)
                    printf("MRC(%X) ",
                           (pageres->eff_page_type & BT_EFF_MRC_MASK) >> 4);
                if (pageres->eff_page_type & BT_EFF_PAGE_LENGTH_STRIP)
                    printf("PAGE_LEN_STRIP ");
            }
            else
            {
                if (pageres->direction)
                    printf("ASCII %d  ",pageres->ascii_bytes);
                printf("BdLn %d  TotLn %d  ",
                       pageres->bad_lines, pageres->total_lines);
            }
            printf("Res %s  ",
                   GET_STR_ENTRY_INT(res_names,pageres->resolution,
                                     NUM_RES_NAMES));
            printf("Width %s  ",
                   GET_STR_ENTRY_INT(width_names,pageres->width,
                                     NUM_WIDTH_NAMES));
        }
        is_iaf_page = pageres->iaf_final_speed != 0;

        if (is_iaf_page)
        {
            printf("Bps %d IAF \n", pageres->iaf_final_speed);
            if (iaf_initial_speed == 0)
                iaf_initial_speed = pageres->iaf_initial_speed;
        }
        else
            printf("Bps %s \n",
                   GET_STR_ENTRY_UNS(bit_rates,pageres->bit_rate,
                                     NUM_BIT_RATES));
        
        is_v34_page = BITRATE_RSLT_2400_V34 <= pageres->bit_rate &&
            pageres->bit_rate <= BITRATE_RSLT_33600_V34;

        printf("          ConfVal %s",conf_vals(pageres->confirm_value));
        if (!(is_v34_page || fres->media_type == MEDIA_TYPE_T38))
        {
            printf("  SigLev %d dBm  LineNoise %d dBm",
                   pageres->sig_level,pageres->line_noise);
            if (!pageres->direction)
                printf("  SigQual %04X",pageres->sig_quality);
        }
        printf("\n");

        if (LINE_DCS(lp)->Error_Correction_Mode)
            printf("          ECM frames %u  PPR %u  PPR_NS %u  PPR_N23 %u  PPR_N4 %u\n",
                   pageres->num_ECM_frames,
                   pageres->num_PPR,
                   pageres->num_PPR_NS,
                   pageres->num_PPR_N23,
                   pageres->num_PPR_N4);
        else
            printf("          BdLn_NS %u  BdLn_N23 %u  BdLn_N4 %u  Consec_Bd %u\n",
                   pageres->bad_lines_NS,
                   pageres->bad_lines_N23,
                   pageres->bad_lines_N4,
                   pageres->consec_bad_lines);
        printf("          T4 time %u ms",pageres->time_t4);
        if (!pageres->direction && !is_v34_page)
            printf("  Training time %u ms",pageres->time_training);
        printf("\n");
        
        temp = pageres;
        pageres = pageres->next;
#ifdef MILL_DLL
        _dll_free(temp);
#else
        free(temp);
#endif
        jj++;
    }

    printf("Duration %lu secs  ",(unsigned long)duration);
    printf("ECM %d  ",
           GET_INT_ENTRY_UNS(ecm_vals,LINE_DCS(lp)->Error_Correction_Mode,
                             NUM_ECM_VALS));
    printf("Line Format %s",
           GET_STR_STR_ENTRY_UNS(fmt_names,
                                 LINE_DCS(lp)->MMR,
                                 LINE_DCS(lp)->TwoD_Coding,
                                 NUM_FMT_NAMES1,NUM_FMT_NAMES2));
    printf("\n");
    if (is_iaf_page)
        printf("Init bps %d IAF ",iaf_initial_speed);
    else
        printf("Init bps %s  ",
               GET_STR_ENTRY_UNS(bit_rates,fres->initial_bit_rate,
                                 NUM_BIT_RATES));
    printf("Figure of Merit %u (%s)\n",fres->ffom,
           GET_STR_ENTRY_UNS(ffom_names,fres->ffom,NUM_FFOM_NAMES));
    printf("Media type %s  ",
           GET_STR_ENTRY_UNS(media_type_names,fres->media_type,
                             NUM_MEDIA_TYPE_NAMES));
    if (fres->time_t1)
        printf("T1 time %u ms  ",fres->time_t1);
    if (fres->media_type == MEDIA_TYPE_T38)
        printf("T.38 time %u ms  ",fres->time_t38);
    printf("\n");
    printf("Term phase %s  ",
           GET_STR_ENTRY_UNS(term_phase_names,fres->termination_phase,
                             NUM_TERM_PHASE_NAMES));
    if (!LINE_DCS(lp)->Error_Correction_Mode)
    {
        printf("RTP count %u  ",fres->count_RTP);
        printf("RTN count %u  ",fres->count_RTN);
    }
    printf("CRP count %u  ",fres->count_CRP);
    printf("CTC count %u  ",fres->count_CTC);
    printf("\n");
    if (fres->media_type == MEDIA_TYPE_T38 ||
        fres->media_type == MEDIA_TYPE_RTP)
    {
        printf("RTP statistics:\n");
        printf("    RcvrPackets %u   SenderPackets %u  \n",
               fres->RTPRcvrPackets,
               fres->RTPSenderPackets);
        printf("    RcvrLostPackets %u   _NS %u   _N23 %u   _N4 %u\n",
               fres->RTPRcvrLostPackets,
               fres->RTPRcvrLostPackets_NS,
               fres->RTPRcvrLostPackets_N23,
               fres->RTPRcvrLostPackets_N4);
        printf("    RcvrJitter %u   RcvrOOSPackets %u   RcvrRedundancyLevel %u RcvrClockSkew %d us\n",
               fres->RTPRcvrJitter,
               fres->RTPRcvrOOSPackets,
               fres->RTPRcvrRedundancyLevel,
               fres->RTPRcvrClockSkew);
    }
    if (fres->media_type == MEDIA_TYPE_T38)
    {
        printf("T.38 statistics:\n");
        printf("    RcvrPackets %u   RcvrOctets %u   \n",
               fres->T38RcvrPackets,
               fres->T38RcvrOctets);
        printf("    SenderPackets %u   SenderOctets %u\n",
               fres->T38SenderPackets,
               fres->T38SenderOctets);
        printf("    RcvrLostPackets %u   _NS %u   _N23 %u   _N4 %u\n",
               fres->T38RcvrLostPackets,
               fres->T38RcvrLostPackets_NS,
               fres->T38RcvrLostPackets_N23,
               fres->T38RcvrLostPackets_N4);
        printf("    RcvrOOSPackets %u   RcvrUsedRedundancy %u\n",
               fres->T38RcvrOOSPackets,
               fres->T38RcvrUsedRedundancy);
        printf("    RcvrImageRedundancyLevel %u   RcvrControlRedundancyLevel %u\n",
               fres->T38RcvrImageRedundancyLevel,
               fres->T38RcvrControlRedundancyLevel);
    }
}





void GetFaxResult(BTLINE *lp, FAX_RES *fres, int* pbEcmYN, char* pszFormat, char* pszSpeed, char* pszMediaType, char* pszFinalPhase)
{
	static char *bft_names[] =
	{NULL,"T.434","BTM",NULL,"DTM",NULL,NULL,NULL,"EDIFACT"};
	static char *bit_rates[] =
	{"2400 V.27","4800 V.27","7200 V.29","9600 V.29",
	"7200 V.17","9600 V.17","12000 V.17","14400 V.17",
	"12000 V.33","14400 V.33",
	"2400 V.34","4800 V.34","7200 V.34","9600 V.34","12000 V.34",
	"14400 V.34","16800 V.34","19200 V.34","21600 V.34","24000 V.34",
	"26400 V.34","28800 V.34","31200 V.34","33600 V.34"};
	static int ecm_vals[] = {0,256,64};
	static char *fmt_names[2][2] = {{"MH","MR"},{"MMR","MMR"}};
	static char *res_names[] =
	{"200Hx100V",
	"200Hx200V",
	"200Hx400V",
	"300Hx300V",
	"400Hx400V",
	"600Hx600V", 
	"1200Hx1200V",
	"300Hx600V",
	"400Hx800V",
	"600Hx1200V",
	"100Hx100V",
	};
	static char *width_names[] = {"A4","B4","A3"};
	static char *term_phase_names[] =
	{"PHASE_A","PHASE_B_PRE_MSG","PHASE_B_POST_MSG",
	"PHASE_C","PHASE_D","PHASE_E"};
	static char *ffom_names[] =
	{"UNDEF",
	"Compl MaxSp ErrFree",
	"Compl MaxSp Errored",
	"Compl MaxSp SevErrored",
	"Compl NonmaxSp ErrFree",
	"Compl NonmaxSp Errored",
	"Compl NonmaxSp SevErrored",
	"Incompl",
	};
	static char *media_type_names[] = {"TDM","TDM","T.38","RTP"};
#define NUM_BFT_NAMES (sizeof(bft_names)/sizeof(*bft_names))
#define NUM_BIT_RATES (sizeof(bit_rates)/sizeof(*bit_rates))
#define NUM_ECM_VALS (sizeof(ecm_vals)/sizeof(*ecm_vals))
#define NUM_FMT_NAMES1 (sizeof(fmt_names)/sizeof(*fmt_names))
#define NUM_FMT_NAMES2 (sizeof(*fmt_names)/sizeof(**fmt_names))
#define NUM_RES_NAMES (sizeof(res_names)/sizeof(*res_names))
#define NUM_WIDTH_NAMES (sizeof(width_names)/sizeof(*width_names))
#define NUM_TERM_PHASE_NAMES (sizeof(term_phase_names)/sizeof(*term_phase_names))
#define NUM_FFOM_NAMES (sizeof(ffom_names)/sizeof(*ffom_names))
#define NUM_MEDIA_TYPE_NAMES (sizeof(media_type_names)/sizeof(*media_type_names))

#define GET_STR_ENTRY_INT(arr,val,arr_size) \
	((0 <= val && val < arr_size) ? arr[val] : "UNKNOWN")
#define GET_STR_ENTRY_UNS(arr,val,arr_size) \
	((val < arr_size) ? arr[val] : "UNKNOWN")
#define GET_STR_STR_ENTRY_INT(arr,val1,val2,arr_size1,arr_size2) \
	((0 <= val1 && val1 < arr_size1 && 0 <= val2 && val2 < arr_size2) \
	? arr[val1][val2] : "UNKNOWN")
#define GET_STR_STR_ENTRY_UNS(arr,val1,val2,arr_size1,arr_size2) \
	((val1 < arr_size1 && val2 < arr_size2) ? arr[val1][val2] : "UNKNOWN")
#define GET_INT_ENTRY_INT(arr,val,arr_size) \
	((0 <= val && val < arr_size) ? arr[val] : -1)
#define GET_INT_ENTRY_UNS(arr,val,arr_size) \
	((val < arr_size) ? arr[val] : -1)

	PAGE_RES *pageres;
	PAGE_RES *temp;
	int jj;
	int is_v34_page;
	int is_iaf_page = 0;
	unsigned iaf_initial_speed = 0;

	/* loop down the page res list */
	pageres = fres->reslist_head;
	jj = 1;
	while (pageres)
	{
		if (pageres->bft_type) {

		}	
		else
		{
			if (pageres->eff_page_type)
			{
				if (pageres->eff_page_type & BT_EFF_JPEG_ENABLE)
				{

				}
				if (pageres->eff_page_type & BT_EFF_JBIG)
				{

				}
			}
			else
			{

			}
			
		}
		is_iaf_page = pageres->iaf_final_speed != 0;

		if (is_iaf_page)
		{
			
			if (iaf_initial_speed == 0)
				iaf_initial_speed = pageres->iaf_initial_speed;
		}
		else 
		{
		}

		is_v34_page = BITRATE_RSLT_2400_V34 <= pageres->bit_rate &&
			pageres->bit_rate <= BITRATE_RSLT_33600_V34;

		
		if (!(is_v34_page || fres->media_type == MEDIA_TYPE_T38))
		{
			
		}

		temp = pageres;
		pageres = pageres->next;
#ifdef MILL_DLL
		_dll_free(temp);
#else
		free(temp);
#endif
		jj++;
	}


	*pbEcmYN = GET_INT_ENTRY_UNS(ecm_vals,LINE_DCS(lp)->Error_Correction_Mode, NUM_ECM_VALS);
	sprintf(pszFormat, "%s", GET_STR_STR_ENTRY_UNS(fmt_names, LINE_DCS(lp)->MMR, LINE_DCS(lp)->TwoD_Coding, NUM_FMT_NAMES1,NUM_FMT_NAMES2));
	sprintf(pszSpeed, "%s", GET_STR_ENTRY_UNS(bit_rates,fres->initial_bit_rate,	NUM_BIT_RATES));
	sprintf(pszMediaType, "%s", GET_STR_ENTRY_UNS(media_type_names,fres->media_type, NUM_MEDIA_TYPE_NAMES));
	sprintf(pszFinalPhase, "%s", GET_STR_ENTRY_UNS(term_phase_names,fres->termination_phase, NUM_TERM_PHASE_NAMES));
}








void
process_aoc(BTLINE *lp)
{
    AOC_INFO *aoc = LINE_AOC_INFO(lp);
        
    if (aoc == NULL || aoc->status == BT_AOC_UNAVAILABLE)
        printf("Charge information unavailable.\n");
    else if (aoc->status == BT_AOC_FREE)
        printf("Charge information: FREE.\n");
    else if (aoc->status == BT_AOC_UNITS)
        printf("Charge information: Unit type %d, value %ld\n",
               aoc->charge_info,aoc->charge);
    else if (aoc->status == BT_AOC_CURRENCY)
    {
        static char *currency_names[] = {
            "1/1000","1/100","1/10","1","10","100","1000" };
#define NUM_CURRENCIES (sizeof(currency_names) / sizeof(*currency_names))
        char *cur_name;
            
        cur_name = (0 <= aoc->charge_info &&
                    aoc->charge_info < NUM_CURRENCIES) ?
            currency_names[aoc->charge_info] :
            "Invalid currency";
        printf("Charge information: Currency multiplier %s (%d), value %ld\n",
               cur_name,aoc->charge_info,aoc->charge);
    }
    else
        printf("Charge information: Bad status value %d\n",
               aoc->status);
}

void
process_call_info(CALL_RES *call_res)
{
    if (strlen(call_res->called_party_number))
        printf("Called party number: \"%s\"\n",
               call_res->called_party_number);
    if (strlen(call_res->called_party_subaddress))
        printf("Called party subaddress: \"%s\"\n",
               call_res->called_party_subaddress);
    if (strlen(call_res->calling_party_number))
        printf("Calling party number: \"%s\"\n",
               call_res->calling_party_number);
    if (strlen(call_res->calling_party_subaddress))
        printf("Calling party subaddress: \"%s\"\n",
               call_res->calling_party_subaddress);
    if (strlen(call_res->redir_number))
        printf("Redirection number: \"%s\", reason %X\n",
               call_res->redir_number, call_res->redir_reason);
    if (strlen(call_res->sip_call_id))
        printf("SIP Call-ID: \"%s\"\n",
               call_res->sip_call_id);
}



/****************************************************************
*        NAME 		: void SetT30Param(BTLINE *lp, int nModType, int nCompressType, int nTxGain, int nRxGain )
* DESCRIPTION 	    : 필요한 경우 송수신 전 T.30 파라메터를 설정한다.
*       INPUT 	    : BTLINE *lp : 라인 디바이스
*					  int nModType :  (1 ~ 4)
*                     int nCompressType : LINECOMPR_ANY(No restriction), LINECOMPR_MH (MH only), LINECOMPR_MR_MH(MH or MR only), LINECOMPR_MMR_MR_MH(MH or MR or MMR), LINECOMPR_MMR_MH
*					  int nTxGain : btcall.cfg에 기록된 tx gain보드 높일지 낮출지 (0.5 dB steps) (0=No change,1=0.5dB,2=1.0dB,-1=-0.5dB,-2=-1.0dB,etc)",
*					  int nRxGain : btcall.cfg에 기록된 rx gain보드 높일지 낮출지 (0.5 dB steps) (0=No change,1=0.5dB,2=1.0dB,-1=-0.5dB,-2=-1.0dB,etc)",
*      OUTPUT       : char* pszErrMsg
*     RETURNS 		: 0 : 성공, -1 : 실패
*    CAUTIONS 		: BRKT SR140
*	   EDITOR 		: CGLEE
* MODIFY DATE 	    : 2024.01.30
****************************************************************/
int SetT30Param(BTLINE *lp, int nModType, int nCompressType, int nTxGain, int nRxGain, char* pszErrMsg)
{
	struct args_fax_t30_params hBrktT30;
	BTERR bterr;

	// Start : 매 콜별로 값을 조정해야 할 경우	
	BT_ZERO(hBrktT30);
	
	if(nCompressType > LINECOMPR_ANY && nCompressType <= LINECOMPR_MMR_MH) {
		hBrktT30.line_compression = nCompressType; // // 
	}
	else {
		hBrktT30.line_compression = LINECOMPR_ANY; 
	}
	
	// MODULATION_V27(4800bps), MODULATION_V29(9600bps), MODULATION_V33, MODULATION_V17, MODULATION_V34, MODULATION_IAF(T.38)
	if(nModType == MAX_SPEED_4800) { 
		hBrktT30.modulation_type = MODULATION_V27;
	}
	else if(nModType == MAX_SPEED_9600) { 
		hBrktT30.modulation_type = MODULATION_V29;
	}
	else if(nModType == MAX_SPEED_14400) { 
		hBrktT30.modulation_type = MODULATION_V17;
	}
	else if(nModType == MAX_SPEED_33600) { 
		hBrktT30.modulation_type = MODULATION_V34;
	}
	else {
		hBrktT30.modulation_type = MODULATION_GENERIC;
	}

	// 송신 gain
	if(nTxGain < -10 ) {
		int nMinimum = -10;
		hBrktT30.xmt_level = (char)nMinimum; 
	}
	else if(nTxGain > 10 ) {
		int nMaximum = 10;
		hBrktT30.xmt_level = (char)nMaximum; 
	}
	else {
		hBrktT30.xmt_level = (char)nTxGain;
	}

	// 수신 gain
	if(nRxGain < -10 ) {
		int nMinimum = -10;
		hBrktT30.rcv_level = (char)nMinimum; 
	}
	else if(nRxGain > 10 ) {
		int nMaximum = 10;
		hBrktT30.rcv_level = (char)nMaximum; 
	}
	else {
		hBrktT30.rcv_level = (char)nRxGain;
	}

	hBrktT30. bit_rate = BITRATE_GENERIC;

	BfvFaxT30Params(lp, &hBrktT30);
	if (hBrktT30.res.status != BT_STATUS_OK) {
		BfvErrorMessage(lp,&hBrktT30.res,&bterr);
		sprintf (pszErrMsg, "BfvFaxBeginSendTiff() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
		return (-1);
	}
	return (0);
		
	// End : 매 콜별로 값을 조정해야 할 경우	
}




/****************************************************************
*        NAME 		: int SendFax()
* DESCRIPTION 	    : out 호가 연결된 후 팩스를 전송한다.
*       INPUT 	    : BTLINE *lp : 라인 디바이스
*					  char* pszTifImgName : 전체 경로 발송문서
*                     int fEcmYN - ecm 사용 여부(Yes: >=1, No: -1, No effect : 0 )
*					  char* pszLocalId : 내 팩스 id
*					  int nStartPageForSend : 멀티 페이지 경우 발송 시작 페이지					  
*      OUTPUT       : char* pszRemoteFaxId : 수신측 팩스 id
*					  int* pnSenfPageCnt : 송신이 성공한 페이지수( 부분 송신 포함)
*					  char* pszErrMsg : 
*     RETURNS 		: -1 : 실패, 0 : 성공, 1: 부분 성공
*    CAUTIONS 		: BRKT SR140
*	   EDITOR 		: CGLEE
* MODIFY DATE 	    : 2024.01.26
****************************************************************/
int SendFax( BTLINE *lp, char* pszTifImgName, int fEcmYN, char* pszLocalId, int nStartPageForSend, char* pszRemoteFaxId, int* pnSenfPageCnt, char* pszFaxHangup, char* pszErrMsg)
{
	struct args_tiff hBrktTif;
	struct args_fax hBrktFax;
	
	TFILE* phFile;
	BTERR bterr;
	char szHeader[128];	
	char szErrMsg[256];

	int nFaxDir; // 1 = dir out, 0 : dir in

	int nPageCntOfTiff;
	int nSentFaxPagesCnt; // 발송에 성공한 page cnt
	int nCurPage;
	
	if(!lp) {
		strcpy (pszErrMsg, "!lp");
		return (-1);
	}

	nFaxDir = 1;

	printf("SendFax() Start!!! \n");


	
	// 발송할 tiff의 총 page를 구한다.
	memset(szErrMsg, 0x00, sizeof(szErrMsg));
	nPageCntOfTiff = GetPageCntOfTiff(pszTifImgName, szErrMsg);
	if(nPageCntOfTiff <=0 ) {
		sprintf (pszErrMsg, "GetPageCntOfTiff(%s) { szErrMsg=(%s) }", pszTifImgName, szErrMsg);
		return(-1);
	}

	// 발송을 위해 tiff를 open한다.
	BT_ZERO(hBrktTif);
	hBrktTif.fname = pszTifImgName;
	hBrktTif.fmode = "r";
	phFile = BfvTiffOpen(&hBrktTif);
	if (phFile == NULL) {
		BfvErrorMessage(NULL,&hBrktTif.res,&bterr);
		sprintf (pszErrMsg, "BfvTiffOpen() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
		return (-1);
	}
	// printf ("BfvTiffOpen() { fname=(%s) } \n", name);

	//printf( "BfvFaxBeginSendTiff\n" );
	BT_ZERO(hBrktFax);
	hBrktFax.s_tp = phFile;
	hBrktFax.local_id = pszLocalId;
	BfvFaxSetLocalId(lp, &hBrktFax);

	// nStartPageForSend는 1보다 크고 ,전체 페이지 수보다 작거나 같아야 한다.
	// 멀티page tif의 시작 페이지를 설정한다.
	if( (nStartPageForSend > 1)  && (nStartPageForSend <= nPageCntOfTiff) ) {
		nCurPage = 1;
		for(;;)
		{
			if(nCurPage >= nStartPageForSend) { break; }
			//printf ("Skip This Page { nCurPage=(%d), nStartPageForSend=(%d) \n", nCurPage, nStartPageForSend);
			nCurPage++;

			hBrktTif.tp = phFile;
			hBrktTif.func = dump_func;
			BfvTiffReadIFD(&hBrktTif);
		}
	}

	sprintf(szHeader, "팩스 발송 :  %%y-%%m-%%d %%H:%%M, page %%P");

	hBrktFax.label = szHeader;
	hBrktFax.placement = HDR_HEADER;
	hBrktFax.insert_mode = HDR_MODE_INSERT;
	if(fEcmYN == 0) { // No Effect		 
	}
	else if(fEcmYN > 0) { // ecm 사용
		hBrktFax.ecm_override = 1;
	}
	else { // ecm 사용하지 않음
		hBrktFax.ecm_override = fEcmYN;
	}

	BfvFaxBeginSendTiff (lp,&hBrktFax);
	if (hBrktFax.res.status != BT_STATUS_OK) {
		if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
			sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
		}
		BfvErrorMessage(lp,&hBrktFax.res,&bterr);
		sprintf (pszErrMsg, "BfvFaxBeginSendTiff() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
		if (phFile != NULL) {
			hBrktTif.tp = phFile;
			BfvTiffClose(&hBrktTif);
		}
		return (-1);
	}

	//printf( "BfvFaxGetRemoteInfo\n" );
	BfvFaxGetRemoteInfo(lp, &hBrktFax);
	if (hBrktTif.res.status != BT_STATUS_OK) {
		if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
			sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
		}
		BfvErrorMessage(lp,&hBrktTif.res,&bterr);
		sprintf(pszErrMsg, "BfvFaxGetRemoteInfo() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
		if (phFile != NULL) {
			hBrktTif.tp = phFile;
			BfvTiffClose(&hBrktTif);
		}
		return (-1);
	}
	else {
		sprintf (pszRemoteFaxId, "%s", hBrktFax.remote_info.remote_id );
	}

	//printf( "BfvFaxWaitForTraining\n" );
	BfvFaxWaitForTraining(lp, &hBrktFax);
	if (hBrktTif.res.status != BT_STATUS_OK) {
		if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
			sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
		}
		BfvErrorMessage(lp,&hBrktTif.res,&bterr);
		sprintf (pszErrMsg, "BfvFaxWaitForTraining() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
		if (phFile != NULL) {
			hBrktTif.tp = phFile;
			BfvTiffClose(&hBrktTif);
		}
		return(-1);
	}
        
	for (;;) /* for each page */
    {
        hBrktFax.combine = 0;
			
        if (BfvFaxNextPageTiff(lp,&hBrktFax) <= 0 ) {
			if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
				sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
			}
            if (hBrktFax.res.status != BT_STATUS_OK) {
                BfvErrorMessage(lp,&hBrktFax.res,&bterr);
				sprintf (szErrMsg, "BfvFaxNextPageTiff() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
				if (phFile != NULL) {
					hBrktTif.tp = phFile;
					BfvTiffClose(&hBrktTif);
				}
                return (-1);
            }
            break;
        }

		if( (nStartPageForSend > 0)  && (nStartPageForSend <= nPageCntOfTiff) ) {
			memset(szHeader, 0x00, sizeof(szHeader));
			sprintf(szHeader, "Time is %%y-%%m-%%d %%H:%%M, page %d/%d", nStartPageForSend, nPageCntOfTiff);

			nStartPageForSend++;
			hBrktFax.label = szHeader;
			hBrktFax.placement = HDR_HEADER;
			hBrktFax.insert_mode = HDR_MODE_REPLACE;
			BfvFaxHeader(lp, &hBrktFax);
		}

        BfvFaxSendPageTiff(lp,&hBrktFax);
        if (hBrktFax.res.status != BT_STATUS_OK) {
			if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
				sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
			}
            BfvErrorMessage(lp,&hBrktFax.res,&bterr);
			sprintf (pszErrMsg, "BfvFaxSendPageTiff() { BfvErrorMessage=(%s, %s) }", bterr.short_msg, bterr.long_msg);
			if (phFile != NULL) {
				hBrktTif.tp = phFile;
				BfvTiffClose(&hBrktTif);
			}
            return(-1);
        }	
    }
        

   // 발송이 끝날때 까지 기다린다.
    if (BfvFaxEndOfDocument(lp, &hBrktFax) < 0) {
		if(hBrktFax.res.status == BT_STATUS_ERROR_HANGUP) { // //  get t.30 hangup code			
			sprintf(pszFaxHangup, "%s", GetT30HangupCode(hBrktFax.res.status, nFaxDir));
		}	
        BfvErrorMessage(lp,&hBrktFax.res,&bterr);
		nSentFaxPagesCnt = LINE_PAGE_CT(lp);
		*pnSenfPageCnt = nSentFaxPagesCnt;
		if (phFile != NULL) {
			hBrktTif.tp = phFile;
			BfvTiffClose(&hBrktTif);
		}	

		if(nSentFaxPagesCnt == 0) {
			sprintf (pszErrMsg, "BfvFaxEndOfDocument() 실패 { status=(%d), line_status=(%d), long_msg=(%s, %s) }", 
				hBrktFax.res.status, hBrktFax.res.line_status, bterr.short_msg, bterr.long_msg);
			return(-1); 
		}

		sprintf (pszErrMsg, "BfvFaxEndOfDocument() 부분 송신 성공 { status=(%d), line_status=(%d), long_msg=(%s, %s) }", 
			hBrktFax.res.status, hBrktFax.res.line_status, bterr.short_msg, bterr.long_msg);
        return(1); 
    }
        
	*pnSenfPageCnt = LINE_PAGE_CT(lp);

	if (phFile != NULL) {
		hBrktTif.tp = phFile;
		BfvTiffClose(&hBrktTif);
	}
	return (0);
}


char* PrintCallState(int nCallState)
{
	switch(nCallState)
	{
	case BST_IDLE: return("BST_IDLE");
	case BST_DIAL: return("BST_DIAL");
	case BST_DIAL_COMPLETE: return("BST_DIAL_COMPLETE");
	case BST_ALERTING: return("BST_ALERTING");
	case BST_WAIT_FOR_CALL: return("BST_WAIT_FOR_CALL");
	case BST_CALL_DETECTED: return("BST_CALL_DETECTED");
	case BST_CONNECTED: return("BST_CONNECTED");
	case BST_CLEAR_CALL: return("BST_CLEAR_CALL");
	case BST_DOWN: return("BST_DOWN");
	default: return("BST_UnKnown");
	}
}


int ProcessCallDropRelease(BTLINE *lp, struct args_cc* pBrktCCLow)
{
	int nChIdx;
	struct args_cc args_cc_low;

	if(!lp) { return (-1); }

	memcpy(&args_cc_low, pBrktCCLow, sizeof(args_cc_low));

	nChIdx = LINE_UNIT_NUM(lp);
	BT_ZERO(args_cc_low);
	BfvCallStatus(lp,&args_cc_low); // Retrieves the channel’s current call state
	if (args_cc_low.res.status == BT_STATUS_OK && args_cc_low.state == BST_CONNECTED) {
		struct args_fax hBrktFax;
		BT_ZERO(hBrktFax);
		BfvFaxAbort(lp, &hBrktFax);
		printf ("BfvFaxAbort(nChIdx=%d) \n", nChIdx);	

		BT_ZERO(args_cc_low);
		args_cc_low.cause = IISDNcausNORML_CLR; 
		BfvCallDisconnect(lp,&args_cc_low);
		printf ("BfvCallDisconnect(nChIdx=%d) \n", nChIdx);	
	}

	printf ("BfvCallStatus(nChIdx=%d) { state=(%d : %s) }  \n", nChIdx, args_cc_low.state, PrintCallState(args_cc_low.state));	



	BT_ZERO(args_cc_low);
	BfvCallWaitForRelease(lp,&args_cc_low);
	if (args_cc_low.res.status != BT_STATUS_OK){
		printf ("BfvCallWaitForRelease(nChIdx=%d) \n", nChIdx, args_cc_low.cause);
	}
	else {
		printf ("BfvCallWaitForRelease(nChIdx=%d) \n", nChIdx, args_cc_low.cause);
		printf ("\t{ status=(%d), cause=(%d), cause_location=(%d), SIP subcause=(%d) }\n", args_cc_low.res.status, args_cc_low.cause, args_cc_low.cause_location, args_cc_low.subcause);
	}	
}




//=========================================================================
//		  NAME : char * Print_PriCauseVaule(int causeVal)
// DESCRIPTION : cause value값의 정의를 print한다.ㅜ 
//		 INPUT : int causeVal : q.931 casue value 
//		OUTPUT : None
//	   RETURNS : char *
//=========================================================================
char * Print_PriCauseVaule(int causeVal)
{
	switch(causeVal)
	{
		// Normal event (001)
	case 1:			return("Normal event : Unallocated(unsigned)number");					break;
	case 2:			return("Normal event : no route to specified transit network");			break;
	case 3:			return("Normal event : no route to destination");					break;
	case 4:			return("Normal event : Unallocated(unsigned)numbe");					break;
		//		case 5:			return("channel unacceptabl");					break;
	case 6:			return("Normal event : channel unacceptable");					break;
	case 7:			return("Normal event : call awarded and being delivered in an extablished channel");					break;

	case 16:		return("Normal event : normal call clearing");					break;
	case 17:		return("Normal event : user busy");					break;
	case 18:		return("Normal event : no user responding");					break;
	case 19:			return("Normal event : no answer from user(user alerted)");					break;
	case 21:		return("Normal event : call rejected");					break;
	case 22:		return("Normal event : number changed");					break;
	case 26:		return("Normal event : non-selected user clearing");					break;
	case 27:		return("Normal event : destination out of order");					break;
	case 28:		return("Normal event : invalid number format(address incomplete)");					break;
	case 29:		return("Normal event : facility rejected");					break;
	case 30:		return("Normal event : response to STATUSENQUIRY");					break;
	case 31:		return("Normal event : normal,unspecified");					break;


		// Resource unavailable (010)
	case 34:		return("Resource unavailable : no circuit/channel available");					break;
	case 38:		return("Resource unavailable : :network out of order");			break;
	case 41:		return("Resource unavailable : temporary failure");					break;
	case 42:		return("Resource unavailable : switching equipment congestion");					break;
	case 43:		return("Resource unavailable : access information discarded");					break;
	case 44:		return("Resource unavailable : requested circuit/channel not available");					break;
	case 47:		return("Resource unavailable : resource unavailable,unspecified");					break;

		// Service or option not available (011)
	case 49:		return("Service or option not available : Quality of Service not available");					break;
	case 50:		return("Service or option not available : requested facility no subscribed");					break;
	case 57:		return("Service or option not available : bearer capability not authorized");					break;
	case 58:		return("Service or option not available : bearer capability not presently available");					break;
	case 63:		return("Service or option not available : service or option not available,unspecified");					break;

		// Service or option not implemented (100)
	case 65:		return("Service or option not implemented : bearer capability not implemented");					break;
	case 69:		return("Service or option not implemented : requestedfacilitynotimplemented");					break;
	case 70:		return("Service or option not implemented : only restricted digital information bearer capability is available");					break;
	case 79:		return("Service or option not implemented : service or option not implemented,unspecified");					break;

		// Invalidmessage(e.gparameteroutofrange) (101)
	case 81:		return("Invalid message : invalidcallreferencevalue");					break;
	case 82:		return("Invalid message : identified channel does not exist");					break;
	case 83:		return("Invalid message : a suspended call exists,but this call identity does not resume");					break;
	case 84:		return("Invalid message : call identity in use");					break;
	case 85:		return("Invalid message : no call suspended");					break;
	case 86:		return("Invalid message : call having the requested call identity has been cleared");					break;
	case 88:		return("Invalid message : incompatible destination");					break;
	case 91:		return("Invalid message : invalid transit network selection");					break;
	case 95:		return("Invalid message : invalid message,unspecified");					break;
	case 96:		return("Invalid message : mandatory information element is missing");					break;

		// Protocol error(e.g unknown message) (110)
	case 97:		return("Protocol error : :message type non-existent or not implemented");					break;
	case 98:		return("Protocol error : message not compatible with call state ");					break;
	case 99:		return("Protocol error : information element non-existen or not implemented ");					break;
	case 100:		return("Protocol error : invalid information element contents");					break;
	case 101:		return("Protocol error : message not compatible with call state");					break;
	case 102:		return("Protocol error : recovery on timer expiry");					break;
	case 111:		return("Protocol error : protocol error,unspecified");					break;
	case 127:		return("Protocol error : Interworking, unspecified") ;					break;

	default:
		return ("Undefined Cause Value ");
	}
}

char* GetT30HangupCode(int nLineStatusCode, int nDir)
{

	switch(nLineStatusCode)
	{
	// Call Placement Codes
	case HNG_NORMAL_XMIT: return("HNG_NORMAL_XMIT = Normal and proper end of connection");
	case HNG_RNG_DET: return("HNG_RNG_DET = Ring detected without a successful handshake");
	case HNG_ABORT: return("HNG_ABORT = Call Aborted");
	case HNG_NO_LOOP_CURRENT: return("HNG_NO_LOOP_CURRENT = No loop current");
	case HNG_ISDN_DISCONNECT: return("HNG_ISDN_DISCONNECT = ISDN disconnection");
	// Transmit Phase A Codes
	case HNG_T1_TIMEOUT: return("HNG_T1_TIMEOUT = No answer, T.30 T1 timeout");

	case HNG_INTERRUPT_ACK: return("HNG_INTERRUPT_ACK = No interrupt acknowledge, timeout");
	case HNG_COMM_FAULT: return("HNG_COMM_FAULT = NLoop current still present while playing recorder tone after timeout");
	case HNG_T30_HOLDUP: return("HNG_T30_HOLDUP = T.30 holdup timeout");
	case HNG_HOLDUP_DCN: return("HNG_HOLDUP_DCN = DCN received from host in receive holdup section for FAX PAD mode");
	case HNG_HOLDUP_DCN_NON_FPAD: return("HNG_HOLDUP_DCN_NON_FPAD = DCN received from host in receive holdup section for non-FAX PAD mode");
	case HNG_ERROR_INTERRUPT: return("HNG_ERROR_INTERRUPT = An error interrupt occurred");
	case HNG_INTERRUPT_OVERRUN: return("HNG_INTERRUPT_OVERRUN = The application was unable to process incoming interrupts/commands fast enough, and information was lost.");
	case HNG_UNEXPECTED_IRSDONE: return("HNG_UNEXPECTED_IRSDONE = The channel generated an unexpected 03 (reset done) or 7F interrupt, indicating the existence of a firmware or hardware problem");
	case HNG_IOCTL_ERROR: return("HNG_IOCTL_ERROR = An Bfv API command to the driver returned an error value, indicating that the driver or the operating system detected an erro");
	case HNG_OVERLAY_DLOAD_ERR: return("HNG_OVERLAY_DLOAD_ERR = Error reported at termination of fax overlay download");
	case HNG_MAX_TIMEOUT: return("HNG_MAX_TIMEOUT = Maximum timeout exceeded");
	}
	// Transmit Phase B Codes
	if(nDir == 1) // send
	{
		switch(nLineStatusCode)
		{
		case HNG_INVAL_POLL_ATT: return("HNG_INVAL_POLL_ATT = Invalid Polling Attempt");
		case HNG_XMITB_TIMEOUT: return("HNG_XMITB_TIMEOUT = Unspecified transmit Phase B error");
		case HNG_XMITB_NORM: return("HNG_XMITB_NORM = Remote cannot receive or send");
		case HNG_XMITB_MISC: return("HNG_XMITB_MISC = COMREC error, Phase B transmit");
		case HNG_XMITB_COMREC_VCNR: return("HNG_XMITB_COMREC_VCNR = COMREC invalid command received");
		case HNG_XMITB_SE: return("HNG_XMITB_SE = RSPREC error");
		case HNG_XMITB_DCS_FTC: return("HNG_XMITB_DCS_FTC = DCS sent three times without response");
		case HNG_XMITB_DIS_FTC: return("HNG_XMITB_DIS_FTC = DIS/DTC received three times; DCS not recognized");
		case HNG_XMITB_TRAINFAIL: return("HNG_XMITB_TRAINFAIL = Failure to train");
		case HNG_XMITB_RSPREC_VCNR: return("HNG_XMITB_RSPREC_VCNR = RSPREC invalid response received");
		case HNG_XMITB_COMREC_DCN: return("HNG_XMITB_COMREC_DCN = DCN received in COMREC");
		case HNG_XMITB_RSPREC_DCN: return("HNG_XMITB_RSPREC_VCNR = DCN received in RSPREC");
		case HNG_PHASEB_INCOMPAT_FMT: return("HNG_PHASEB_INCOMPAT_FMT = Incompatible fax formats, for example, a page width mismatch");
		case HNG_XMITB_INVAL_DMACNT: return("HNG_XMITB_INVAL_DMACNT = Invalid DMA count specified for transmitter");
		case HNG_XMITB_FTM_NOECM: return("HNG_XMITB_FTM_NOECM = Binary File Transfer specified, but ECM not enabled on transmitter");
		case HNG_XMITB_INCMP_FTM: return("HNG_XMITB_INCMP_FTM = Binary File Transfer mode specified, but not supported by receiver");
		case HNG_XMITB_INCMP_EFF: return("HNG_XMITB_INCMP_EFF = Remote does not support EFF page options required by host");
		case HNG_XMITB_NOEFF: return("HNG_XMITB_INCMP_FTM = Remote does not support EFF page coding");
			// Transmit Phase D Codes
		case HNG_XMITD_RR_NORES: return("HNG_XMITD_RR_NORES = No response to RR after three tries");
		case HNG_XMITD_CTC_NORES: return("HNG_XMITB_SE = No response to CTC, or response was not CTR");
		case HNG_XMITD_T5TO_RR: return("HNG_XMITD_T5TO_RR = T5 time out since receiving first RNR");
		case HNG_XMITD_NOCONT_NSTMSG: return("HNG_XMITD_NOCONT_NSTMSG = Do not continue with next message after receiving ERR");
		case HNG_XMITD_ERRRES_EOREOP: return("HNG_XMITD_ERRRES_EOREOP = ERR response to EOR-EOP or EOR-PRI-EOP");
		case HNG_XMITD_RTN_DCN: return("HNG_XMITD_RTN_DCN = Transmitted DCN after receiving RTN");
		case HNG_XMITD_PPR_EOR: return("HNG_XMITD_PPR_EOR = EOR-MPS, EOR-EOM, EOR-NULL, EOR-PRI-MPS, or EOR-PRI-EOM sent after fourth PPR received");
		case HNG_XMITD_SE: return("HNG_XMITD_SE = RSPREC error");
		case HNG_XMITD_MPS_FTC: return("HNG_XMITD_MPS_FTC = No response to MPS, repeated three times");
		case HNG_XMITD_MPS_VCNR: return("HNG_XMITD_MPS_VCNR = Invalid response to MPS");
		case HNG_XMITD_EOP_FTC: return("HNG_XMITD_EOP_FTC = No response to EOP repeated three times");
		case HNG_XMITD_EOP_VCNR: return("HNG_XMITD_EOP_VCNR = Invalid response to EOP");
		case HNG_XMITD_EOM_FTC: return("HNG_XMITD_EOM_FTC = No response to EOM, repeated three times");
		case HNG_XMITD_EOM_VCNR: return("HNG_XMITD_EOM_VCNR = Invalid response to EOM");
		case HNG_XMITD_RSPREC_DCN: return("HNG_XMITD_RSPREC_DCN = DCN received in RSPREC");
		case HNG_XMITD_PPSNULL_NORES: return("HNG_XMITD_PPSNULL_NORES = No response received after third try for PPS-NULL");
		case HNG_XMITD_PPSMPS_NORES: return("HNG_XMITD_PPSMPS_NORES = No response received after third try for PPS-MPS");
		case HNG_XMITD_PPSEOP_NORES: return("HNG_XMITD_PPSEOP_NORES = No response received after third try for PPS-EOP");
		case HNG_XMITD_PPSEOM_NORES: return("HNG_XMITD_PPSEOM_NORES = No response received after third try for PPS-EOM");
		case HNG_XMITD_EORNULL_NORES: return("HNG_XMITD_EORNULL_NORES = No response received after third try for EOR-NULL");
		case HNG_XMITD_EORMPS_NORES: return("HNG_XMITD_EORMPS_NORES = No response received after third try for EOR-MPS");
		case HNG_XMITD_EOREOP_NORES: return("HNG_XMITD_EOREOP_NORES = No response received after third try for EOR-EOP");
		case HNG_XMITD_EOREOM_NORES: return("HNG_XMITD_EOREOM_NORES = No response received after third try for EOR-EOM");
		}
	}
	else {
	// Receive Phase B Codes
		switch(nLineStatusCode)
		{
		case HNG_RCVB_TIMEOUT: return("HNG_RCVB_TIMEOUT = Unspecified receive Phase B error");
		case HNG_RCVB_SE: return("HNG_RCVB_SE = RSPREC error");
		case HNG_RCVB_MISC: return("HNG_RCVB_MISC = COMREC error");
		case HNG_T2_PNOTREC: return("HNG_T2_PNOTREC = T.30 T2 timeout, expected page not received");
		case HNG_RCVB_T1_TIMEOUT: return("HNG_RCVB_T1_TIMEOUT = T.30 T1 timeout after EOM received");
		case HNG_NORMAL_RCV: return("HNG_NORMAL_RCV = DCN received in COMREC");
		case HNG_RCVB_RSPREC_DCN: return("HNG_RCVB_RSPREC_DCN = DCN received in RSPREC");
		case HNG_T2_TIMEOUT: return("HNG_T2_TIMEOUT = T.30 T2 timeout, expected page received");
		case HNG_RCVB_INVAL_DMACNT: return("HNG_RCVB_INVAL_DMACNT = Invalid DMA count specified for receiver");
		case HNG_RCVB_FTM_NOECM: return("HNG_RCVB_FTM_NOECM = Binary File Transfer specified, but ECM not supported by receiver");
		// Receive Phase D Codes
		case HNG_RCVD_SE_VCNR: return("HNG_RCVD_SE_VCNR = RSPREC invalid response received");
		case HNG_RCVD_COMREC_VCNR: return("HNG_RCVD_COMREC_VCNR = COMREC invalid response received");
		case HNG_RCVD_T3TO_NORESP: return("HNG_RCVD_T3TO_NORESP = T3 timeout; no local response for remote voice interrupt");
		case HNG_RCVD_T2TO: return("HNG_RCVD_T2TO = T2 timeout; no command received after responding RNR");
		case HNG_RCVD_DCN_COMREC: return("HNG_RCVD_DCN_COMREC = DCN received for command received.");
		case HNG_RCVD_COMREC_ERR: return("HNG_RCVD_COMREC_ERR = Command receive error");
		case HNG_RCVD_BLKCT_ERR: return("HNG_RCVD_BLKCT_ERR = Receive block count error in ECM mode");
		case HNG_RCVD_PGCT_ERR: return("HNG_RCVD_PGCT_ERR = Receive page count error in ECM mode");
		case HNG_RCVD_EOR: return("HNG_RCVD_EOR = EOR received in phase D");
		case HNG_RCVD_RNRTO: return("HNG_RCVD_RNRTO = Timeout while repeating RNR");
		// Phase C Codes
		case HNG_RCVC_EOL_TIMEOUT: return("HNG_RCVC_EOL_TIMEOUT = No EOL received in a 5-second period");
		case HNG_RCVC_BAD_MMR: return("HNG_RCVC_BAD_MMR = Bad MMR data received from remote");
		case HNG_RCVC_ECM_ZERO_LINES: return("HNG_RCVC_ECM_ZERO_LINES = Zero lines received from remote in ECM mode");
		}
	}
}