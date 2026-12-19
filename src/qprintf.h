/**********************************************************
 * QPRINTF: let gcc and clang check the arguments of the
 * printf-like functions of qico
 **********************************************************/
#ifndef __QPRINTF_H__
#define __QPRINTF_H__

#if defined( __GNUC__ ) || defined( __clang__ )
#  define QPRINTF( f, a ) __attribute__ (( format( printf, f, a )))
#else
#  define QPRINTF( f, a )
#endif

#endif
