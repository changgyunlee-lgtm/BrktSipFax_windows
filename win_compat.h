#ifndef _WIN_COMPAT_H_
#define _WIN_COMPAT_H_

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef _WINSOCK_DEPRECATED_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>
#include <process.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include <signal.h>
#include <limits.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "iphlpapi.lib")

#ifndef strcasecmp
#define strcasecmp _stricmp
#endif

#ifndef strncasecmp
#define strncasecmp _strnicmp
#endif

#if defined(_MSC_VER) && (_MSC_VER < 1900)
static inline int win_snprintf(char* buf, size_t size, const char* fmt, ...)
{
	int ret;
	va_list ap;
	if (!buf || size == 0) {
		return -1;
	}
	va_start(ap, fmt);
	ret = _vsnprintf(buf, size, fmt, ap);
	va_end(ap);
	buf[size - 1] = '\0';
	return ret;
}
#ifndef snprintf
#define snprintf win_snprintf
#endif
#endif

/* Safe null-terminated string copy */
static inline void safe_strcpy(char* dst, size_t dst_size, const char* src)
{
	if (!dst || dst_size == 0) {
		return;
	}
	if (!src) {
		dst[0] = '\0';
		return;
	}
	snprintf(dst, dst_size, "%s", src);
	dst[dst_size - 1] = '\0';
}

/* Safe null-terminated string append */
static inline void safe_strcat(char* dst, size_t dst_size, const char* src)
{
	size_t cur_len;
	if (!dst || dst_size == 0 || !src) {
		return;
	}
	cur_len = strnlen(dst, dst_size);
	if (cur_len >= dst_size - 1) {
		dst[dst_size - 1] = '\0';
		return;
	}
	snprintf(dst + cur_len, dst_size - cur_len, "%s", src);
	dst[dst_size - 1] = '\0';
}

/* Millisecond sleep compatible across Windows/Linux */
static inline void SleepMs(unsigned int ms)
{
	Sleep((DWORD)ms);
}

/* Thread-safe localtime_r wrapper for Windows */
static inline struct tm* win_localtime_r(const time_t* timer, struct tm* buf)
{
	if (!timer || !buf) {
		return NULL;
	}
	if (localtime_s(buf, timer) != 0) {
		return NULL;
	}
	return buf;
}

/* Trim leading and trailing whitespace in-place */
static inline char* trim_whitespace(char* str)
{
	char* end;
	if (!str) {
		return str;
	}
	while (*str && isspace((unsigned char)*str)) {
		str++;
	}
	if (*str == '\0') {
		return str;
	}
	end = str + strlen(str) - 1;
	while (end > str && isspace((unsigned char)*end)) {
		*end-- = '\0';
	}
	return str;
}

#endif /* _WIN_COMPAT_H_ */
