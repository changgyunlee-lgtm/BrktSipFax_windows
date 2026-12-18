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
*   Filename:       osi_NT.c
*   %date_modified: Tue Nov 20 14:00:13 2007 %
*   Description:    Windows version of OS independent function calls.
*
*****************************************************************************/

#include "osilib.h"

// insert component version string into library
#define COMPONENT_NAME	OSI_API
#include "../../../bfv.api/inc/component_version.h"

#define mill_str1(x) #x
#define mill_stringer(x) mill_str1(x)
char mill_osilib_what_string[] =
    "@(#)BOSTON OSI API V" OSI_API_VERSION;
char mill_osilib_sysdep_what_string[] =
    "@(#)BOSTON OSI API for Windows "
#ifdef _WIN64
    "64-bit ";
#else
    "32-bit ";
#endif

#ifdef _WIN64
/* Doesn't work with old compiler/DDK..., so we can only use
   this conditionally. */
#define MILL_PTR_INT_TYPE UINT_PTR
#else
#define MILL_PTR_INT_TYPE unsigned long
#endif

/* Windows */
/* Thread Functions */
/* requires #include <process.h> */
/* requires multithreadded c runtime library - LIBCMT.LIB or MSVCRT.LIB */

/******************************************************************************
* Function:    
*	int osiThread_Create ( void*             stack_start,
*						   int               stack_size, 
*					  	   void*             (*start_routine)(void *),  
*						   void*             arguments, 
*						   int               flags, 
*						   bt_thread*        thr_id)
*
* Inputs:
*	stack_start		pointer to base address of new threads stack
*	stack_size		size of new threads stack
*	start_routine	pointer to function new thread will execute
*	arguments		pointer to the argument to start_routine
*	flags			attributes for the new thread
*					limited to START_SUSPENDED or 0
*	thr_id			pointer to identifier of new thread. Set by Thread_Create
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/
int osiThread_Create ( void*             stack_start,
				       int               stack_size, 
					   void*             (*start_routine)(void *),  
					   void*             arguments, 
					   int               flags, 
				 	   bt_thread*    thr_id)
{
	int status;
        unsigned junk_thr;

	assert(thr_id != NULL);							/* must have a valid pointer here */

#pragma warning(push)
#pragma warning(disable:4057)
	*thr_id = (HANDLE)_beginthreadex(
				NULL,								/* security param */
				(DWORD) stack_size,					/* stack_size */
				(LPTHREAD_START_ROUTINE) start_routine,		/* start_func */
				arguments,							/* arg to start function */
				(unsigned) flags,					/* flags */
				&junk_thr);							/* new_thread_id */
#pragma warning(pop)

	if(*thr_id == NULL)  	/* _beginthreadex returns 0 if it fails */
	{
		status = -1;
	}
	else
	{
		status = 0;
	}

	return status;
					
}

/******************************************************************************
* Function:  
*	int osiThread_Wait( bt_thread thr_id,  int *status)
*
* Inputs:
*	thr_id	thread to wait for
*	status	pointer to exit status of thr_id. Set by Thread_Wait
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/
int osiThread_Wait( bt_thread thr_id,  int *status)
{
	DWORD	ret_status;

	ret_status = WaitForSingleObject(thr_id, INFINITE);

	if (status != NULL)
		*status = (int) ret_status;

	if (ret_status == WAIT_FAILED)
		return ((int) ret_status);
	else
		return(0);

#if 0
	int result;
	BOOL bSuccess;
	DWORD current_status;

	current_status = STILL_ACTIVE;
	bSuccess = TRUE;

	while ((current_status == STILL_ACTIVE) & (bSuccess != FALSE)) 
	{
		bSuccess = GetExitCodeThread(thr_id, &current_status);
		if (current_status == STILL_ACTIVE)
		{
			Sleep(50);
		}
	}

	*status = (int) current_status;

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		result = (int)GetLastError();
		/* result = -1; */
	}
	
	return result;
#endif
}

/******************************************************************************
* Function:  
*	int osiThread_Destroy( bt_thread thr_id)
*
* Inputs:
*	thr_id	thread to wait for
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/
int osiThread_Destroy( bt_thread thr_id)
{
	int result;
	BOOL bSuccess;

	assert(thr_id != NULL);			/* must have a valid HANDLE here */

	bSuccess = CloseHandle(thr_id);

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		/* result = (int)GetLastError(); */
		result = -1;
	}

	return result;
}

/* Windows */
/* Semaphore Functions */
/* requires #include <winbase.h> */
/* import library: use kernel32.lib */

/******************************************************************************
* Function:
*	int osiSemaphore_Init (bt_sem * Sem_ID_ptr, int resources, int type)
*
* Inputs:
*	Sem_ID		pointer to semaphore ID. Set by Semaphore_Init
*	resources	number of resources protected by this semaphore
*	type		type of semaphore to create. Limited to S_THREAD or S_PROCESS
*
*	returns 0 on success or -1 on failure
*
*******************************************************************************/
int osiSemaphore_Init (bt_sem * Sem_ID_ptr, int resources, int type)
{
	int result;
	SECURITY_ATTRIBUTES sa;

	sa.nLength = sizeof(SECURITY_ATTRIBUTES);
	sa.lpSecurityDescriptor = NULL;
	if (type = S_PROCESS)
	{
		sa.bInheritHandle = TRUE;
	}
	else
	{
		sa.bInheritHandle = FALSE;
	}

	if (resources)
		*Sem_ID_ptr = CreateSemaphore( &sa, resources, resources, NULL);
	else
		*Sem_ID_ptr = CreateSemaphore( &sa, 0, 0x7FFFFFFF, NULL);

	if (*Sem_ID_ptr == NULL)
	{
		result = -1;
	}
	else
	{
		result = 0;
	}

	return result;
}

/******************************************************************************
* Function:
*	int osiSemaphore_Destroy (bt_sem * Sem_ID_ptr)
*
* Inputs:
*	Sem_ID		pointer to semaphore to destroy
*
*	returns 0 on success or -1 on failure
*
*******************************************************************************/
int osiSemaphore_Destroy(bt_sem* Sem_ID_ptr)
{
	int result;
	BOOL bSuccess;

	bSuccess = CloseHandle((HANDLE)*Sem_ID_ptr);

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		result = -1;
	}

	return result;
}

/******************************************************************************
* Function:
*	int osiSemaphore_Increment (bt_sem * Sem_ID_ptr)
*
* Inputs:
*	Sem_ID		pointer to semaphore to release
*
*	returns 0 on success or -1 on failure
*
*******************************************************************************/
int osiSemaphore_Increment (bt_sem * Sem_ID_ptr)
{
	int result;
	BOOL bSuccess;

	bSuccess = ReleaseSemaphore((HANDLE)*Sem_ID_ptr, 1, NULL);

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		/* result = (int)GetLastError(); */
		result = -1;
	}

	return result;
}

/******************************************************************************
* Function:
*	int osiSemaphore_Decrement (bt_sem * Sem_ID_ptr, long timeout)
*
* Inputs:
*
*	Sem_ID		pointer to semaphore to acquire
*	timeout		timeout in case semaphore cannot be acquired, in milliseconds
*                    or INFINITE if no timeout
*
*	returns  0 on success
*	        -1 on timeout
*	        -2 on failure	(NT only)
*
*******************************************************************************/
int osiSemaphore_Decrement (bt_sem *Sem_ID_ptr, long timeout)
{
	DWORD dwReturn;

	dwReturn = WaitForSingleObject((HANDLE)*Sem_ID_ptr, (DWORD) timeout);

	if (dwReturn == WAIT_FAILED)
		return (-2);

	if (dwReturn == WAIT_TIMEOUT)
		return (-1);

	return (0);	// success
}


/* Windows */
/* Mutex Functions */
/* requires #include <winbase.h> */
/* import library: use kernel32.lib */

/******************************************************************************
* Function:
*	int osiMutex_Init (mutex_t * Mutex_ID, int type)
*
* Inputs:
*
*	Mutex		pointer to a mutex
*	type		either M_THREAD or M_PROCESS
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/ 
int osiMutex_Init (bt_mutex * Mutex_ID, int type)
{
	int result;

	*Mutex_ID = (bt_mutex)CreateMutex(NULL, FALSE, NULL);

	if (*Mutex_ID == (bt_mutex)NULL)
	{
		result = -1;
	}
	else
	{
		result = 0;
	}
	return result;
}

/******************************************************************************
* Function:
*	int osiMutex_Acquire(mutex_t * Mutex_ID, long timeout )
*
* Inputs:
*
*	Mutex_ID		pointer to a mutex
*	timeout			timeout in case mutex cannot be acquired, in milliseconds
*                    or INFINITE if no timeout
*
*	returns  0 on success
*	        -1 on timeout
*	        -2 on failure	(NT only)
*
*******************************************************************************/
int osiMutex_Acquire(bt_mutex * Mutex_ID, long timeout)
{
	DWORD dwReturn;

	dwReturn = WaitForSingleObject((HANDLE)*Mutex_ID, (DWORD)timeout);

	if (dwReturn == WAIT_FAILED)
		return (-2);

	if (dwReturn == WAIT_TIMEOUT)
		return (-1);

	return (0);	// success
}

/******************************************************************************
* Function:
*	int osiMutex_Release(mutex_t * Mutex_ID)
*
* Inputs:
*
*	Mutex_ID		pointer to a mutex
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/
int osiMutex_Release(bt_mutex * Mutex_ID)
{
	int result;
	BOOL bSuccess;

	bSuccess = ReleaseMutex((HANDLE)*Mutex_ID);

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		/* result = (int)GetLastError(); */
		result = -1;
	}

	return result;
}

/******************************************************************************
* Function:
*	int osiMutex_Destroy(mutex_t * Mutex_ID)
*
* Inputs:
*
*	Mutex_ID		pointer to a mutex
*
*	returns 0 on success or error code on failure
*
*******************************************************************************/
int osiMutex_Destroy(bt_mutex * Mutex_ID)
{
	int result;
	BOOL bSuccess;

	assert(*Mutex_ID != NULL);			/* must have a valid HANDLE here */

	bSuccess = CloseHandle((HANDLE)* Mutex_ID);

	if (bSuccess)
	{
		result = 0;
	}
	else
	{
		/* result = (int)GetLastError(); */
		result = -1;
	}

	return result;
}

/* Windows */
/* Time and keyboard Functions */
/* requires #include <conio.h> */
/* requires #include <winbase.h> */
/* requires #include <sys/types.h> */
/* requires #include <sys/timeb.h> */
/* requires #include <stdio.h>		*/
/* import library: use kernel32.lib */

/******************************************************************************
* Function:
*	char osiWait_For_Keyboard_Entry ()
*
* Inputs:
*		None
*
*	return is first character of input
*
*******************************************************************************/
char osiWait_For_Keyboard_Entry (void)
{
	char c;
	int result;

	c =  0;
	result = 0;

	while(1)
	{	
		if (kbhit())
		{
			c = (char)getch();
			break;
		}
		Sleep(100);
	}

	return c;

}

/******************************************************************************
* Function:
*	void osiWait (unsigned long MilliTime)
*
* Inputs:
*
*	MilliTime	time in milliseconds to wait before proceeding
*
*******************************************************************************/
void osiWait (unsigned long MilliTime)
{
	/* wait time is in milliseconds */
	Sleep(MilliTime);
}

/******************************************************************************
* Function:
*	void osiGet_Time ( time_x Time)
*
* Inputs:
*
*	Time	structure with current system time
*
*
*******************************************************************************/
void osiGet_Time ( time_x * timebuffer)
{
	_ftime(timebuffer);
}

/******************************************************************************
* Function:
*	void osiGet_Millitime ( void )
*
*   Returns time in milliseconds
*
*
*
*******************************************************************************/
unsigned long osiGet_Millitime(void)
{
	time_x tb;

	_ftime(&tb);
	return ((unsigned long)(tb.time * 1000 + tb.millitm));
}

/******************************************************************************
* Function:
*	void osiGet_Time_Stamp(char * Time_Stamp)
*
* Inputs:
*
*	Time_Stamp	char string with current system time
*
*
*******************************************************************************/
void osiGet_Time_Stamp(char * Time_Stamp)
{
	struct _timeb timebuffer;
	char*	timeline;

	_ftime(&timebuffer);

	timeline = ctime(&(timebuffer.time));

	/* kill new line character */
	timeline[24] = 0;

	sprintf(Time_Stamp,"%.19s.%hu %s", timeline, timebuffer.millitm, &timeline[20]);
}

/******************************************************************************
* Function:
*	int osiSockets_Init (void)
*
* Inputs: none
*
*
* Return 0 on success and -1 on error
*
*******************************************************************************/
int osiSockets_Init (void)
{
	WSADATA wsaData;

	if (WSAStartup (MAKEWORD (1,1), &wsaData) != 0)
		return (-1);
	else
		return (0);
}

/******************************************************************************
* Function:
*	int osiSockets_Destroy (void)
*
* Inputs: none
*
*
* Return 0 on success
*
*******************************************************************************/
int osiSockets_Destroy (void)
{
	WSACleanup ();

	return (0);
}

/******************************************************************************
* Function:
*	bt_socket osiSocket_Create (int iAddressFamily, int iSocketType, int iProtocol)
*
* Inputs:
*
* Return a socket descriptor on success and INVALID_SOCKET on error.
*
*******************************************************************************/
bt_socket osiSocket_Create (int iAddressFamily, int iSocketType, int iProtocol)
{
	return ( socket (iAddressFamily, iSocketType, iProtocol) );
}

/******************************************************************************
* Function:
*	int	osiSocket_Bind (bt_socket btsSocket,
*                       struct sockaddr *saAddress,
*                       int iAddrLength)
*
* Inputs:
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int	osiSocket_Bind (bt_socket btsSocket, struct sockaddr *saAddress, int iAddrLength)
{
	return ( bind (btsSocket, (const struct sockaddr *)saAddress, iAddrLength) );
}

/******************************************************************************
* Function:
*	int	osiSocket_Connect (bt_socket btsSocket, 
*                          const struct sockaddr *saAddress,
*                          int iAddrLength)
*
* Inputs:
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int	osiSocket_Connect (bt_socket btsSocket, const struct sockaddr *saAddress, int iAddrLength)
{
	return ( connect (btsSocket, saAddress, iAddrLength) );
}

/******************************************************************************
* Function:
*	int	osiSocket_Listen (bt_socket btsSocket, int iBackLog)
*
* Inputs: none
*
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int	osiSocket_Listen (bt_socket btsSocket, int iBackLog)
{
	return ( listen (btsSocket, iBackLog) );
}

/******************************************************************************
* Function:
*	bt_socket osiSocket_Accept (bt_socket btsSocket,
*                               struct sockaddr *saAddress,
*                               int *iAddrLength)
*
* Inputs: none
*
*
* Return a valid socket descriptor on success or INVALID_SOCKET on error.
*
*******************************************************************************/
bt_socket osiSocket_Accept (bt_socket btsSocket, struct sockaddr *saAddress, int *iAddrLength)
{
	return ( accept (btsSocket, saAddress, iAddrLength) ); 
}

/******************************************************************************
* Function:
*	int	osiSocket_Close (bt_socket btsSocket)
*
* Inputs: none
*
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int	osiSocket_Close (bt_socket btsSocket)
{
	return ( closesocket (btsSocket) );
}

/******************************************************************************
* Function:
*	int osiSocket_Recv (bt_socket btsSocket,
*                       void *pvBuffer,
*                       int iBufferLength,
*                       int iFlags)
*
* Inputs: none
*
*
* Return the number of bytes received on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int osiSocket_Recv (bt_socket btsSocket, void *pvBuffer, int iBufferLength, int iFlags)
{
	return ( recv (btsSocket, (char *)pvBuffer, iBufferLength, iFlags) );
}

/******************************************************************************
* Function:
*	int osiSocket_Send (bt_socket btsSocket,
*                       const void *pvBuffer,
*                       int iBufferLength,
*                       int iFlags)
*
* Inputs: none
*
* Return the number of bytes sent on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int osiSocket_Send (bt_socket btsSocket, const void *pvBuffer, int iBufferLength, int iFlags)
{
	return ( send (btsSocket, (const char *)pvBuffer, iBufferLength, iFlags) );
}

/******************************************************************************
* Function:
*	int osiSocket_SetOption (bt_socket btsSocket, 
*                            int iLevel, 
*                            int iOptName, 
*                            const void *pvOptVal,
*                            int iOptLength)
*
* Inputs: none
*
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int osiSocket_SetOption (bt_socket btsSocket, int iLevel, int iOptName, const void *pvOptVal, int iOptLength)
{
	return ( setsockopt (btsSocket, iLevel, iOptName, (const char *)pvOptVal, iOptLength) );
}

/******************************************************************************
* Function:
*	int	osiSocket_GetHostName (char *pchHostName, int iNameLength)
*
* Inputs:
*
*
* Return 0 on success or SOCKET_ERROR on error.
*
*******************************************************************************/
int	osiSocket_GetHostName (char *pchHostName, int iNameLength)
{
	return (gethostname (pchHostName, iNameLength) );
}

/******************************************************************************
* Function:
*	struct hostent * osiSocket_GetHostByName (const char *pchHostName)
*
* Inputs:
*
*
* Return a pointer to a hostent structure on success or NULL on error.
*
*******************************************************************************/
struct hostent * osiSocket_GetHostByName (const char *pchHostName)
{
	return ( gethostbyname (pchHostName) );
}

/******************************************************************************
* Function:
*	unsigned short int osiSocket_htons (unsigned short int HostByte)
*
* Converts a short int from host byte order to network byte order.
*
* Inputs:
*
*
*******************************************************************************/
unsigned short int osiSocket_htons (unsigned short int HostByte)
{
	return ( htons (HostByte) );
}

/******************************************************************************
* Function:
*	unsigned long osiLastError(void)
*
* Retrieves last Win32 function error
*
* Inputs:
*
*
*******************************************************************************/
unsigned long osiLastError (void)
{
	return(GetLastError());
}

