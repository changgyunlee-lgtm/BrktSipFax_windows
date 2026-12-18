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
*   Filename:       funcmap.h
*   %date_modified: Tue Oct  6 16:21:36 2015 %
*   Description:    Header file defines mapping MillXyz to external or 
*   internal versions of function names.
*
*****************************************************************************/


/* Undefs of previous definitions */
#undef B_APIE1
#undef B_APIE2

#undef MillActivityTrigger
#undef MillActivityWait
#undef MillBoardNotify
#undef MillBoardStateGet
#undef MillBoardStateSet
#undef MillBoardTemperatureGet
#undef MillBoardTemperatureThreshSet
#undef MillBoardTest
#undef MillCPGen
#undef MillCPGenAdv
#undef MillCallAccept
#undef MillCallCtrlInit
#undef MillCallDisconnect
#undef MillCallDivert
#undef MillCallHold
#undef MillCallReject
#undef MillCallForwardDivert
#undef MillCallRetrieve
#undef MillCallRingDetect
#undef MillCallSendAlerting
#undef MillCallSWClearConns
#undef MillCallSWConnect
#undef MillCallSWConnectIP
#undef MillCallSWGetConns
#undef MillCallSWGetInfo
#undef MillCallSetup
#undef MillCallSignalingStateMonitor
#undef MillCallSignalingStateSet
#undef MillCallTransferComplete
#undef MillCallWaitForAccept
#undef MillCallWaitForAlerting
#undef MillCallWaitForComplete
#undef MillCallWaitForDivert
#undef MillCallWaitForHold
#undef MillCallWaitForRelease
#undef MillCallWaitForForwardDivert
#undef MillCallWaitForRetrieve
#undef MillCallWaitForSetup
#undef MillCallWaitTransferComplete
#undef MillCheckAddress
#undef MillCheckFacility
#undef MillClearInput
#undef MillClearOutput
#undef MillClearOutputAddr
#undef MillDataCP
#undef MillDataFSK
#undef MillDebugModeSetAdv
#undef MillDialDBCheck
#undef MillDialDBList
#undef MillDialDBUpdate
#undef MillDirectXfer
#undef MillErrorMessage
#undef MillFaxAbort
#undef MillFaxBegin
#undef MillFaxBeginRaw
#undef MillFaxBeginReceive
#undef MillFaxBeginSend
#undef MillFaxBeginSendRaw
#undef MillFaxBeginSendTiff
#undef MillFaxBeginTiff
#undef MillFaxCheckModeSwitch
#undef MillFaxDownloadFont
#undef MillFaxDownloadFontData
#undef MillFaxEndOfDocument
#undef MillFaxEndReception
#undef MillFaxGetRemoteInfo
#undef MillFaxHeader
#undef MillFaxNextPage
#undef MillFaxNextPageDCX
#undef MillFaxNextPageRaw
#undef MillFaxNextPageTiff
#undef MillFaxOverlay
#undef MillFaxPageParams
#undef MillFaxPoll
#undef MillFaxRcvPageDCX
#undef MillFaxRcvPageTiff
#undef MillFaxReceive
#undef MillFaxReceiveData
#undef MillFaxReceiveFile
#undef MillFaxReceivePage
#undef MillFaxReceivePages
#undef MillFaxRelayStart
#undef MillFaxRelayStop
#undef MillFaxSend
#undef MillFaxSendData
#undef MillFaxSendFile
#undef MillFaxSendPage
#undef MillFaxSendPageDCX
#undef MillFaxSendPageTiff
#undef MillFaxSetLocalId
#undef MillFaxSetModeSwitch
#undef MillFaxSetNSF
#undef MillFaxSetReceiveFmt
#undef MillFaxSetSubPwdSep
#undef MillFaxSpace
#undef MillFaxStripParams
#undef MillFaxT30Holdup
#undef MillFaxT30Params
#undef MillFaxT4TimerParams
#undef MillFaxTurnaround
#undef MillFaxWaitForTraining
#undef MillFeatureSetDownload
#undef MillFeatureSetDownloadData
#undef MillFeatureSetQuery
#undef MillFirmwareDownload
#undef MillFirmwareDownloadData
#undef MillFormAddTag
#undef MillFormAddTags
#undef MillFormAddTagsV
#undef MillFormCmd
#undef MillFormExtByte
#undef MillFormExtShort
#undef MillFormNbytes
#undef MillFormPktHeader
#undef MillFormSendCmd
#undef MillFormTag
#undef MillGetCmdFromPkt
#undef MillGetTaggedValues
#undef MillGetVar
#undef MillHistoryClear
#undef MillHistoryClearModChan
#undef MillHistoryClearUnit
#undef MillHistoryDump
#undef MillHistoryDumpModChan
#undef MillHistoryDumpUnit
#undef MillIPCallControlNotify
#undef MillISDNStatus
#undef MillInfopktClose
#undef MillInfopktFseek
#undef MillInfopktFtell
#undef MillInfopktGet
#undef MillInfopktOpen
#undef MillInfopktOpenMem
#undef MillInfopktPut
#undef MillInfopktUnget
#undef MillInfopktUser
#undef MillLineAlert
#undef MillLineAnswerISDN
#undef MillLineAttach
#undef MillLineCallProgressDisable
#undef MillLineCallProgressEnable
#undef MillLineCallProgressProgram
#undef MillLineConfig
#undef MillLineDialStringISDN
#undef MillLineDivert
#undef MillLineHold
#undef MillLineInfo
#undef MillLineInterruptLimit
#undef MillLineOrigCallDBISDN
#undef MillLineOriginateCallISDN
#undef MillLineForwardDivert
#undef MillLineReset
#undef MillLineRetrieve
#undef MillLineTerminateCallISDN
#undef MillLineTransfer
#undef MillLineTransferCancel
#undef MillLineTransferCapabilityQuery
#undef MillLineTransferComplete
#undef MillLineWaitForCallISDN
#undef MillLinesAvail
#undef MillLoopCurrentDetectDisableISDN
#undef MillLoopCurrentDetectEnableISDN
#undef MillModuleConfigSpecsGet
#undef MillModuleDeactivate
#undef MillModuleInfo
#undef MillNetworkConfigGet
#undef MillNetworkConfigSave
#undef MillNetworkConfigSet
#undef MillNetworkQuery
#undef MillParseCmd
#undef MillParseExtByte
#undef MillParseExtShort
#undef MillParseNbytes
#undef MillParsePktHeader
#undef MillParseTaggedValueInt
#undef MillProcessCmd
#undef MillPromptClose
#undef MillPromptOpen
#undef MillPromptPlay
#undef MillRcvCmds
#undef MillRcvProcessPkt
#undef MillReceivePkt
#undef MillSendCmd
#undef MillSendPkt
#undef MillSendPktProcess
#undef MillSendSimpleCmd
#undef MillSessionAttach
#undef MillSessionDetach
#undef MillSetSingleVar
#undef MillSetVars
#undef MillSpeechCacheConfigure
#undef MillSpeechCacheDisable
#undef MillSpeechCacheEnable
#undef MillSpeechCacheFlush
#undef MillSpeechCacheGetInfo
#undef MillSpeechCachePlay
#undef MillSpeechEchoCancelControl
#undef MillSpeechModify
#undef MillSpeechPlay
#undef MillSpeechPlayData
#undef MillSpeechPlayFile
#undef MillSpeechPlayWave
#undef MillSpeechQuerySummationGroup
#undef MillSpeechRecord
#undef MillSpeechRecordData
#undef MillSpeechRecordFile
#undef MillSpeechRecordWave
#undef MillT434EmitFile
#undef MillT434ParseFile
#undef MillT434TagName
#undef MillTelephGetInfo
#undef MillTelephReset
#undef MillTelephSave
#undef MillTiffClose
#undef MillTiffOpen
#undef MillTiffReadIFD
#undef MillTiffReadImage
#undef MillTiffReadRes
#undef MillTiffWriteIFD
#undef MillTiffWriteImage
#undef MillTiffWriteRes
#undef MillToneDetectDisable
#undef MillToneDetectEnable
#undef MillToneFlush
#undef MillToneGet
#undef MillTonePeek
#undef MillTonePlay
#undef MillTonePlayBeep
#undef MillToneUnget
#undef MillWaitCmd
#undef MillLineCCProtocolGet

#undef _mill_acquire_crit_sec
#undef _mill_release_crit_sec
#undef _mill_reset_crit_sec
#undef _mill_set_res_hangup
#undef _mill_set_res_gdi_sts
#undef _mill_fax_send_data
#undef _mill_host_ctrl_send


#if !(defined(MILL_SOURCE_COMPILE) && defined(DO_INTERN_NAMES))

/* External definitions, for applications. */

#define B_APIE1 M_APIE1
#define B_APIE2 M_APIE2

#else

/* Internal definitions, for library source. */

#define B_APIE1
#define B_APIE2

#define MillActivityTrigger MillIntActivityTrigger
#define MillActivityWait MillIntActivityWait
#define MillBoardNotify MillIntBoardNotify
#define MillBoardStateGet MillIntBoardStateGet
#define MillBoardStateSet MillIntBoardStateSet
#define MillBoardTemperatureGet MillIntBoardTemperatureGet
#define MillBoardTemperatureThreshSet MillIntBoardTemperatureThreshSet
#define MillBoardTest MillIntBoardTest
#define MillCPGen MillIntCPGen
#define MillCPGenAdv MillIntCPGenAdv
#define MillCallAccept MillIntCallAccept
#define MillCallCtrlInit MillIntCallCtrlInit
#define MillCallDisconnect MillIntCallDisconnect
#define MillCallDivert MillIntCallDivert
#define MillCallHold MillIntCallHold
#define MillCallReject MillIntCallReject
#define MillCallForwardDivert MillIntCallForwardDivert
#define MillCallRetrieve MillIntCallRetrieve
#define MillCallRingDetect MillIntCallRingDetect
#define MillCallSendAlerting MillIntCallSendAlerting
#define MillCallSWClearConns MillIntCallSWClearConns
#define MillCallSWConnect MillIntCallSWConnect
#define MillCallSWConnectIP MillIntCallSWConnectIP
#define MillCallSWGetConns MillIntCallSWGetConns
#define MillCallSWGetInfo MillIntCallSWGetInfo
#define MillCallSetup MillIntCallSetup
#define MillCallSignalingStateMonitor MillIntCallSignalingStateMonitor
#define MillCallSignalingStateSet MillIntCallSignalingStateSet
#define MillCallTransferComplete MillIntCallTransferComplete
#define MillCallWaitForAccept MillIntCallWaitForAccept
#define MillCallWaitForAlerting MillIntCallWaitForAlerting
#define MillCallWaitForComplete MillIntCallWaitForComplete
#define MillCallWaitForDivert MillIntCallWaitForDivert
#define MillCallWaitForHold MillIntCallWaitForHold
#define MillCallWaitForRelease MillIntCallWaitForRelease
#define MillCallWaitForForwardDivert MillIntCallWaitForForwardDivert
#define MillCallWaitForRetrieve MillIntCallWaitForRetrieve
#define MillCallWaitForSetup MillIntCallWaitForSetup
#define MillCallWaitTransferComplete MillIntCallWaitTransferComplete
#define MillCheckAddress MillIntCheckAddress
#define MillCheckFacility MillIntCheckFacility
#define MillClearInput MillIntClearInput
#define MillClearOutput MillIntClearOutput
#define MillClearOutputAddr MillIntClearOutputAddr
#define MillDataCP MillIntDataCP
#define MillDataFSK MillIntDataFSK
#define MillDebugModeSetAdv MillIntDebugModeSetAdv
#define MillDialDBCheck MillIntDialDBCheck
#define MillDialDBList MillIntDialDBList
#define MillDialDBUpdate MillIntDialDBUpdate
#define MillDirectXfer MillIntDirectXfer
#define MillErrorMessage MillIntErrorMessage
#define MillFaxAbort MillIntFaxAbort
#define MillFaxBegin MillIntFaxBegin
#define MillFaxBeginRaw MillIntFaxBeginRaw
#define MillFaxBeginReceive MillIntFaxBeginReceive
#define MillFaxBeginSend MillIntFaxBeginSend
#define MillFaxBeginSendRaw MillIntFaxBeginSendRaw
#define MillFaxBeginSendTiff MillIntFaxBeginSendTiff
#define MillFaxBeginTiff MillIntFaxBeginTiff
#define MillFaxCheckModeSwitch MillIntFaxCheckModeSwitch
#define MillFaxDownloadFont MillIntFaxDownloadFont
#define MillFaxDownloadFontData MillIntFaxDownloadFontData
#define MillFaxEndOfDocument MillIntFaxEndOfDocument
#define MillFaxEndReception MillIntFaxEndReception
#define MillFaxGetRemoteInfo MillIntFaxGetRemoteInfo
#define MillFaxHeader MillIntFaxHeader
#define MillFaxNextPage MillIntFaxNextPage
#define MillFaxNextPageDCX MillIntFaxNextPageDCX
#define MillFaxNextPageRaw MillIntFaxNextPageRaw
#define MillFaxNextPageTiff MillIntFaxNextPageTiff
#define MillFaxOverlay MillIntFaxOverlay
#define MillFaxPageParams MillIntFaxPageParams
#define MillFaxPoll MillIntFaxPoll
#define MillFaxRcvPageDCX MillIntFaxRcvPageDCX
#define MillFaxRcvPageTiff MillIntFaxRcvPageTiff
#define MillFaxReceive MillIntFaxReceive
#define MillFaxReceiveData MillIntFaxReceiveData
#define MillFaxReceiveFile MillIntFaxReceiveFile
#define MillFaxReceivePage MillIntFaxReceivePage
#define MillFaxReceivePages MillIntFaxReceivePages
#define MillFaxRelayStart MillIntFaxRelayStart
#define MillFaxRelayStop MillIntFaxRelayStop
#define MillFaxSend MillIntFaxSend
#define MillFaxSendData MillIntFaxSendData
#define MillFaxSendFile MillIntFaxSendFile
#define MillFaxSendPage MillIntFaxSendPage
#define MillFaxSendPageDCX MillIntFaxSendPageDCX
#define MillFaxSendPageTiff MillIntFaxSendPageTiff
#define MillFaxSetLocalId MillIntFaxSetLocalId
#define MillFaxSetModeSwitch MillIntFaxSetModeSwitch
#define MillFaxSetNSF MillIntFaxSetNSF
#define MillFaxSetReceiveFmt MillIntFaxSetReceiveFmt
#define MillFaxSetSubPwdSep MillIntFaxSetSubPwdSep
#define MillFaxSpace MillIntFaxSpace
#define MillFaxStripParams MillIntFaxStripParams
#define MillFaxT30Holdup MillIntFaxT30Holdup
#define MillFaxT30Params MillIntFaxT30Params
#define MillFaxT4TimerParams MillIntFaxT4TimerParams
#define MillFaxTurnaround MillIntFaxTurnaround
#define MillFaxWaitForTraining MillIntFaxWaitForTraining
#define MillFeatureSetDownload MillIntFeatureSetDownload
#define MillFeatureSetDownloadData MillIntFeatureSetDownloadData
#define MillFeatureSetQuery MillIntFeatureSetQuery
#define MillFirmwareDownload MillIntFirmwareDownload
#define MillFirmwareDownloadData MillIntFirmwareDownloadData
#define MillFormAddTag MillIntFormAddTag
#define MillFormAddTags MillIntFormAddTags
#define MillFormAddTagsV MillIntFormAddTagsV
#define MillFormCmd MillIntFormCmd
#define MillFormExtByte MillIntFormExtByte
#define MillFormExtShort MillIntFormExtShort
#define MillFormNbytes MillIntFormNbytes
#define MillFormPktHeader MillIntFormPktHeader
#define MillFormSendCmd MillIntFormSendCmd
#define MillFormTag MillIntFormTag
#define MillGetCmdFromPkt MillIntGetCmdFromPkt
#define MillGetTaggedValues MillIntGetTaggedValues
#define MillGetVar MillIntGetVar
#define MillHistoryClear MillIntHistoryClear
#define MillHistoryClearModChan MillIntHistoryClearModChan
#define MillHistoryClearUnit MillIntHistoryClearUnit
#define MillHistoryDump MillIntHistoryDump
#define MillHistoryDumpModChan MillIntHistoryDumpModChan
#define MillHistoryDumpUnit MillIntHistoryDumpUnit
#define MillISDNStatus MillIntISDNStatus
#define MillInfopktClose MillIntInfopktClose
#define MillInfopktFseek MillIntInfopktFseek
#define MillInfopktFtell MillIntInfopktFtell
#define MillInfopktGet MillIntInfopktGet
#define MillInfopktOpen MillIntInfopktOpen
#define MillInfopktOpenMem MillIntInfopktOpenMem
#define MillInfopktPut MillIntInfopktPut
#define MillInfopktUnget MillIntInfopktUnget
#define MillInfopktUser MillIntInfopktUser
#define MillLineAlert MillIntLineAlert
#define MillLineAnswerISDN MillIntLineAnswerISDN
#define MillLineAttach MillIntLineAttach
#define MillLineCallProgressDisable MillIntLineCallProgressDisable
#define MillLineCallProgressEnable MillIntLineCallProgressEnable
#define MillLineCallProgressProgram MillIntLineCallProgressProgram
#define MillLineConfig MillIntLineConfig
#define MillLineDialStringISDN MillIntLineDialStringISDN
#define MillLineDivert MillIntLineDivert
#define MillLineHold MillIntLineHold
#define MillLineInfo MillIntLineInfo
#define MillLineInterruptLimit MillIntLineInterruptLimit
#define MillLineOrigCallDBISDN MillIntLineOrigCallDBISDN
#define MillLineOriginateCallISDN MillIntLineOriginateCallISDN
#define MillLineForwardDivert MillIntLineForwardDivert
#define MillLineReset MillIntLineReset
#define MillLineRetrieve MillIntLineRetrieve
#define MillLineTerminateCallISDN MillIntLineTerminateCallISDN
#define MillLineTransfer MillIntLineTransfer
#define MillLineTransferCancel MillIntLineTransferCancel
#define MillLineTransferCapabilityQuery MillIntLineTransferCapabilityQuery
#define MillLineTransferComplete MillIntLineTransferComplete
#define MillLineWaitForCallISDN MillIntLineWaitForCallISDN
#define MillLinesAvail MillIntLinesAvail
#define MillLoopCurrentDetectDisableISDN MillIntLoopCurrentDetectDisableISDN
#define MillLoopCurrentDetectEnableISDN MillIntLoopCurrentDetectEnableISDN
#define MillModuleConfigSpecsGet MillIntModuleConfigSpecsGet
#define MillModuleDeactivate MillIntModuleDeactivate
#define MillModuleInfo MillIntModuleInfo
#define MillNegotiateMedia MillIntNegotiateMedia
#define MillNetworkConfigGet MillIntNetworkConfigGet
#define MillNetworkConfigSave MillIntNetworkConfigSave
#define MillNetworkConfigSet MillIntNetworkConfigSet
#define MillNetworkQuery MillIntNetworkQuery
#define MillParseCmd MillIntParseCmd
#define MillParseExtByte MillIntParseExtByte
#define MillParseExtShort MillIntParseExtShort
#define MillParseNbytes MillIntParseNbytes
#define MillParsePktHeader MillIntParsePktHeader
#define MillParseTaggedValueInt MillIntParseTaggedValueInt
#define MillProcessCmd MillIntProcessCmd
#define MillPromptClose MillIntPromptClose
#define MillPromptOpen MillIntPromptOpen
#define MillPromptPlay MillIntPromptPlay
#define MillRcvCmds MillIntRcvCmds
#define MillRcvProcessPkt MillIntRcvProcessPkt
#define MillReceivePkt MillIntReceivePkt
#define MillSendCmd MillIntSendCmd
#define MillSendPkt MillIntSendPkt
#define MillSendPktProcess MillIntSendPktProcess
#define MillSendSimpleCmd MillIntSendSimpleCmd
#define MillSessionAttach MillIntSessionAttach
#define MillSessionDetach MillIntSessionDetach
#define MillSetSingleVar MillIntSetSingleVar
#define MillSetVars MillIntSetVars
#define MillSpeechCacheConfigure MillIntSpeechCacheConfigure
#define MillSpeechCacheDisable MillIntSpeechCacheDisable
#define MillSpeechCacheEnable MillIntSpeechCacheEnable
#define MillSpeechCacheFlush MillIntSpeechCacheFlush
#define MillSpeechCacheGetInfo MillIntSpeechCacheGetInfo
#define MillSpeechCachePlay MillIntSpeechCachePlay
#define MillSpeechEchoCancelControl MillIntSpeechEchoCancelControl
#define MillSpeechModify MillIntSpeechModify
#define MillSpeechPlay MillIntSpeechPlay
#define MillSpeechPlayData MillIntSpeechPlayData
#define MillSpeechPlayFile MillIntSpeechPlayFile
#define MillSpeechPlayWave MillIntSpeechPlayWave
#define MillSpeechQuerySummationGroup MillIntSpeechQuerySummationGroup
#define MillSpeechRecord MillIntSpeechRecord
#define MillSpeechRecordData MillIntSpeechRecordData
#define MillSpeechRecordFile MillIntSpeechRecordFile
#define MillSpeechRecordWave MillIntSpeechRecordWave
#define MillT434EmitFile MillIntT434EmitFile
#define MillT434ParseFile MillIntT434ParseFile
#define MillT434TagName MillIntT434TagName
#define MillTelephGetInfo MillIntTelephGetInfo
#define MillTelephReset MillIntTelephReset
#define MillTelephSave MillIntTelephSave
#define MillTiffClose MillIntTiffClose
#define MillTiffOpen MillIntTiffOpen
#define MillTiffReadIFD MillIntTiffReadIFD
#define MillTiffReadImage MillIntTiffReadImage
#define MillTiffReadRes MillIntTiffReadRes
#define MillTiffWriteIFD MillIntTiffWriteIFD
#define MillTiffWriteImage MillIntTiffWriteImage
#define MillTiffWriteRes MillIntTiffWriteRes
#define MillToneDetectDisable MillIntToneDetectDisable
#define MillToneDetectEnable MillIntToneDetectEnable
#define MillToneFlush MillIntToneFlush
#define MillToneGet MillIntToneGet
#define MillTonePeek MillIntTonePeek
#define MillTonePlay MillIntTonePlay
#define MillTonePlayBeep MillIntTonePlayBeep
#define MillToneUnget MillIntToneUnget
#define MillWaitCmd MillIntWaitCmd
#define MillLineCCProtocolGet MillIntLineCCProtocolGet

#define _mill_acquire_crit_sec _mill_acquire_crit_sec_int
#define _mill_release_crit_sec _mill_release_crit_sec_int
#define _mill_reset_crit_sec _mill_reset_crit_sec_int
#define _mill_set_res_hangup _mill_set_res_hangup_int
#define _mill_set_res_gdi_sts _mill_set_res_gdi_sts_int
#define _mill_fax_send_data _mill_fax_send_data_int
#define _mill_host_ctrl_send _mill_host_ctrl_send_int


#endif
