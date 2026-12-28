/*======================================================================
 * EPROTO:  Global function prototypes and declarations MicroEMACS 4.00
 *
 *          written by Daniel Lawrence based on code by Dave G. Conroy,
 *          Steve Wilhite and George Jones
 *====================================================================*/

/*====================================================================*/
#ifndef EPROTO_H_
#define EPROTO_H_
/*====================================================================*/

/*====================================================================*/
/*       1         2         3         4         5         6         7*/
/*34567890123456789012345678901234567890123456789012345678901234567890*/
/*====================================================================*/


/**********************************************************************/
#include "estruct.h"
/**********************************************************************/


/**********************************************************************/
#include <stdio.h>
#include <errno.h>
#include <ctype.h>
/*--------------------------------------------------------------------*/
/* `stdlib.h' and `string.h' will be included below for newer systems */
/**********************************************************************/


/**********************************************************************/
/* Some constants:                                                    */
/**********************************************************************/
/* No braces `()' here!                                               */
#define C_1         1
#define C_2         2
#define C_3         3
#define C_4         4
#define C_5         5
#define C_6         6
#define C_7         7
#define C_8         8
#define C_9         9
#define C_10       10
#define C_14       14
#define C_16       16
#define C_18       18
#define C_20       20
#define C_24       24
#define C_25       25
#define C_30       30
#define C_32       32
#define C_36       36
#define C_40       40
#if     BEGIN_COMMENT_
#define C_50       50
#define C_60       60
#define C_70       70
#endif  /*END_COMMENT_*/
#define C_80       80
#if     BEGIN_COMMENT_
#define C_90       90
#endif  /*END_COMMENT_*/
#define C_95       95
#define C_100     100
#define C_1000   1000
#define C_4096   4096
/*====================================================================*/
#define UMC_UCHAR_MAX   ( 0xFF/***(int)(unsigned char)(-1)***/ )
/**********************************************************************/


/**********************************************************************/
#ifdef  FALSE
# undef  FALSE
#endif
#ifdef  TRUE
# undef  TRUE
#endif

#define FALSE   ( 0 )           /* False, no, bad, etc.               */
#define TRUE    ( 1 )           /* True, yes, good, etc.              */
#define ABORT   ( 2 )           /* Death, ^G, abort, etc.             */
#define FAILD   ( 3 )           /* not-quite fatal false return       */

/* As MicroEMACS often uses coding like `if ( x == TRUE )' it might   */
/* from time to time be necessary to convert between C-BOOL and what  */
/* might call UMC-BOOL:                                               */
/*--------------------------------------------------------------------*/
#define UMC_BOOL(cond)  ( (cond)? TRUE : FALSE )
/**********************************************************************/


/**********************************************************************/
/* The MicroEMACS internal commands accept the arguments f and n:     */
/* - f: A count argument was given                                    */
/* - n: Value of the count argument                                   */
/* If f == FALSE then n defaults to 1.                                */
/* Therefore f == TRUE AND n == 1 may be used as a special case.  It  */
/* may be triggered via command line:                                 */
/*  `1 <command>'                                                     */
/* or interactive:                                                    */
/*  META-n, META-x                                                    */
/*  <command>                                                         */
/*--------------------------------------------------------------------*/
#define UMC_SPECIAL(f, n)   ( (f) && (1 == (n)) ? TRUE : FALSE )
/**********************************************************************/


/**********************************************************************/
#if b_IS_ANSI_C
/**********************************************************************/
/* If possible use XCONCAT* below -- CONCAT* might result in          */
/* undefined behaviour due to unspecified evaluation order for        */
/* multiple '##' operators.                                           */
/**********************************************************************/
# define CONCAT2(x, y)                                  \
    x##y
# define CONCAT3(x, y, z)                               \
    x##y##z
# define CONCAT4(x1, x2, x3, x4)                        \
    x1##x2##x3##x4
# define CONCAT5(x1, x2, x3, x4, x5)                    \
    x1##x2##x3##x4##x5
# define CONCAT6(x1, x2, x3, x4, x5, x6)                \
    x1##x2##x3##x4##x5##x6
# define CONCAT7(x1, x2, x3, x4, x5, x6, x7)            \
    x1##x2##x3##x4##x5##x6##x7
# define CONCAT8(x1, x2, x3, x4, x5, x6, x7, x8)        \
    x1##x2##x3##x4##x5##x6##x7##x8
# define CONCAT9(x1, x2, x3, x4, x5, x6, x7, x8, x9)    \
    x1##x2##x3##x4##x5##x6##x7##x8##x9
/**********************************************************************/
/* Expand argument macros, concatenate from left to right.            */
/**********************************************************************/
# define XCONCAT2(x, y)                                 \
    CONCAT2(x, y)
# define XCONCAT3(x, y, z)                              \
    XCONCAT2(XCONCAT2(x, y), z)
# define XCONCAT4(x1, x2, x3, x4)                       \
    XCONCAT2(XCONCAT3(x1, x2, x3), x4)
# define XCONCAT5(x1, x2, x3, x4, x5)                   \
    XCONCAT2(XCONCAT4(x1, x2, x3, x4), x5)
# define XCONCAT6(x1, x2, x3, x4, x5, x6)               \
    XCONCAT2(XCONCAT5(x1, x2, x3, x4, x5), x6)
# define XCONCAT7(x1, x2, x3, x4, x5, x6, x7)           \
    XCONCAT2(XCONCAT6(x1, x2, x3, x4, x5, x6), x7)
# define XCONCAT8(x1, x2, x3, x4, x5, x6, x7, x8)       \
    XCONCAT2(XCONCAT7(x1, x2, x3, x4, x5, x6, x7), x8)
# define XCONCAT9(x1, x2, x3, x4, x5, x6, x7, x8, x9)   \
    XCONCAT2(XCONCAT8(x1, x2, x3, x4, x5, x6, x7, x8), x9)
/**********************************************************************/

/**********************************************************************/
/*
 * CASRT(condition):
 *
 * Use this macro to test a condition at compile time instead of
 * runtime.  If condition is false, the compiler will abort with an
 * error.  This is really useful, if you want to check e.g. sizes of
 * structures against given needs.  Example: CASRT( SIZEOF(int) ==
 * SIZEOF(long) );
 *
 * For Pre-ANSI-C only simple conditions (no '&&', no '||') are allowed:
 * Try to reformalute conditions e.g. using `&' and `|'.
 */
# define CASRT_0(condition)  typedef     int XCONCAT3(dummy_, __LINE__, _)[(condition)?1:-1]
# ifdef __cplusplus
#  define CASRT_1(condition) extern "C"  int XCONCAT3(dummy_, __LINE__, _)[(condition)?1:-1]
# else
#  define CASRT_1(condition) extern      int XCONCAT3(dummy_, __LINE__, _)[(condition)?1:-1]
# endif
/* CASRT_0 gives warnings about unused typedefs:
 * - FreeBSD clang version 13.0.0: `warning: unused typedef'
 * - gcc version 12.2.0: `warning: typedef ''dummy_805_'' locally defined but not used'
 * CASRT_1 gives warnings about unused variables:
 * - gcc version 12.2.0: `warning: unused variable ''dummy_2224_'''
 */
# if     BEGIN_COMMENT_
#  define  CASRT       CASRT_0
# endif  /*END_COMMENT*/
/**********************************************************************/
#else
# if     BEGIN_COMMENT_
/*....................................................................*/
/* Might give only produce a warning for non ANSI-C.                  */
/*....................................................................*/
#  define CASRT(cond)  extern int casrt_dummy_[(cond)?1:-1]
# endif  /*END_COMMENT*/
#endif  /* b_IS_ANSI_C  */

/*....................................................................*/
/* You may use                                                        */
/* - `CASRT'  at places where a declaration is syntactically correct  */
/* - `CASRTS' at places where a statement is syntactically correct    */
/*....................................................................*/
#define CASRT(cond)                         \
  extern int casrt_dummy_x_[1];             \
  extern int casrt_dummy_x_[(cond)? 1 : 2]
/**END_OF_DEFINITION**/
#define CASRTS(cond)  do { CASRT((cond)); } while ( 0 )
/**********************************************************************/

/**********************************************************************/
/* Check consistency of defines from estruct.h:                       */
/*....................................................................*/
CASRT(0 != VARARG);                 /* VARARG needed in any case!     */
/* To complicated for Pre-ANSI-C: `CASRT((VARG && !PROTO) || !VARG)'  */
CASRT(0 == (VARG & PROTO));         /* varargs.h only with Pre-ANSI C */
/**********************************************************************/

/**********************************************************************/
/* Ways to define NOOPs:                                              */
/*....................................................................*/
#if ( 0 )
# define NOOP   do {} while ( 0 )
#else
#if ( 0 )
# define NOOP   ( 0 )
#else
#if ( 1 )
# define NOOP
#else
CRASH(NOOP undefined);
#endif
#endif
#endif
/**********************************************************************/


/**********************************************************************/
/* Save and restore errno:                                            */
/*....................................................................*/
#define BEGIN_ERRNO_ENV do {    \
    int errno_save_ = errno;    \
                                \
    {
/**END_OF_DEFINITION**/
#define END_ERRNO_ENV           \
    }                           \
    errno = errno_save_;        \
} while ( 0 )
/**END_OF_DEFINITION**/
/**********************************************************************/


/**********************************************************************/
/* Declaration of shared items:                                       */
/**********************************************************************/
/* Use                                                                */
/* - COMMON       for variables                                       */
/* - EXTERN       for functions                                       */
/**********************************************************************/
#define  COMMON       extern
#ifdef __cplusplus
# define EXTERN       extern "C"
# define REGISTER
#else
# define EXTERN       extern
# define REGISTER     register
#endif
/**********************************************************************/
#define _K_               ,     /* We need to marshall the `,'  */

#ifdef  MAIN_C_
# if defined(__cplusplus)
/* C++ Needs this because all constants have *internal linkage* by default. */
#   define CSTDEF         COMMON CONST
# else
#   define CSTDEF         CONST
# endif
# define DCLDEF
# define INIT_(x)         = x
# define NOSZ_
#else
# define CSTDEF           COMMON CONST
# define DCLDEF           COMMON
# define INIT_(x)
# define NOSZ_            DUMMYSZ /* GRRR */
#endif

#ifdef  ELANG_C_
# define TDCLDEF          NOSHARE
# define TINIT_(x)        = x
#else
# define TDCLDEF          COMMON NOSHARE
# define TINIT_(x)
#endif
/**********************************************************************/

/**********************************************************************/
#if PROTO
# define P0_()                          (void)
# define P1_(t1, x1)                                                                  \
  (t1 x1)
# define V1_(t1, x1)                                                                  \
  (t1 x1, ...)
# define P2_(t1, x1, t2, x2)                                                          \
  (t1 x1, t2 x2)
# define V2_(t1, x1, t2, x2)                                                          \
  (t1 x1, t2 x2, ...)
# define P3_(t1, x1, t2, x2, t3, x3)                                                  \
  (t1 x1, t2 x2, t3 x3)
# define V3_(t1, x1, t2, x2, t3, x3)                                                  \
  (t1 x1, t2 x2, t3 x3, ...)
# define P4_(t1, x1, t2, x2, t3, x3, t4, x4)                                          \
  (t1 x1, t2 x2, t3 x3, t4 x4)
# define V4_(t1, x1, t2, x2, t3, x3, t4, x4)                                          \
  (t1 x1, t2 x2, t3 x3, t4 x4, ...)
# define P5_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5)                                  \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5)
# define V5_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5)                                  \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, ...)
# define P6_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6)                          \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6)
# define V6_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6)                          \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, ...)
#if     BEGIN_COMMENT_
# define P7_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7)                  \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7)
# define V7_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7)                  \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7, ...)
# define P8_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8)          \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7, t8 x8)
# define V8_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8)          \
  (t1 x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7, t8 x8, ...)
# define P9_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8, t9, x9)  \
  (t, x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7, t8 x8, t9 x9)
# define V9_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8, t9, x9)  \
  (t, x1, t2 x2, t3 x3, t4 x4, t5 x5, t6 x6, t7 x7, t8 x8, t9 x9, ...)
#endif  /*END_COMMENT_*/
# define DCL(args)                      args
#else
# define P0_()                          ()
# define P1_(t1, x1)                                                                  \
  (x1)                                  t1 x1;
# define V1_  P1_
# define P2_(t1, x1, t2, x2)                                                          \
  (x1, x2)                              t1 x1; t2 x2;
# define V2_  P2_
# define P3_(t1, x1, t2, x2, t3, x3)                                                  \
  (x1, x2, x3)                          t1 x1; t2 x2; t3 x3;
# define V3_  P3_
# define P4_(t1, x1, t2, x2, t3, x3, t4, x4)                                          \
  (x1, x2, x3, x4)                      t1 x1; t2 x2; t3 x3; t4 x4;
# define V4_  P4_
# define P5_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5)                                  \
  (x1, x2, x3, x4, x5)                  t1 x1; t2 x2; t3 x3; t4 x4; t5 x5;
# define V5_  P5_
# define P6_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6)                          \
  (x1, x2, x3, x4, x5, x6)              t1 x1; t2 x2; t3 x3; t4 x4; t5 x5; t6 x6;
# define V6_  P6_
#if     BEGIN_COMMENT_
# define P7_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7)                  \
  (x1, x2, x3, x4, x5, x6, x7)          t1 x1; t2 x2; t3 x3; t4 x4; t5 x5; t6 x6; t7 x7;
# define V7_  P7_
# define P8_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8)          \
  (x1, x2, x3, x4, x5, x6, x7, x8)      t1 x1; t2 x2; t3 x3; t4 x4; t5 x5; t6 x6; t7 x7; t8 x8;
# define V8_  P8_
# define P9_(t1, x1, t2, x2, t3, x3, t4, x4, t5, x5, t6, x6, t7, x7, t8, x8, t9, x9)  \
  (x1, x2, x3, x4, x5, x6, x7, x8, x9)  t1 x1; t2 x2; t3 x3; t4 x4; t5 x5; t6 x6; t7 x7; t8 x8; t9 x9;
# define V9_  P9_
#endif  /*END_COMMENT_*/
# define DCL(args)                      ()
#endif
/**********************************************************************/


/*....................................................................*/
#if WINXP || WINNT || WINDOW_MSWIN || (MSDOS && (IC || TURBO))    \
    || GCC || VMS || b_IS_ANSI_C || ( b_IS_UNIX && !b_IS_ANCIENT_UNIX )
# include <stdlib.h>
# include <string.h>
#else
EXTERN char *getenv DCL((CONST char *));
EXTERN char *strcat DCL((char *, CONST char *));
EXTERN char *strcpy DCL((char *, CONST char *));
EXTERN int  strncmp DCL((CONST char *, CONST char *, int));
EXTERN int  strcmp  DCL((CONST char *, CONST char *));
# if     XVT == 0 || XVTDRIVER == 0
EXTERN int  strlen DCL((CONST char *));
EXTERN char *malloc DCL((int));
EXTERN VOID free DCL((char *));
EXTERN char *realloc DCL((char *block, int siz));
EXTERN int  errno;
# endif
#endif  /* WINXP || WINNT || WINDOW_MSWIN || (MSDOS && (IC || TURBO)) \
         * || GCC || VMS || b_IS_UNIX
         */
#if b_IS_UNIX
/* We need `struct stat': */
# if b_IS_ANCIENT_UNIX
#  include <sys/param.h>  /* Includes `sys/types.h' */
# else
#  include <sys/types.h>
# endif
# include <sys/stat.h>
#endif
/*....................................................................*/

/* Switch On/Off some features:                                       */
/*....................................................................*/
#define UEMACS_FEATURE_USE_STATIC_STACK (0)
#define UEMACS_FEATURE_USE_VA_COPY      (0)
#define UEMACS_FEATURE_SMART_EOW_NL     (1)
#if MICROEMACS_COMPAT
# define UEMACS_FEATURE_NEW_DISPHIGH    (0)
# define UEMACS_FEATURE_CWD_STARTUP     (1)
#else
# define UEMACS_FEATURE_NEW_DISPHIGH    (1)
# define UEMACS_FEATURE_CWD_STARTUP     (0)
#endif
/*....................................................................*/


/*....................................................................*/
/* Set defaults for settings which *could* be defined in estructc.h:  */
/*....................................................................*/
#ifdef UEMACS_TRC
#else
# ifdef TRC_ON
#  if TRC_ON
#   undef  UEMACS_TRC
#   define UEMACS_TRC   (1)
#  else
#   undef  UEMACS_TRC
#   define UEMACS_TRC   (0)
#  endif
# else
#  ifdef NDEBUG
#   undef  UEMACS_TRC
#   define UEMACS_TRC   (0)
#  else
#   undef  UEMACS_TRC
#   define UEMACS_TRC   (1)
#  endif
# endif
#endif


#if UEMACS_TRC
# undef   UEMACS_TRC
# define  UEMACS_TRC    (1)
# undef   TRC_ON
# define  TRC_ON        (1)
#else
# undef   UEMACS_TRC
# define  UEMACS_TRC    (0)
# undef   TRC_ON
# define  TRC_ON        (0)
#endif


#if LOGFLG
# undef   LOGFLG
# define  LOGFLG        (1)
# undef   MTC_ON
# define  MTC_ON        (1)
#else
# undef   LOGFLG
# define  LOGFLG        (0)
# undef   MTC_ON
# define  MTC_ON        (0)
#endif


#ifndef TRC_FILE_ENVVAR
# define TRC_FILE_ENVVAR  "UEMACS_TRC_FILE"
#endif
#ifndef REPAIR_CODE_LINE
# define REPAIR_CODE_LINE     (1)
#endif
#ifndef DFT_STATIC_STACKSIZE
# define DFT_STATIC_STACKSIZE (16)
#endif
/*....................................................................*/


/**********************************************************************/

/*======================================================================
 * Some library functions not available everywhere:
 *====================================================================*/
EXTERN VOIDP  umc_memset  DCL((VOIDP dest, int c, unsigned long n));
EXTERN VOIDP  umc_memcpy  DCL((VOIDP dest, CONST VOIDP src, unsigned long n));
EXTERN char   *umc_strchr DCL((CONST char *s, int c));
/*====================================================================*/

EXTERN FILE *uetmpfile_ DCL((int delmode));
#define uetmpfile() ( uetmpfile_(0) )
#define clntmpfls() ( uetmpfile_(1)  )

/* strcpy() possibly overlapping regions:   */
EXTERN char * PASCAL NEAR xstrcpy DCL((char *s1, CONST char *s2));

/* strncpy() possibly overlapping regions:  */
EXTERN char * PASCAL NEAR xstrncpy DCL((char *s1, CONST char *s2, int n));

/* strcat of possibly overlapping regions   */
EXTERN char * PASCAL NEAR xstrcat DCL((char *s1, CONST char *s2));

/* Like FreeBSD's strlcpy(): Equivalent semantics:
 *  n = strlcpy(dst, src, len);
 *  ---
 *  n = snprintf(dst, len, "%s", src);
 */
EXTERN int PASCAL NEAR  xstrlcpy  DCL((char * s1, CONST char * s2, int n));
#define BUFCPY(dst, src)  xstrlcpy((char *)(dst),         \
                                   (CONST char *)(src),   \
                                   SIZEOF((dst)))
/**END_OF_DEFINITION**/
/* XSTRLCCPY:
 *
 * Safe copy of character to string buffer of size n
 * Equivalent semantics:
 * l = snprintf(s1, n, "%c", c2);
 */
EXTERN int PASCAL NEAR  xstrlccpy DCL((char * s1, CONST char   c2, int n));

/* Like FreeBSD's strlcat(): Equivalent semantics:
 *  n = strlcat(dst, src, len);
 *  ---
 *  dup = strdup(dst);
 *  n = snprintf(dst, len, "%s%s", dup, src);
 *  free(dup);
 */
EXTERN int PASCAL NEAR  xstrlcat  DCL((char * s1, CONST char * s2, int n));
#define BUFCAT(dst, src)  xstrlcat((dst), (src), SIZEOF((dst)))
/* XSTRLCCAT:
 *
 * Safe append of character to string buffer of size n
 */
EXTERN int PASCAL NEAR  xstrlccat DCL((char * s1, CONST char   c2, int n));
#define BUFCCAT(dst, src) xstrlccat((dst), (src), SIZEOF((dst)))

/* SFSTRCPY:
 *  if size .GE. 0 copy src to dst using xstrlcpy(dst, src, SIZEOF(dst))
 *  else           copy src to dst using xstrcpy(dst, src) and log
 *                 a warning message.
 */
EXTERN char * PASCAL NEAR sfstrcpy_ DCL((char *dst, int dst_size,
                                         CONST char *src,
                                         CONST char *file, int line));
/* Safe string copy (if dst is an array): Do not use if dst is a char
 * array with faked length, e.g. var->txt in
 * typedef struct { ..., char txt[1] } s_T;
 * s_T *var = (s_T *)malloc(42);
 * XSTRCPY(var->txt, .);
 */
#define XSTRCPY(dst, src) sfstrcpy_((char *)(dst),            \
                                    IS_ARRAY((dst)) ?         \
                                        SIZEOF((dst)) : (-1), \
                                    (CONST char *)(src), __FILE__, __LINE__)
/**END_OF_DEFINITION**/

/* SFSTRCAT:
 *  if size .GE. 0 append src to dst using xstrlcat(dst, src, SIZEOF(dst))
 *  else           append src to dst using xstrcat(dst, src) and log a
 *                 warning message.
 */
EXTERN char * PASCAL NEAR sfstrcat_ DCL((char       *dst,
                                         int        dst_size,
                                         CONST char *src,
                                         CONST char *file,
                                         int        line));
#define XSTRCAT(dst, src) sfstrcat_((char *)(dst),            \
                                    IS_ARRAY((dst)) ?         \
                                        SIZEOF((dst)) : (-1), \
                                    (CONST char *)(src), __FILE__, __LINE__)
/**END_OF_DEFINITION**/

/* Like the C99 vsnprintf():                                            */
/* May be called with NULL == s .AND. 0 == n to get the size that would */
/* be the result of an unrestricted write.                              */
/* Returns the number of characters (not including the trailing '\0')   */
/* that would have been written if n were large enough.                 */
/*                                                                      */
/* The function implemented here *allows* overlapping buffers!          */
EXTERN int PASCAL NEAR  xvsnprintf DCL((char *s, size_t n,
                                        CONST char *fmt, va_list ap));

/* Like the C99 snprintf():                                             */
/* May be called with NULL == s .AND. 0 == n to get the size that would */
/* be the result of an unrestricted write.                              */
/* Returns the number of characters (not including the trailing '\0')   */
/* that would have been written if n were large enough.                 */
/*                                                                      */
/* The function implemented here *allows* overlapping buffers!          */
EXTERN int CDECL NEAR xsnprintf DCL((char *s, size_t n, CONST char *fmt, ...));

#if UEMACS_FEATURE_USE_VA_COPY
/* Like GNU C vasprintf:                                        */
/* Allocate (using malloc()) a string large enough to hold the  */
/* resulting string.                                            */
EXTERN int PASCAL NEAR  xvasprintf DCL((char **ret, CONST char *fmt,
                                        va_list ap));
#endif    /* UEMACS_FEATURE_USE_VA_COPY */

/* Like GNU C asprintf:                                         */
/* Allocate (using malloc()) a string large enough to hold the  */
/* resulting string.                                            */
EXTERN int CDECL NEAR xasprintf DCL((char **ret, CONST char *fmt, ...));

/* Allocate (using malloc()) a string large enough to hold the  */
/* resulting string and return this string or NULL on error.    */
EXTERN CONST char * CDECL NEAR yasprintf DCL((CONST char *fmt, ...));

#define xstrdup   copystr
#define xstrldup  copystrl

EXTERN char * PASCAL NEAR xstrtok_r DCL((char *str, CONST char *sep,
                                         char **next));

EXTERN int PASCAL NEAR  xstrcasecmp  DCL((CONST char *s1,     CONST char *s2));
EXTERN int PASCAL NEAR  xstrncasecmp DCL((CONST char *s1,     CONST char *s2, int len));
EXTERN int PASCAL NEAR  strcasestart DCL((CONST char *start,  CONST char *test));
EXTERN int PASCAL NEAR  strstart     DCL((CONST char *start,  CONST char *test));
EXTERN int PASCAL NEAR  strend       DCL((CONST char *end,    CONST char *test));

/* Concatenate character c to string str and malloc the result. */
/* Input string must either be NULL or malloced.                */
EXTERN char * PASCAL NEAR achrcat DCL((CONST char *str, CONST char c));

/* Concatenate string d to string str and malloc the result.    */
/* Input string must either be NULL or malloced.                */
EXTERN char * PASCAL NEAR astrcat DCL((CONST char *str, CONST char *s));

/* Trim string from left --- static result                      */
EXTERN CONST char * PASCAL NEAR ltrimstr DCL((CONST char *s));
/* Trim string from right --- static result                     */
EXTERN CONST char * PASCAL NEAR rtrimstr DCL((CONST char *s));

/* Base name part of input string or `""' when it is NULL       */
EXTERN CONST char * PASCAL NEAR xbasenam DCL((CONST char *s));

/* Display character in a visible form.                         */
EXTERN CONST char         *cmkvis DCL((char c));

/* Display character string in a visible form.                  */
EXTERN CONST char         *smkvis DCL((CONST char *s));

/* Display character buffer in a visible form.                  */
EXTERN CONST char         *bmkvis DCL((CONST char *s, int l));

/* Get name of a tmp not yet existing buffer --- static result  */
EXTERN CONST char         *gettmpbufnam DCL((void));


#if UEMACS_FEATURE_USE_STATIC_STACK
/*--------------------------------------------------------------------*/
/* A Stack ADT to be used for returning pointers to static variables  */
/* (e.g. char arrays) from functions: It allows (limited) indirect    */
/* recursion of such functions.                                       */
/*--------------------------------------------------------------------*/
/* Return a new stack with stacksize elements each of size len:       */
EXTERN VOIDP  NewStack(int stacksize, int len);   /* Won't fail       */
EXTERN char   *NextStackElem_(CONST VOIDP stack, CONST char *file,
                              int line);          /* Overflow: NULL   */
# define NextStackElem(x)  NextStackElem_((x), __FILE__, __LINE__)
EXTERN char   *DecStackPtr_(CONST VOIDP stack, CONST char *file,
                            int line);  /* Return previous stack
                                         * element or NULL on error.  */
# define DecStackPtr(x)    DecStackPtr_((x), __FILE__, __LINE__)
EXTERN VOID   DelStack(CONST VOIDP stack);        /* Not needed.      */
# if ( 0 )
/* Example usage: */
char *HelloFunc(int n)
{
    char          *RVAL = NULL;
#define RETURN(e) do { RVAL = (e); goto RETURN_L; } while ( 0 )

    CONST char    MSG[] = "Hello World";
    static VOIDP  s     = NULL;
    char          *msg  = NULL;
    CONST int     len   = 3 * ((SIZEOF(MSG) - 1) + 4) + 1;

    BEGIN_DO_ONCE {
        s = NewStack(3, len);
    } END_DO_ONCE;
    ASRT(NULL != (msg = NextStackElem(s)));
    if ( 1 >= n) {
        xsnprintf(msg, len, "%s_%d", MSG, 1);
    } else                {
        xsnprintf(msg, len, "%s, %s_%d", HelloFunc(n - 1), MSG, n);
    }

    RETURN(msg);

RETURN_L:
#undef RETURN
    ASRT(NULL != DecStackPtr(s));

    return RVAL;
}
# endif
/*--------------------------------------------------------------------*/
#endif  /* UEMACS_FEATURE_USE_STATIC_STACK  */


/*--------------------------------------------------------------------*/
/* Macros to return static strings in a defined uniform way:          */
/*--------------------------------------------------------------------*/
#define STATIC_STR_RET_PROLOG() CONST char  *STATIC_STR_RET_VAL_  = NULL
#define STATIC_STR_RET_RETURN(e)  do  {                               \
        STATIC_STR_RET_VAL_ = (e);                                    \
                                                                      \
        goto STATIC_STR_RET_L_;                                       \
    } while ( 0 )

#define STATIC_STR_RET_EPILOG(func, type, size)                       \
    STATIC_STR_RET_L_:  do  {                                         \
        if ( NULL == STATIC_STR_RET_VAL_ )  {                         \
            return NULL;                                              \
        } else                              {                         \
            static char STATIC_STR_RET_ARR_[(size)];                  \
            int         rc_ = 0;                                      \
                                                                      \
            ZEROMEM(STATIC_STR_RET_ARR_);                             \
                                                                      \
            rc_ = xstrlcpy(STATIC_STR_RET_ARR_, STATIC_STR_RET_VAL_,  \
                           SIZEOF(STATIC_STR_RET_ARR_));              \
            if ( SIZEOF(STATIC_STR_RET_ARR_) <= rc_ ) {               \
                TRC(("%s(): RVl truncated: SIZEOF(RVl) = %d <= rc = %d",  \
                    MKSTRING(func), SIZEOF(STATIC_STR_RET_ARR_),      \
                    rc_));                                            \
            }                                                         \
                                                                      \
            return (type)STATIC_STR_RET_ARR_;                         \
        }                                                             \
    } while ( 0 );                                                    \
    /* Keep silly compilers happy:  */                                \
    return (type)NULL

/* Usage example: */
#if ( 0 )
# define RETURN  STATIC_STR_RET_RETURN
CONST char * PASCAL NEAR  gtfun P1_(CONST char *, fname)
{
    STATIC_STR_RET_PROLOG();

    ...

    case UFXLATE:
        RETURN ( xlat(arg1, arg2, arg3) );
    }

    ...

    STATIC_STR_RET_EPILOG(gtfun, CONST char *, 2 * NSTRING);
}

#endif
/*--------------------------------------------------------------------*/

/**********************************************************************/



/**********************************************************************/
EXTERN FILE * PASCAL NEAR GetTrcFP DCL((void));

COMMON int         DebugMessage_lnno_;
COMMON CONST char *DebugMessage_fname_;
COMMON CONST char *DebugMessage_tag_;
EXTERN int CDECL NEAR DebugMessage DCL((CONST char *fmt, ...));
/*--------------------------------------------------------------------*/
#if TRC_ON
# define TRC(arg) do {                                    \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)__FILE__; \
            DebugMessage_lnno_  = __LINE__;               \
            DebugMessage_tag_   = (CONST char *)"TRC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
# define TRCK(arg, file, line)  do {                      \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)(file);   \
            DebugMessage_lnno_  = (line);                 \
            DebugMessage_tag_   = (CONST char *)"TRC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
#else
# define TRC(arg)                 NOOP
# define TRCK(arg, file, line)    NOOP
#endif
/*--------------------------------------------------------------------*/
#if MTC_ON
# define MTC(arg)  do {                                   \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)__FILE__; \
            DebugMessage_lnno_  = __LINE__;               \
            DebugMessage_tag_   = (CONST char *)"MTC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
# define MTCK(arg, file, line)  do {                      \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)(file);   \
            DebugMessage_lnno_  = (line);                 \
            DebugMessage_tag_   = (CONST char *)"MTC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
#else
# define MTC(arg)                 NOOP
# define MTCK(arg, file, line)    NOOP
#endif

#if ( RAMSIZE )
/* Heap TraCe:  */
# define HTC(arg) do {                                    \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)__FILE__; \
            DebugMessage_lnno_  = __LINE__;               \
            DebugMessage_tag_   = (CONST char *)"HTC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
# define HTCK(arg, file, line)  do {                      \
        BEGIN_ERRNO_ENV {                                 \
            DebugMessage_fname_ = (CONST char *)(file);   \
            DebugMessage_lnno_  = (line);                 \
            DebugMessage_tag_   = (CONST char *)"HTC";    \
            DebugMessage arg;                             \
        } END_ERRNO_ENV;                                  \
    } while ( 0 )
#endif
/*--------------------------------------------------------------------*/
/**********************************************************************/

/**********************************************************************/
#define STR(s)        ( ( NULL == (s) )?                                        \
                        ( (CONST char *)"@NIL@" ) : ( (CONST char *)(s) ) )
#define NELEM(A)      ( SIZEOF ( (A) )/SIZEOF ( (A)[0] ) )
#define SIZEOF(e)     ( (int)sizeof(e) )
#define STRLEN(x)     ( (int)strlen((x)) )
#define SLTLEN(x)     ( SIZEOF((x)) - 1 ) /* strlen of a string literal */
#define ZEROMEM(x)    ( umc_memset(&(x), 0, SIZEOF((x))) )
#define MAXIMUM(x, y) ( ((x) < (y))? (y) : (x) )
#define MINIMUM(x, y) ( ((x) > (y))? (y) : (x) )
#define MIN2(x, y)    ( MINIMUM((x), (y)) )
#define MAX2(x, y)    ( MAXIMUM((x), (y)) )
#if     BEGIN_COMMENT_
#define MIN3(x, y, z) ( MIN2((x), MIN2((y), (z))) )
#define MAX3(x, y, z) ( MAX2((x), MAX2((y), (z))) )
#endif  /*END_COMMENT_*/
/*--------------------------------------------------------------------*/
/* NEVER use a `char' or `signed char' as an array subscript ---      */
/* sometimes it might get a negative value.                           */
/*--------------------------------------------------------------------*/
#define CHAR2INT(c)   ( (int)(unsigned char)(c) )
/**********************************************************************/

/**********************************************************************/
#if b_IS_ANSI_C
# define  MKSTRING(t)     #t
#else
# define  MKSTRING(t)     "t"
#endif
#define MKXSTRING(t)      MKSTRING(t)
/**********************************************************************/

/**********************************************************************/
/*
 * This macro tests for pointer to something versus array of something.
 * It fails for the definition w. initialization `type *p = (type *)&p;'
 *
 * Remarks: * On some Pre-ANSI_C-Compilers (e.g. on BSD 4.1) this macro
 *            produces this *warning":
 *
 *              warning: & before array or function: ignored
 *
 *          * This macro wrongly classifies x as array:
 *
 *            char  *x  = NULL;
 *            x = (char *)&x;
 *            IS_ARRAY(x);  /o Will report TRUE which is FALSE o/
 */
#define IS_ARRAY(a) ( (char *)(&(a)) == (char *)(&((a)[0])) )
/**********************************************************************/

/**********************************************************************/
#if     BEGIN_COMMENT_
/* With DJGPP_DOS (gcc version 4.0.1) and `-O2' this leads to the warning:
 *  `dereferencing type-punned pointer will break strict aliasing rules'
 * *and* to generation of wrong code!
 */
#define FREE_DEACTIVATED_(p)  do  {   \
    char **pp__ = (char **)&(p);      \
                                      \
    if ( NULL != *pp__ )  {           \
        xfree(*pp__);                 \
        *pp__ = NULL;                 \
    }                                 \
} while ( 0 )
#endif  /*END_COMMENT_*/

#define FREE_(p)  do  {                   \
    char  *z__  = (char *)&(p);           \
    char  *p__  = NULL;                   \
    CASRT(sizeof(p) == sizeof(p__));      \
                                          \
    umc_memcpy(&p__, z__, sizeof(p__));   \
    if ( NULL != p__ )  {                 \
        xfree(p__);                       \
        p__ = NULL;                       \
        umc_memcpy(z__, &p__, sizeof(p)); \
    }                                     \
} while ( 0 )

/**********************************************************************/

/**********************************************************************/
/****************************************************************/
/* We want to define VA_COPY here. We *assume* that va_list is  */
/* either                                                       */
/* - An array type or                                           */
/* - A non void pointer type or                                 */
/* - something that can be assigned (e.g. void *, struct, ...). */
/*                                                              */
/* We must check if DESTINATION is an array, because it will be */
/* defined inside the function calling VA_COPY while the source */
/* could be given as a function argument which will be          */
/* converted to a pointer to the first argument.                */
/*                                                              */
/* The non-array case must be handled via memcpy() and not via  */
/* assignment, because otherwise the code won't compile for     */
/* array implementations of va_list.                            */
/*                                                              */
/* Why can't we just do a                                       */
/* `memcpy(&(dst), &(src), sizeof(va_list))'? Consider a this   */
/* typical use case:                                            */
/*                                                              */
/*  void print2fp12(FILE *fp1, FILE *fp2, const char *fmt,      */
/*                  va_list ap)                                 */
/*  {                                                           */
/*     va_list  aq;                                             */
/*                                                              */
/*     ZEROMEM(aq);                                             */
/*                                                              */
/*     VA_COPY(aq, ap:                                          */
/*     vfprintf(fp1, fmt, ap);                                  */
/*     vfprintf(fp2, fmt, aq);                                  */
/*  }                                                           */
/*                                                              */
/*  CASE A: IS_ARRAY(aq):                                       */
/*    - aq = ap:                                                */
/*      Compile error                                           */
/*    - memcpy(&(aq), &(ap), sizeof(va_list)):  WRONG           */
/*      Wrong access of &(ap)                                   */
/*    - memcpy(&(aq), (ap),  sizeof(va_list)):  CORRECT         */
/*    - memcpy((aq),  (ap),  sizeof(va_list)):  CORRECT         */
/*                                                              */
/*  CASE B: !IS_ARRAY(aq):                                      */
/*    - aq = ap:                                CORRECT         */
/*    - memcpy(&(aq), &(ap), sizeof(va_list)):  CORRECT         */
/*    - memcpy(&(aq), (ap),  sizeof(va_list)):  WRONG           */
/*      aq does not get the adress where ap points to           */
/*    - memcpy((aq),  (ap),  sizeof(va_list)):  WRONG           */
/*      Will overwrite at (char *)0                             */
/*                                                              */
/* Tested on many Platforms.                                    */
/****************************************************************/

#if ( MSDOS && TURBO )
/* Something like `typedef void * <spec> va_list' */
# define VA_LIST_ASSIGN_  (1)
#else
# define VA_LIST_ASSIGN_  (0)
#endif

#if ( VA_LIST_ASSIGN_ )
/* `IS_ARRAY() won't work!                        */
# define MY_VA_COPY(d, s)     (               \
      ( (d) = (s) )                           \
    )
# define MY_VA_END(x)         VOIDCAST(0)
#else /* Array or non-void pointer  */
# define MY_VA_COPY(d, s)     (                   \
    IS_ARRAY((d))?                                \
      umc_memcpy((d), (s), SIZEOF((d)))           \
        :                                         \
      umc_memcpy(&(d), &(s), SIZEOF((d)))         \
    )
# define MY_VA_END(x)         VOIDCAST(0)
#endif
#undef VA_LIST_ASSIGN_

#if ( 0 ) /* Don't use own implementation per default */
# define VA_COPY            MY_VA_COPY
# define VA_END             MY_VA_END
#else
#if ( defined(va_copy) )  /* C99, i.e.: __STDC_VERSION__ >= 199901  */
# define VA_COPY            va_copy
# define VA_END             va_end
#else
#if ( defined(__va_copy) )
# define VA_COPY            __va_copy
# define VA_END             va_end
/* VMS on non X86_64 has __STDC_VERSION__ >= 199901 but no va_copy: */
#else
#if VMS && (__DECC_VER < 70500000)
# define VA_COPY            MY_VA_COPY
# define VA_END             MY_VA_END
#else
#if ( MSDOS && TURBO )
# define VA_COPY            MY_VA_COPY
# define VA_END             MY_VA_END
#else
#if ( UEMACS_FEATURE_USE_VA_COPY )
  CRASH(CANNOT DEFINE VA_COPY);
#else
/**EMPTY**/
#endif
#endif
#endif
#endif
#endif
#endif
#if ( !UEMACS_FEATURE_USE_VA_COPY )
# undef VA_COPY
# undef VA_END
#endif
/**********************************************************************/


/**********************************************************************/
#define FSTR_   MKXSTRING(FUNC_)
/**********************************************************************/


/**********************************************************************/
/* Unsigned (long) int i to base 10, 16 or 36 strings:                */
/* - l if non-negative gives the desired zerp padded output wide      */
/*   which might truncate the result(!); negative l doesn't truncate  */
/*   the result und doesn't pad it with zeroes.                       */
/* - u if TRUE gives an uppercase result.                             */
/*--------------------------------------------------------------------*/
EXTERN CONST char * PASCAL NEAR ul2s10_memacs DCL((unsigned long int i,
                                                   int l));
EXTERN CONST char * PASCAL NEAR ul2s16_memacs DCL((unsigned long int i,
                                                   int l, int u));
EXTERN CONST char * PASCAL NEAR ul2s36_memacs DCL((unsigned long int i,
                                                   int l, int u));
#define ui2s10_memacs(i, l)     ul2s10_memacs((unsigned long int)(i), (l))
#define ui2s16_memacs(i, l, u)  ul2s16_memacs((unsigned long int)(i), (l), (u))
#define ui2s36_memacs(i, l, u)  ul2s36_memacs((unsigned long int)(i), (l), (u))

#ifdef MAIN_C_
CONST char * PASCAL NEAR  ul2s10_memacs P2_(unsigned long int, i,
                                            int, l)
{
    unsigned long int base  = C_10;

    /*******************************************************************
     * a hat n (> 0) Dezimalstellen <==> 10^(n-1) <= a < 10^n
     *                              <==> n -1 <= log_10(a) < n
     * Also n <= 1 + log_10(a).
     *
     * a hat m (> 0) Stellen im 256-er System
     *                              <==> 256^(m-1) <= a < 256^n
     *                              <==> m -1 <= log_256(a) < m
     * Ausserdem m <= SIZEOF(a), also log_256(a) < SIZEOF(a)
     *
     * Umrechnung der Logarithmen:
     *  y = log_b x <==> b^y = x
     *  ==> y*log_a(b) = log_a(x)
     *  ==> log_a(x) = log_a(b)*log_b(x)
     *
     * log_10(a) = log_10(256)*log_256(a) < log_10(256)*SIZEOF(a)
     *
     * Damit n <= 1 + 3*SIZEOF(a)
     *
     ******************************************************************/
    static CONST char tab[] = "0123456789";
    CASRT(C_10 + 1 == SIZEOF(tab));
    static char       buf[NSTRING];
    CASRT(1 + 3 * SIZEOF(i) + 1 <= SIZEOF(buf));
    int               pos   = SIZEOF(buf) - 2;
    unsigned long int rest  = 0;

    umc_memset(buf, '0', SLTLEN(buf));
    buf[SIZEOF(buf) - 1]    = '\0';

    for (;;)
    {
        rest  = i % base;
        i     = i / base;
        buf[pos--]  = tab[rest];
        if ( 0 == i )
        {
            break;
        }
    }

    if  ( l < 0 ) {
        return buf + pos + 1;
    } else        {
        l = MIN2(l, SLTLEN(buf));

        return buf + SLTLEN(buf) - l;
    }
}

CONST char * PASCAL NEAR ul2s16_memacs P3_(unsigned long int, i,
                                           int, l, int, u)
{
    unsigned long int base  = C_16;

    /*******************************************************************
     * a hat n (> 0) Hexadezimalstellen <==> 16^(n-1) <= a < 16^n
     *                                  <==> n -1 <= log_16(a) < n
     * Also n <= 1 + log_16(a).
     *
     * a hat m (> 0) Stellen im 256-er System
     *                              <==> 256^(m-1) <= a < 256^n
     *                              <==> m -1 <= log_256(a) < m
     * Ausserdem m <= SIZEOF(a), also log_256(a) < SIZEOF(a)
     *
     * Umrechnung der Logarithmen:
     *  y = log_b x <==> b^y = x
     *  ==> y*log_a(b) = log_a(x)
     *  ==> log_a(x) = log_a(b)*log_b(x)
     *
     * log_16(a) = log_16(256)*log_256(a) < log_16(256)*SIZEOF(a)
     *
     * Damit n <= 1 + 2*SIZEOF(a)
     *
     ******************************************************************/
    static CONST char tabl[]  = "0123456789abcdef";
    static CONST char tabu[]  = "0123456789ABCDEF";
    CASRT(C_16 + 1 == SIZEOF(tabl));
    CASRT(C_16 + 1 == SIZEOF(tabu));
    CONST char        *tab    = tabl;
    static char buf[NSTRING];
    CASRT(1 + 2 * SIZEOF(i) + 1 <= SIZEOF(buf));
    int               pos         = SIZEOF(buf) - 2;
    unsigned long int rest        = 0;

    umc_memset(buf, '0', SLTLEN(buf));
    buf[SIZEOF(buf) - 1]  = '\0';

    if ( u )  {
        tab = tabu;
    }

    for (;;)
    {
        rest  = i % base;
        i     = i / base;
        buf[pos--]  = tab[rest];
        if ( 0 == i )
        {
            break;
        }
    }

    if  ( l < 0 ) {
        return buf + pos + 1;
    } else        {
        l = MIN2(l, SLTLEN(buf));

        return buf + SLTLEN(buf) - l;
    }
}

CONST char * PASCAL NEAR ul2s36_memacs P3_(unsigned long int, i,
                                           int, l, int, u)
{
    unsigned long int base  = C_36;

    /*******************************************************************
     * a hat n (> 0) 36er-Stellen   <==> 36^(n-1) <= a < 36^n
     *                              <==> n -1 <= log_36(a) < n
     * Also n <= 1 + log_36(a).
     *
     * a hat m (> 0) Stellen im 256-er System
     *                              <==> 256^(m-1) <= a < 256^n
     *                              <==> m -1 <= log_256(a) < m
     * Ausserdem m <= SIZEOF(a), also log_256(a) < SIZEOF(a)
     *
     * Umrechnung der Logarithmen:
     *  y = log_b x <==> b^y = x
     *  ==> y*log_a(b) = log_a(x)
     *  ==> log_a(x) = log_a(b)*log_b(x)
     *
     * log_36(a) = log_36(256)*log_256(a) < log_36(256)*SIZEOF(a)
     * Mit log_b(x) = log_a(x)/log_a(b) wird
     * log_36(256) = log_2(256)/log_2(36) = 8/log_2(36) < 8/5 < 2
     *
     * Damit n <= 1 + 2*SIZEOF(a)
     *
     ******************************************************************/
    static CONST char tabl[]  = "0123456789abcdefghijklmnopqrstuvwxyz";
    static CONST char tabu[]  = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    CASRT(C_36 + 1 == SIZEOF(tabu));
    CASRT(C_36 + 1 == SIZEOF(tabl));
    CONST char        *tab    = tabl;
    static char buf[NSTRING];
    CASRT(1 + 2 * SIZEOF(i) + 1 <= SIZEOF(buf));
    int               pos     = SIZEOF(buf) - 2;
    unsigned long int rest    = 0;

    umc_memset(buf, '0', SLTLEN(buf));
    buf[SIZEOF(buf) - 1]  = '\0';

    if ( u )  {
        tab = tabu;
    }

    for (;;)
    {
        rest  = i % base;
        i     = i / base;
        buf[pos--]  = tab[rest];
        if ( 0 == i )
        {
            break;
        }
    }

    if  ( l < 0 ) {
        return buf + pos + 1;
    } else        {
        l = MIN2(l, SLTLEN(buf));

        return buf + SLTLEN(buf) - l;
    }
}
#endif
/* Non negative int to string:  */
#if     BEGIN_COMMENT_
#define nni2s10_(i)     ( ui2s10_memacs((unsigned int)(i), (-1)) )
#define nni2s16_(i)     ( ui2s16_memacs((unsigned int)(i), (-1), 0) )
#define nni2S16_(i)     ( ui2s16_memacs((unsigned int)(i), (-1), 1) )
#define nni2s36_(i)     ( ui2s36_memacs((unsigned int)(i), (-1), 0) )
#endif  /*END_COMMENT_*/

/**********************************************************************/
#define trcs_(s)      VOIDCAST( GetTrcFP()? fputs((s), GetTrcFP()) : 0 )
#define trci_(i)      trcs_(ui2s10_memacs((unsigned int)(i), (-1)))
EXTERN VOID PASCAL NEAR ASRT_WriteStr_  DCL((CONST char *s));
#define asrs_(s)      ASRT_WriteStr_((s))
#define asri_(i)      asrs_(ui2s10_memacs((unsigned int)(i), (-1)))
#ifdef MAIN_C_
VOID PASCAL NEAR  ASRT_WriteStr_ P1_(CONST char *, s)
{
    if ( stderr != GetTrcFP() ) { /* Avoid Duplicates ... */
        trcs_(s);
    }
    VOIDCAST fputs(s, stderr);
# if ( 0 )
    VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );
    VOIDCAST fflush(NULL);
# else
    VOIDCAST fflush(NULL);
# endif
}
#endif
/**********************************************************************/

/**********************************************************************/
/*
 * All the ASRT* REPAIR* macros below evaluate their expression (`e')
 * argument exactly *once*. So a use like
 * `ASRT(NULL != (fp = fopen("FileName", "rw")));' is correct!
 */
/**********************************************************************/
EXTERN int PASCAL NEAR  ASRT_Catch DCL((CONST char *file, int line,
                                        CONST char *cond));
#ifdef MAIN_C_
int PASCAL NEAR ASRT_Catch P3_(CONST char *, file, int, line,
                               CONST char *, cond)
{
    int errno_sv_ = errno;

    /*
     * We will use fputs instead of fprintf, because fprintf
     * might use malloc(), but we want to use ASRT to exit
     * when malloc() fails
     */
    asrs_("File: "); asrs_(file); asrs_(", Line: ");
    asri_(line); asrs_("\n");
    asrs_("\tAssertion `"); asrs_(cond); asrs_("' failed!\n");
    asrs_("OS ERRNO: "); asri_(errno_sv_); asrs_("\n");
    asrs_("--- abort ...\n");
    abort();

    return 0;
}
#endif

EXTERN int PASCAL NEAR  ASRTM_Catch DCL((CONST char *file,
                                         int line,
                                         CONST char *cond,
                                         CONST char *msg));
#ifdef MAIN_C_
int PASCAL NEAR ASRTM_Catch  P4_(CONST char *, file, int, line,
                                 CONST char *, cond, CONST char *, msg)
{
    int errno_sv_ = errno;

    asrs_("File: "); asrs_(file); asrs_(", Line: ");
    asri_(line); asrs_("\n");
    if ( msg && *msg )  {
        asrs_("\t"); asrs_(msg); asrs_("\n");
    }
    if ( cond && *cond )  {
        asrs_("\tAssertion `"); asrs_(cond); asrs_("' failed!\n");
    }
    asrs_("OS ERRNO: "); asri_(errno_sv_); asrs_("\n");
    asrs_("--- abort ...\n");
    abort();

    return 0;
}
#endif

#define PANIC(msg)  ( ASRTM_Catch(__FILE__, __LINE__, NULL, (msg)) )


/*
 * We MKSTRING() in the following macros to be able to use the same code
 * for ANSI and pre-ANSI C-compilers. Unfortunately for ANSI-C compilers
 * this results in an usually unwanted macro expansion of e.
 */

#define ASRT(e) do {                                                    \
        if ( !(e) )                                                     \
        {                                                               \
            VOIDCAST                                                    \
            ASRT_Catch (__FILE__, __LINE__, MKSTRING(e));               \
        }                                                               \
    } while (0)

#define ASRTM(e, m) do {                                                \
        if ( !(e) )                                                     \
        {                                                               \
            VOIDCAST                                                    \
            ASRTM_Catch (__FILE__, __LINE__, MKSTRING(e), m);           \
        }                                                               \
    } while (0)

#define ASRTK(e, file, line) do {                                       \
        if ( !(e) )                                                     \
        {                                                               \
            VOIDCAST                                                    \
            ASRT_Catch (file, line, MKSTRING(e));                       \
        }                                                               \
    } while (0)

#if     BEGIN_COMMENT_
#define ASRTMK(e, m, file, line) do {                                   \
        if ( !(e) )                                                     \
        {                                                               \
            VOIDCAST                                                    \
            ASRTM_Catch (file, line, MKSTRING(e), m);                   \
        }                                                               \
    } while (0)
#endif  /*END_COMMENT_*/

#if     BEGIN_COMMENT_
#define ASRT_TRC(e, a) do {                                             \
        if ( !(e) )                                                     \
        {                                                               \
            TRCK(a, __FILE__, __LINE__);                                \
            VOIDCAST                                                    \
            ASRT_Catch (__FILE__, __LINE__, MKSTRING(e));               \
        }                                                               \
    } while (0)
#endif  /*END_COMMENT_*/

#define ASRTK_TRC(e, a, file, line) do {                                \
        if ( !(e) )                                                     \
        {                                                               \
            TRCK(a, file, line);                                        \
            VOIDCAST                                                    \
            ASRT_Catch (file, line, MKSTRING(e));                       \
        }                                                               \
    } while (0)

/**********************************************************************/
#define IMPOSSIBLE  ( 0 )
/**********************************************************************/

/**********************************************************************/
/*
 * We will use fputs instead of fprintf, because fprintf
 * might use malloc(), but we want to use REPAIR to exit
 * when malloc() fails
 */
#define REPAIR(e, r) do {                                               \
        if ( !(e) )                                                     \
        {                                                               \
            int errno_sv_ = errno;                                      \
                                                                        \
            trcs_("File: "); trcs_(__FILE__); trcs_(", Line: ");        \
            trci_(__LINE__); trcs_("\n");                               \
            trcs_("\tAssertion `");                                     \
                trcs_(MKSTRING(e)); trcs_("' failed!\n");               \
            trcs_("OS ERRNO: "); trci_(errno_sv_); trcs_("\n");         \
            trcs_("--- REPAIRING ...\n");                               \
            trcs_("    `"); trcs_(MKSTRING(r)); trcs_("'\n");           \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
            do { r ; } while ( 0 );                                     \
            trcs_("--- ... DONE\n");                                    \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
        }                                                               \
    } while (0)

#if     BEGIN_COMMENT_
#define REPAIRM(e, m, r) do {                                           \
        if ( !(e) )                                                     \
        {                                                               \
            int errno_sv_ = errno;                                      \
                                                                        \
            trcs_("File: "); trcs_(__FILE__); trcs_(", Line: ");        \
            trci_(__LINE__); trcs_("\n");                               \
            trcs_("\t"); trcs_((m)); trcs_("\n");                       \
            trcs_("\tAssertion `"); trcs_(MKSTRING(e));                 \
                trcs_("' failed!\n");                                   \
            trcs_("OS ERRNO: "); trci_(errno_sv_); trcs_("\n");         \
            trcs_("--- REPAIRING ...\n");                               \
            trcs_("    `"); trcs(MKSTRING(r)); trcs_("'\n");            \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
            do { r ; } while ( 0 );                                     \
            trcs_("--- ... DONE\n");                                    \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
        }                                                               \
    } while (0)

#define REPAIRK(e, r, file, line) do {                                  \
        if ( !(e) )                                                     \
        {                                                               \
            int errno_sv_ = errno;                                      \
                                                                        \
            trcs_("File: "); trcs_((file)); trcs_(", Line: ");          \
            trci_((line)); trcs_("\n");                                 \
            trcs_("\tAssertion `"); trcs_(MKSTRING(e));                 \
                 trcs_("' failed!\n");                                  \
            trcs_("OS ERRNO: "); trci_(errno_sv_); trcs_("\n");         \
            trcs_("--- REPAIRING ...\n");                               \
            trcs_("    `"); trcs(MKSTRING(r)); trcs_("'\n");            \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
            do { r ; } while ( 0 );                                     \
            trcs_("--- ... DONE\n");                                    \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
        }                                                               \
    } while (0)

#define REPAIRMK(e, m, r, file, line) do {                              \
        if ( !(e) )                                                     \
        {                                                               \
            int errno_sv_ = errno;                                      \
                                                                        \
            trcs_("File: "); trcs_((file)); trcs_(", Line: ");          \
            trci_((line)); trcs_("\n");                                 \
            trcs_("\t"); trcs_((m)); trcs_("\n");                       \
            trcs_("\tAssertion `"); trcs_(MKSTRING(e));                 \
                 trcs_("' failed!\n");                                  \
            trcs_("OS ERRNO: "); trci_(errno_sv_); trcs_("\n");         \
            trcs_("--- REPAIRING ...\n");                               \
            trcs_("    `"); trcs(MKSTRING(r)); trcs_("'\n");            \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
            do { r ; } while ( 0 );                                     \
            trcs_("--- ... DONE\n");                                    \
            VOIDCAST( GetTrcFP()? fflush(GetTrcFP()) : 0 );             \
        }                                                               \
    } while (0)
#endif  /*END_COMMENT_*/
/**********************************************************************/

/**********************************************************************/
/* Do something only *once*:  */
#define BEGIN_DO_ONCE do {        \
    static int  FirstCall_  = 1;  \
                                  \
    if ( FirstCall_ ) {           \
        FirstCall_  = 0;          \
        {
/**END_OF_DEFINITION**/
#define   END_DO_ONCE }           \
    }                             \
} while ( 0 )
/* Example (Yes, additional braces are not necessary):  */
#if ( 0 )
BEGIN_DO_ONCE {
  action0;
  action1;
} END_DO_ONCE;
#endif
/**********************************************************************/

/**********************************************************************/
#define C2I(c)  ( (int)(unsigned char)(c) )
/* REMARK: Using integer promotion another (cryptic) way to achive    */
/*         this would be: C2I(c) := ( (c) & 255 ).                    */
/**********************************************************************/


/**********************************************************************/
/* Bound checks when accessing buffer buf via index i or pointer cp:  */
/* --- Arguments are evaluated multiple times ---                     */
/*--------------------------------------------------------------------*/
/* Assert that n items may be written at the indicated address:       */
#define BNDCHK_IDXN(i, buf, n)  ( 0        <= (int)(i) &&             \
                                  (int)(i) <= SIZEOF((buf)) - (int)(n) )
#define BNDCHK_PTRN(cp, buf, n) ( (buf)    <= (cp) &&                 \
                                  (cp)     <= (buf) + SIZEOF((buf))   \
                                              - (int)(n) )
/*--------------------------------------------------------------------*/
/* Assert that *one* item may be written at the indicated address:    */
#define BNDCHK_IDX(i, buf)  ( 0 <= (int)(i) && (int)(i)               \
                              < SIZEOF((buf)) )
#define BNDCHK_PTR(cp, buf) ( (buf) <= (cp) && (cp)                   \
                              < (buf) + SIZEOF((buf)) )
/**********************************************************************/


/**********************************************************************/
/* Compile time asserts of certain system properties                  */
/**********************************************************************/

/*--------------------------------------------------------------------*/
/* We want to assure these charcacter constants can always be         */
/* processed as unsigned characters.                                  */
/*--------------------------------------------------------------------*/
CASRT(0 <= 'a');
CASRT(0 <= 'b');
CASRT(0 <= 'c');
CASRT(0 <= 'd');
CASRT(0 <= 'e');
CASRT(0 <= 'f');
CASRT(0 <= 'g');
CASRT(0 <= 'h');
CASRT(0 <= 'i');
CASRT(0 <= 'j');
CASRT(0 <= 'k');
CASRT(0 <= 'l');
CASRT(0 <= 'm');
CASRT(0 <= 'n');
CASRT(0 <= 'o');
CASRT(0 <= 'p');
CASRT(0 <= 'q');
CASRT(0 <= 'r');
CASRT(0 <= 's');
CASRT(0 <= 't');
CASRT(0 <= 'u');
CASRT(0 <= 'v');
CASRT(0 <= 'w');
CASRT(0 <= 'x');
CASRT(0 <= 'y');
CASRT(0 <= 'z');

CASRT(0 <= 'A');
CASRT(0 <= 'B');
CASRT(0 <= 'C');
CASRT(0 <= 'D');
CASRT(0 <= 'E');
CASRT(0 <= 'F');
CASRT(0 <= 'G');
CASRT(0 <= 'H');
CASRT(0 <= 'I');
CASRT(0 <= 'J');
CASRT(0 <= 'K');
CASRT(0 <= 'L');
CASRT(0 <= 'M');
CASRT(0 <= 'N');
CASRT(0 <= 'O');
CASRT(0 <= 'P');
CASRT(0 <= 'Q');
CASRT(0 <= 'R');
CASRT(0 <= 'S');
CASRT(0 <= 'T');
CASRT(0 <= 'U');
CASRT(0 <= 'V');
CASRT(0 <= 'W');
CASRT(0 <= 'X');
CASRT(0 <= 'Y');
CASRT(0 <= 'Z');

CASRT(0 <= '0');
CASRT(0 <= '1');
CASRT(0 <= '2');
CASRT(0 <= '3');
CASRT(0 <= '4');
CASRT(0 <= '5');
CASRT(0 <= '6');
CASRT(0 <= '7');
CASRT(0 <= '8');
CASRT(0 <= '9');

CASRT(0 <= '!');
CASRT(0 <= '@');
CASRT(0 <= '#');
CASRT(0 <= '$');
CASRT(0 <= '%');
CASRT(0 <= '^');
CASRT(0 <= '&');
CASRT(0 <= '*');
CASRT(0 <= '(');
CASRT(0 <= ')');
CASRT(0 <= '_');
CASRT(0 <= '-');
CASRT(0 <= '+');
CASRT(0 <= '=');
CASRT(0 <= '[');
CASRT(0 <= ']');
CASRT(0 <= '{');
CASRT(0 <= '}');
CASRT(0 <= '\\');
CASRT(0 <= '|');
CASRT(0 <= ';');
CASRT(0 <= ':');
CASRT(0 <= '\'');
CASRT(0 <= '"');
CASRT(0 <= ',');
CASRT(0 <= '.');
CASRT(0 <= '<');
CASRT(0 <= '>');
CASRT(0 <= '/');
CASRT(0 <= '?');
CASRT(0 <= '`');
CASRT(0 <= '~');
/*--------------------------------------------------------------------*/

/*--------------------------------------------------------------------*/
typedef unsigned char      byte_t;
typedef unsigned short int ushort_t;
typedef unsigned       int uint_t;
typedef unsigned long  int ulong_t;
typedef          long  int long_t;

/* - K&R-1978 does *not* require this, but it's example platforms
 *   respect these restrictions.
 * - K&R-1989 require these restrictions.
 */
CASRT(C_1              == sizeof(byte_t));
CASRT(C_2              <= sizeof(ushort_t));
CASRT(sizeof(ushort_t) <= sizeof(uint_t));
CASRT(sizeof(uint_t)   <= sizeof(ulong_t));
CASRT(C_4              <= sizeof(ulong_t));
/* This is needed e.g. by ernd(): */
CASRT(C_4              <= sizeof(long_t));
/*--------------------------------------------------------------------*/

/*--------------------------------------------------------------------*/
#define BITS_IN_BYTE  (C_8)
/* LHS: 2^BITS_IN_BYTE - 1,
 * RHS: 1..1, i.e. a sequence of BITS_IN_BYTE ones
 */
CASRT( (((uint_t)1 << BITS_IN_BYTE) - 1) == ((byte_t)(~(uint_t)0)) );
/*--------------------------------------------------------------------*/
/**********************************************************************/


/**********************************************************************/
/* Get minimum sizeof(ulong_t) at preprocessing(!) time:              */
/**********************************************************************/
#if b_IS_ANSI_C
# define MIN_ULONG_MAX  4294967295UL            /* 32-Bit max ulong_t */
# include <limits.h>                            /* ANSI-C has it!     */
# if  MIN_ULONG_MAX < ULONG_MAX         /* Conclusion: 64-Bit System  */
#  define HAS_64_BIT_ULONG
#  define MIN_ULONG_SIZE    C_8
# else
# if  MIN_ULONG_MAX == ULONG_MAX
#  define HAS_32_BIT_ULONG
#  define MIN_ULONG_SIZE    C_4
# else
#  CRASH();                                 /* K&R-1989: Impossible!  */
# endif
# endif
#else                       /* Pre-ANSI-C: We assume a 32-Bit system: */
# define  HAS_32_BIT_ULONG
# define MIN_ULONG_SIZE     C_4
#endif
CASRT(MIN_ULONG_SIZE <= sizeof(ulong_t)); /* e.g. not a 48-Bit System */
/**********************************************************************/



/**********************************************************************/
/* ===== Common Constants, Data Types and Function Declarations ===== */
/**********************************************************************/

#define NVSIZE  16              /* max #chars in a var name           */
#define MAXSYM  32              /* max # chars in symbol to expand    */
#define MINFLEN 3               /* min # chars to match &func         */


/**********************************************************************/
/* colors respresented as parameters to WORDs and Screen positions */

#define CLRVAL  unsigned int

/* formal parameters to procedures are stored as a linked list of argument names
 * using the following simple structure:
 */

typedef struct PARG {
    struct PARG *next;          /* ptr to next linked argument */
    char name[NVSIZE+1];        /* name of the argument */
} PARG;

/* UNDO definitions and types */

typedef int OPTYPE;     /* type of operation being recorded/played back */

#define OP_CMND         1       /* beginning of command */
#define OP_DELC         2       /* delete a single character */
#define OP_INSC         3       /* insert a single character */
#define OP_DSTR         4       /* delete a string of characters */
#define OP_ISTR         5       /* insert a string of characters */
#define OP_REPC         6       /* replace a character */
#define OP_CPOS         7       /* set the cursor position */

/* object to be undone! */

typedef union OBJECT {
    char obj_char;              /* a character */
    char obj_string[1];         /* many characters */
    char *obj_sptr;             /* a ptr to a character */
} OBJECT;

typedef struct UNDO_OBJ {
    struct UNDO_OBJ *next;      /* ptr to next undo object */
    OPTYPE type;                /* type of operation */
    long line_num;              /* line offset from buffer beginning */
    int offset;                 /* offset into that line */
    long count;                 /* repetitions? */
    OBJECT undo_obj;            /* object to be undone */
} UNDO_OBJ;


/***********************************************************************
 *
 *  SCREEN ---> SCREEN ---> ... --->  SCREEN ---> NULL
 *   |  |
 *   |  +-----------------+
 *   |                    | cur. window
 *   | first window       V
 *   +---> WINDOW ---> WINDOW ---> ... ---> WINDOW ---> NULL
 *                      | | |
 *                      | | |
 *                      | | +--> BUFFER ---> ... ---> BUFFER ---> NULL
 *      +-------------- + |          |
 *      |         +-------+          | b_linep /o dummy buttom line o/
 *      |         |                  |
 *      | mark    | dot              |
 *      V         V                  V
 *    LINE ---> LINE ---> .... ---> LINE ---> LINE ---> LINE
 *     ^                                                  |
 *     |                                                  |
 *     |                                                  V
 *    LINE <--- LINE <--- LINE <--- LINE <--- LINE <--- LINE
 *
 *
 *  - Dot and mark are stored in the WINDOW structure
 *  - The buffer's b_linep points to a dummy buttom line.
 * - The list of buffers is global
 *
 **********************************************************************/


/*
 * All text is kept in circularly linked lists of "LINE" structures. These begin
 * at the header line (which is the blank line beyond the end of the buffer).
 * This line is pointed to by the "BUFFER". Each line contains a the number of
 * bytes in the line (the "used" size), the size of the text array, and the
 * text. /o The end of line is not stored as a byte; it's implied. o/
 * The routine lalloc() allocates one addtional character which is set to '\0'
 * by the room() routine.
 */

typedef struct  LINE {
    struct  LINE *l_fp;                 /* Link to the next line        */
    struct  LINE *l_bp;                 /* Link to the previous line    */
    int     l_size_;                    /* Allocated size               */
    int     l_used_;                    /* Used size                    */
    char    l_text_[1];                 /* A bunch of characters.       */
}       LINE;

#define lforw(lp)       ( (lp)->l_fp )
#define lback(lp)       ( (lp)->l_bp )

EXTERN char PASCAL NEAR lputc_ DCL((LINE *lp, int n, char c,
                                    CONST char *fnam, int lno));
#define lputc(lp, n, c) ( lputc_((lp), (n), (c), __FILE__, __LINE__) )

EXTERN unsigned char PASCAL NEAR  lgetc_ DCL((LINE *lp, int n,
                                              CONST char *fnam, int lno));
#define lgetc(lp, n)    ( lgetc_((lp), (n), __FILE__, __LINE__) )

EXTERN char * PASCAL NEAR lgetcp_ DCL((LINE *lp, int n,
                                       CONST char *fnam, int lno));
#define lgetcp(lp, n)   ( lgetcp_((lp), (n), __FILE__, __LINE__) )
#define ltext(lp)       ( lgetcp(lp, 0) )

EXTERN int PASCAL NEAR  get_lused_ DCL((LINE *lp,
                                        CONST char *fnam, int lno));
#define get_lused(lp)   ( get_lused_((lp), __FILE__, __LINE__) )

EXTERN int PASCAL NEAR  set_lused_ DCL((LINE *lp, int used,
                                        CONST char *fnam, int lno));
#define set_lused(lp, used) ( set_lused_((lp), (used), __FILE__, __LINE__) )

EXTERN int PASCAL NEAR  get_lsize_ DCL((LINE *lp,
                                        CONST char *fnam, int lno));
#define get_lsize(lp)   ( get_lsize_((lp), __FILE__, __LINE__) )


/*
 * There is a window structure allocated for every active display window. The
 * windows are kept in a big list, in top to bottom screen order, with the
 * listhead at "wheadp". Each window contains its own values of dot and mark.
 * The flag field contains some bits that are set by commands to guide
 * redisplay. Although this is a bit of a compromise in terms of decoupling, the
 * full blown redisplay is just too expensive to run for every input character.
 */

typedef struct  EWINDOW {
    struct  EWINDOW *w_wndp;            /* Next window                  */
    struct  BUFFER  *w_bufp;            /* Buffer displayed in window   */
    struct  LINE    *w_linep;           /* Top line in the window       */
    struct  LINE    *w_dotp;            /* Line containing "."          */
    int             w_doto_;            /* Byte offset for "."          */
    struct  LINE    *w_markp[NMARKS];   /* Line containing "mark"       */
    int             w_marko[NMARKS];    /* Byte offset for "mark"       */
    char            w_toprow;           /* Origin 0 top row of window   */
    char            w_ntrows;           /* # of rows of text in window  */
    char            w_force;            /* If NZ, forcing row.          */
    char            w_flag;             /* Flags.                       */
#if COLOR
    char            w_fcolor;           /* current forground color      */
    char            w_bcolor;           /* current background color     */
#endif
    int             w_fcol;             /* first column displayed       */
#if UEMACS_FEATURE_SMART_EOW_NL         /* EOW: End Of Window           */
    int             w_linsert_at_eow;   /* Last linsert() was at EOW    */
                    /* This flag gets set at every call to linsert().
                     * It is evaluated and reset to FALSE at every call
                     * to lnewline(). */
#endif
}       EWINDOW;
/**********************************************************************/
EXTERN int PASCAL NEAR  get_w_doto_ DCL((EWINDOW *wp,
                                         CONST char *fnam, int lno));
#define get_w_doto(wp)        ( get_w_doto_((wp), __FILE__, __LINE__) )
EXTERN int PASCAL NEAR  set_w_doto_ DCL((EWINDOW *wp, int doto,
                                         CONST char *fnam, int lno));
#define set_w_doto(wp, doto)  ( set_w_doto_((wp), (doto), __FILE__, __LINE__) )

/*--------------------------------------------------------------------*/
/* These macros query the position of point in the window *wp:        */
/*--------------------------------------------------------------------*/
#define PointAtBlankLn(wp)  ( get_lused((wp)->w_dotp) == 0 )
#define PointAtBOL(wp)      ( get_w_doto((wp)) == 0 )
#define PointAtEOL(wp)      ( get_w_doto((wp)) == get_lused((wp)->w_dotp) )
#define PointAtFirstLn(wp)  ( lback((wp)->w_dotp) == curbp->b_linep )
#define PointAtLastLn(wp)   ( lforw((wp)->w_dotp) == curbp->b_linep )
/* This is the "Header Line", a blank line at the end of the buffer:  */
#define PointAtFinalLn(wp)  ( (wp)->w_dotp == curbp->b_linep )
#define PointAtBOB(wp)      ( PointAtFirstLn((wp)) && PointAtBOL((wp)) )
#if ( 0 ) /* Final Line must have PointAtEOL()  */
# define PointAtEOB(wp)     ( PointAtFinalLn((wp)) && PointAtEOL((wp)) )
#else
#if ( 0 ) /* TODO: Remove Assert (i.e. 0 --> 1) after Testing Phase */
# define PointAtEOB(wp)     ( PointAtFinalLn((wp)) )
#else
# define PointAtEOB(wp)     (                                                   \
                              ( PointAtFinalLn((wp)) )                          \
                                  &&                                            \
                              (                                                 \
                                PointAtEOL((wp))                                \
                                  ||                                            \
                                PANIC("PointAtFinalLn() but not PointAtEOL()")  \
                              )                                                 \
                            )
#endif
#endif
/*--------------------------------------------------------------------*/
/**********************************************************************/

#define WFFORCE 0x01                    /* Window needs forced reframe  */
#define WFMOVE  0x02                    /* Movement from line to line   */
#define WFEDIT  0x04                    /* Editing within a line        */
#define WFHARD  0x08                    /* Better to a full display     */
#define WFMODE  0x10                    /* Update mode line.            */
#define WFCOLR  0x20                    /* Needs a color change         */


/*
 * This structure holds the information about each line appearing on the video
 * display. The redisplay module uses an array of virtual display lines. On
 * systems that do not have direct access to display memory, there is also an
 * array of physical display lines used to minimize video updating. In most
 * cases, these two arrays are unique. If WINDOW_MSWIN is 1, there is a pair of
 * such arrays in each SCREEN_T structure.
 */

typedef struct  VIDEO {
    int v_flag;                         /* Flags */
#if COLOR
    int v_fcolor;                       /* current forground color */
    int v_bcolor;                       /* current background color */
    int v_rfcolor;                      /* requested forground color */
    int v_rbcolor;                      /* requested background color */
#endif
    int v_left;                         /* left edge of reverse video */
    int v_right;                        /* right right of reverse video */
#if INSDEL && MEMMAP == 0
    int v_rline;                        /* requested screen line # */
#endif
    char v_text[1];                     /* Screen data. */
}       VIDEO;

#define VFNEW   0x0001                  /* contents not meaningful yet  */
#define VFCHG   0x0002                  /* Changed flag                 */
#define VFEXT   0x0004                  /* extended (beyond column 80)  */
#define VFCOL   0x0008                  /* color change requested       */


/*
 * This structure holds the information about each separate "screen" within
 * the current editing session.  On a character based system, these screens
 * overlay each other, and can individually be brought to front. On a
 * windowing system like MicroSoft Windows 3.0, OS/2, the Macintosh, Intuition,
 * Sunview or X-windows, each screen is represented in an OS window. The
 * terminolgy is wrong in emacs.....
 *
 *      EMACS           The outside World screen          window window
 *          pane
 */

typedef struct SCREEN_T {
    struct SCREEN_T *s_next_screen;     /* link to next screen in list */
    EWINDOW *s_first_window;            /* head of linked list of windows */
    EWINDOW *s_cur_window;              /* current window in this screen */
    char *s_screen_name;                /* name of the current window */
    short s_roworg;                     /* row origin of stored screen */
    short s_colorg;                     /* column origin of stored screen */
    short s_nrow;                       /* row width of stored screen */
    short s_ncol;                       /* column origin of stored screen */
#if WINDOW_MSWIN
    VIDEO **s_virtual;                  /* virtual screen contents */
    VIDEO **s_physical;                 /* physical screen contents */
    HWND s_drvhandle;                   /* handle for the "term" driver */
#endif
} SCREEN_T;


/*
 * Text is kept in buffers. A buffer header, described below, exists for every
 * buffer in the system. The buffers are kept in a big list, so that commands
 * that search for a buffer by name can find the buffer header. There is a safe
 * store for the dot and mark in the header, but this is only valid if the
 * buffer is not being displayed (that is, if "b_nwnd" is 0). The text for the
 * buffer is kept in a circularly linked list of lines, with a pointer to the
 * header line in "b_linep".  Buffers may be "Inactive" which means the files
 * associated with them have not been read in yet.  These get read in at "use
 * buffer" time. Some buffers are really procedures and have a little extra
 * information stored with them.
 */

typedef struct  BUFFER {
    struct  BUFFER  *b_bufp;            /* Link to next BUFFER          */
    struct  LINE    *b_dotp;            /* Link to "." LINE structure   */
    int              b_doto_;           /* Offset of "." in above LINE  */
    struct  LINE    *b_markp[NMARKS];   /* The same as the above two,   */
    int              b_marko[NMARKS];   /* but for the "mark"           */
    int              b_fcol;            /* first col to display         */
    struct  LINE    *b_linep;           /* Link to the header LINE      */
    struct  LINE    *b_topline;         /* Link to narrowed top text    */
    struct  LINE    *b_botline;         /* Link to narrowed bottom text */
    char            b_active;           /* window activated flag        */
    char            b_nwnd;             /* Count of windows on buffer   */
    char            b_exec;             /* how many active executions   */
    char            b_flag;             /* Flags                        */
    int             b_mode;             /* editor mode of this buffer   */
    char            b_fname[NFILEN];    /* File name                    */
    char            b_bname[NBUFN];     /* Buffer name                  */
#if CRYPT
    char            b_key[NPAT];        /* current encrypted key        */
#endif
    int             b_numargs;          /* number of arguments to procedure */
    PARG            *b_args;            /* ptr to the first argument    */
    UNDO_OBJ        *undo_head;         /* head of undo stack for buffer */
    long            undo_count;         /* # of undo operations stacked */
    long            last_access;        /* time of last access          */
}       BUFFER;


/*
 * This data structure is used internally to store texts e.g.
 * macro definitions.
 */
typedef struct TEXT {
    struct TEXT *prev;
    struct TEXT *next;
    char        *line;
}       TEXT;

EXTERN TEXT * newTEXT     DCL((void));        /* Constructor      */
EXTERN TEXT * cpyTEXT     DCL((BUFFER *bp));  /* Copy Constructor */
EXTERN VOID   delTEXT     DCL((TEXT *text));  /* Destructor       */
EXTERN VOID   appendTEXT  DCL((TEXT *text, CONST char *line, int l));
EXTERN int    removeTEXT  DCL((TEXT *text));
EXTERN long   getlnoTEXT  DCL((TEXT *text, TEXT *curln));

/*======================================================================
 *
 * The text is stored in a double linked circular list with an empty
 * start (and end) node:
 *
 *                            ------------
 *                            |  Start   |
 *                            |..........|
 *         ------------------>|  line x--|-----------> NULL
 *         |       -----------|--prev-x  |<--------------------------
 *         |       |          |  next x--|-----------               |
 *         |       |          ------------          |               |
 *         |       |                                |               |
 *         |       |                                |               |
 *         |       V                                V               |
 *         |  -----------                      ------------         |
 *         |  |  line x--|--> "Ab"             |  line x--|--> "Cd" |
 *         |  |  prev x--|-------------------->|  prev x--|----------
 *         ---|--next x  |<--------------------|--next x  |
 *            ------------                     ------------
 *
 *====================================================================*/

/**********************************************************************/
EXTERN int PASCAL NEAR  get_b_doto_ DCL((BUFFER *bp,
                                         CONST char *fnam, int lno));
#define get_b_doto(bp)        ( get_b_doto_((bp), __FILE__, __LINE__) )
EXTERN int PASCAL NEAR  set_b_doto_ DCL((BUFFER *bp, int doto,
                                         CONST char *fnam, int lno));
#define set_b_doto(bp, doto)  ( set_b_doto_((bp), (doto), __FILE__, __LINE__) )
/**********************************************************************/

#define BFINVS  0x01                    /* Internal invisable buffer    */
#define BFCHG   0x02                    /* Changed since last write     */
#define BFTRUNC 0x04                    /* buffer was truncated when read */
#define BFNAROW 0x08                    /* buffer has been narrowed     */

#define NOTPROC -1                      /* buffer is not a procedure */

/*      mode flags      */
#define NUMMODES        11              /* # of defined modes           */

#define MDWRAP  0x0001                  /* word wrap                    */
#define MDCMOD  0x0002                  /* C indentation and fence match*/
#define MDSPELL 0x0004                  /* spell error parsing          */
#define MDEXACT 0x0008                  /* Exact matching for searches  */
#define MDVIEW  0x0010                  /* read-only buffer             */
#define MDOVER  0x0020                  /* overwrite mode               */
#define MDMAGIC 0x0040                  /* regular expresions in search */
#define MDCRYPT 0x0080                  /* encrytion mode active        */
#define MDASAVE 0x0100                  /* auto-save mode               */
#define MDREPL  0x0200                  /* replace mode                 */
#define MDABBR  0x0400                  /* abbreviation expansion mode  */


/*
 * The starting position of a region, and the size of the region in characters,
 * is kept in a region structure.  Used by the region commands.
 */
typedef struct  {
    struct  LINE *r_linep;              /* Origin LINE address.         */
    int     r_offset;                   /* Origin LINE offset.          */
    long    r_size;                     /* Length in characters.        */
}       REGION;

/*      This structure is used to hold a user variables name and its current
 * value. These are used for both the global and the local symbol tables.
 */

typedef struct UVAR {
    char u_name[NVSIZE + 1];                   /* name of user variable */
    char *u_value;                             /* value (string)        */
} UVAR;

#define VT_NONE         0       /* don't declare it if not found */
#define VT_LOCAL        1       /* local to the current procedure */
#define VT_GLOBAL       2       /* global to all procedures */


/*
 * A UTABLE is a user variable table.... containing some header information
 * and an array of user variable names and definitions. They are held together
 * in a linked list, the last member of the list being the global user variable
 * table.
 */

typedef struct UTABLE {
    struct UTABLE *next;        /* ptr to next user variable table */
    int size;                   /* max number of variables in table */
    BUFFER *bufp;               /* ptr to buffer holding procedure assosiated
                                 * with this symbol table. */
    UVAR uv[1];                 /* list of variable names/definitions in this
                                 * variable table */
} UTABLE;


/*
 * The editor communicates with the display using a high level
 * interface. A "TERM" structure holds useful variables, and indirect
 * pointers to routines that do useful operations. The low level get
 * and put routines are here too.
 *
 * This lets a terminal, in addition to having non standard commands,
 * have funny get and put character code too. The calls might get
 * changed to "termp->t_field" style in the future, to make it possible
 * to run more than one terminal type.
 */
typedef struct  {
    short t_mrow;           /* max number of rows allowable */
    short t_nrow;           /* current number of rows used  */
    short t_mcol;           /* max Number of columns.       */
    short t_ncol;           /* current Number of columns.   */
    short t_roworg;         /* origin row (normally zero)   */
    short t_colorg;         /* origin column (normally zero)*/
    short t_margin;         /* min margin for extended lines*/
    short t_scrsiz;         /* size of scroll region "      */
    int t_pause;            /* # times thru update to pause */
    int (PASCAL NEAR *t_open)
        DCL((void));        /* Open terminal at the start.  */
    int (PASCAL NEAR *t_close)
        DCL((void));        /* Close terminal at end.       */
    int (PASCAL NEAR *t_kopen)
        DCL((void));        /* Open keyboard                */
    int (PASCAL NEAR *t_kclose)
        DCL((void));        /* Close keyboard               */
    int (PASCAL NEAR *t_getchar)
        DCL((void));        /* Get character from keyboard. */
    int (PASCAL NEAR *t_putchar)
        DCL((int));         /* Put character to display.    */
    int (PASCAL NEAR *t_flush)
        DCL((void));        /* Flush output buffers.        */
    int (PASCAL NEAR *t_move)
        DCL((int, int));    /* Move the cursor, origin 0. */
    int (PASCAL NEAR *t_eeol)
        DCL((void));        /* Erase to end of line.        */
    int (PASCAL NEAR *t_eeop)
        DCL((void));        /* Erase to end of page.        */
    int (PASCAL NEAR *t_clrdesk)
        DCL((void));        /* Clear the page totally       */
    int (PASCAL NEAR *t_beep)
        DCL((void));        /* Beep.                        */
    int (PASCAL NEAR *t_rev)
        DCL((int));         /* set reverse video state      */
    int (PASCAL NEAR *t_rez)
        DCL((char *));      /* change screen resolution     */
#if COLOR
    int (PASCAL NEAR *t_setfor)
        DCL((int));         /* set forground color          */
    int (PASCAL NEAR *t_setback)
        DCL((int));         /* set background color         */
#endif
#if INSDEL
    int (PASCAL NEAR *t_insline)
        DCL((int));         /* insert a screen line         */
    int (PASCAL NEAR *t_delline)
        DCL((int));         /* delete a screen line         */
#endif
#if WINDOW_MSWIN
    int (PASCAL NEAR *t_sleep)
        DCL((int));         /* go to sleep for a while      */
    int (PASCAL NEAR *t_newscr)
        DCL((SCREEN_T *));  /* create new screen display    */
    int (PASCAL NEAR *t_delscr)
        DCL((SCREEN_T *));  /* destroy screen display       */
    int (PASCAL NEAR *t_selscr)
        DCL((SCREEN_T *));  /* select screen display        */
    int (PASCAL NEAR *t_sizscr)
        DCL((SCREEN_T *));  /* resize screen display        */
    int (PASCAL NEAR *t_topscr)
        DCL((SCREEN_T *));  /* bring screen to top          */
#endif
}       TERM;


/*
 * TEMPORARY macros for terminal I/O  (to be placed in a machine dependant
 * place later)
 */

#define TTopen          (*term.t_open)
#define TTclose         (*term.t_close)
#define TTkopen         (*term.t_kopen)
#define TTkclose        (*term.t_kclose)
#define TTgetc          (*term.t_getchar)
#define TTputc          (*term.t_putchar)
#define TTflush         (*term.t_flush)
#define TTmove          (*term.t_move)
#define TTeeol          (*term.t_eeol)
#define TTeeop          (*term.t_eeop)
#define TTclrdesk       (*term.t_clrdesk)
#define TTbeep          (*term.t_beep)
#define TTrev           (*term.t_rev)
#define TTrez           (*term.t_rez)
#if COLOR
# define TTforg          (*term.t_setfor)
# define TTbacg          (*term.t_setback)
#endif


/*
 * Structure for the table of current key bindings
 */

ETYPE EPOINTER {
    int (PASCAL NEAR *fp) DCL((int, int));  /* C routine to invoke */
    BUFFER *buf;                            /* buffer to execute */
};

typedef struct  {
    short k_code;               /* Key code                     */
    short k_type;               /* binding type (C function or EMACS buffer) */
    ETYPE EPOINTER k_ptr;       /* ptr to thing to execute */
}       KEYTAB;

/*      structure for the name binding table            */

typedef struct {
    CONST char  *n_name;                                /* name of function key */
    int         (PASCAL NEAR *n_func) DCL((int, int));  /* function name is bound to */
}       NBIND;


/*
 * The editor holds deleted text chunks in the KILL buffer. The kill buffer is
 * logically a stream of ascii characters, however due to its unpredicatable
 * size, it gets implemented as a linked list of chunks. (The d_ prefix is for
 * "deleted" text, as k_ was taken up by the keycode structure)
 */

typedef struct KILL {
    struct KILL *d_next;       /* link to next chunk, NULL if last */
    char d_chunk[KBLOCK];       /* deleted text */
} KILL;


/*
 * When emacs's command interpetor needs to get a variable's name, rather
 * than  it's value, it is passed back as a VDESC variable description
 * structure. The v_num field is a index into the appropriate variable
 * table.
 */

typedef struct VDESC {
    int v_type;         /* type of variable */
    int v_num;          /* ordinal pointer to variable in list */
    UTABLE *v_ut;       /* ptr to appropriate user table if user var */
} VDESC;


/*
 * The !WHILE directive in the execution language needs to stack references
 * to pending whiles. These are stored linked to each currently open procedure
 * via a linked list of the following structure
 */

typedef struct WHBLOCK {
    TEXT *w_begin;              /* ptr to !while statement */
    TEXT *w_end;                /* ptr to the !endwhile statement*/
    int w_type;                 /* block type */
    struct WHBLOCK *w_next;     /* next while */
} WHBLOCK;

#define BTWHILE         1
#define BTBREAK         2


/*
 * SWORDs are syntactical words to highlight in a different foreground
 * color. WORDSETs are named lists of these WORDs.
 */

typedef struct SWORD {
    struct SWORD *wd_next;      /* ptr to the next word in the list */
    char *wd_text;              /* the actual word */
    CLRVAL wd_color;            /* color to display in */
    int wd_symflag;             /* TRUE  = symbol overiding word boundries FALSE
                                 * = word w/ space/symbol delimiters */
} SWORD;

typedef struct WORDSET {
    struct WORDSET *next;
    int tmp;
} WORDSET;


/*
 * Abbreviations are short symbols that expand to longer strings when typed
 * into a buffer with no intervening whitespace or commands. This structure
 * grows dynamically as needed.
 */

typedef struct ABBREV {
    struct ABBREV *ab_next;             /* pointer to the next abbreviation */
    char ab_sym[MAXSYM + 1];            /* name to expand */
    char ab_exp[1];                     /* string to expand to */
} ABBREV;


/* Search definitions... */


/*
 * HICHAR - 1 is the largest character we will deal with. BMAPSIZE represents
 * the number of bytes in the bitmap.
 */

#define HICHAR          256
#define BMAPSIZE        HICHAR >> 3


/*
 * Jump table structures.
 */

typedef struct {
    int jump;
    int patlen;
    int delta[HICHAR];
    char patrn[NPAT];
} DELTA;


#if MAGIC
/*
 * Defines for the metacharacters in the regular expression search routines.
 *  MCNIL and GROUP are used in both search and replace metachar-arrays.
 */
# define MCNIL           0      /* Like the '\0' for strings.*/
# define JMPTABLE        1
# define LITSTRING       2      /* Literal string.*/
# define LITCHAR         3      /* Literal character.*/
# define ANY             4      /* Any character but the <NL>.*/
# define CCL             5
# define NCCL            6
# define BOL             7
# define EOL             8
# define BOWRD           9
# define EOWRD           10
# define GRPBEG          11     /* Signal start of group.*/
# define GRPEND          12     /* Signal end of group.*/
# define GROUP           13     /* String of group match.*/
# define DITTO           14     /* Replacement with match string.*/

# define CLOSURE         0x0100 /* An or-able value for a closure modifier.*/
# define CLOSURE_1       0x0200 /* An or-able value for a closure modifier.*/
# define ZEROONE         0x0400 /* An or-able value for a closure modifier.*/

# define ALLCLOS         (CLOSURE | CLOSURE_1 | ZEROONE)
# define MASKCLO         (~ALLCLOS)

# define MC_ANY          '.'    /* 'Any' character (except newline).*/
# define MC_CCL          '['    /* Character class.*/
# define MC_NCCL         '^'    /* Negate character class.*/
# define MC_RCCL         '-'    /* Range in character class.*/
# define MC_ECCL         ']'    /* End of character class.*/
# define MC_BOL          '^'    /* Beginning of line.*/
# define MC_EOL          '$'    /* End of line.*/
# define MC_CLOSURE      '*'    /* Closure - zero to many characters match.*/
# define MC_CLOSURE_1    '+'    /* Closure - one to many characters match.*/
# define MC_ZEROONE      '?'    /* Closure - zero to one characters match.*/
# define MC_DITTO        '&'    /* Use matched string in replacement.*/
# define MC_GRPBEG       '('    /* Start of group (begun with a backslash).*/
# define MC_GRPEND       ')'    /* End of group (begun with a backslash).*/
# define MC_BOWRD        '<'    /* Beginning of word (begun with a backslash).*/
# define MC_EOWRD        '>'    /* End of word (begun with a backslash).*/
# define MC_ESC          '\\'   /* Escape - suppress meta-meaning.*/

# define MAXGROUPS       10             /* 1 + maximum # of r. e. groups. */
# define BIT(n)          ( 1 << (n) )   /* An integer with one bit set.*/


/*
 * Typedefs that define the bitmap type for searching (EBITMAP), the
 * meta-character structure for MAGIC mode searching (MC), and the
 * meta-character structure for MAGIC mode replacment (RMC).
 */

typedef char    *EBITMAP;

typedef struct {
    short int mc_type;
    union {
        int lchar;
        int group_no;
        char    *lstring;
        DELTA   *jmptable;
        EBITMAP cclmap;
    } u;
} MC;

typedef struct {
    short int mc_type;
    union {
        int group_no;
        char    *rstr;
    } u;
} RMC;
#endif


/**********************************************************************/
/*===== Directive definitions ========================================*/

#define DIF             0
#define DELSE           1
#define DENDIF          2
#define DGOTO           3
#define DRETURN         4
#define DENDM           5
#define DWHILE          6
#define DENDWHILE       7
#define DBREAK          8
#define DFORCE          9
#define DNOOP_         10   /* This one is to test new possibilities  */

#define NUMDIRS        11
/**********************************************************************/


/**********************************************************************/
/***    global function prototypes                                  ***/
/**********************************************************************/

/* MicroEmacs named function type:  */
typedef int PASCAL NEAR           (*ue_fnc_T) DCL((int, int));

/* MicroEmacs table value fetch function type:  */
typedef CONST char * PASCAL NEAR  (*ue_tvfetch_T)DCL((int));

/* Filter function used by TfmRegion():
 * Output string must be created by malloc(). */
typedef char * PASCAL NEAR        (*filter_func_T) DCL((CONST char *rstart,
                                                        CONST char *rtext,
                                                        VOIDP argp));

#if WINDOW_MSWIN
EXTERN char * PASCAL            fullpathname DCL((char *PathName, int Nbuf));
EXTERN int PASCAL NEAR          vtinitscr DCL((SCREEN_T *sp, int nrow, int ncol));
EXTERN int PASCAL NEAR          vtsizescr DCL((SCREEN_T *sp, int nrow, int ncol));
EXTERN int PASCAL               cutregion DCL((int f, int n));
EXTERN int PASCAL               clipregion DCL((int f, int n));
EXTERN int PASCAL               insertclip DCL((int f, int n));
EXTERN int PASCAL               helpengine DCL((int f, int n));
EXTERN int PASCAL               minimizescreen DCL((int f, int n));
EXTERN int PASCAL               maximizescreen DCL((int f, int n));
EXTERN int PASCAL               restorescreen DCL((int f, int n));
EXTERN int PASCAL               tilescreens DCL((int f, int n));
EXTERN int PASCAL               cascadescreens DCL((int f, int n));
EXTERN int PASCAL               bindtomenu DCL((int f, int n));
EXTERN int PASCAL               macrotomenu DCL((int f, int n));
EXTERN int PASCAL               unbindmenu DCL((int f, int n));
EXTERN int PASCAL               execmenu DCL((int f, int n));
EXTERN int PASCAL               longop DCL((int f));
EXTERN int PASCAL               filenamedlg DCL((char *prompt, char *buf, int nbuf, int fullpath));
EXTERN int PASCAL NEAR          vtfreescr DCL((SCREEN_T *sp));
EXTERN VOID PASCAL NEAR         unlist_screen DCL((SCREEN_T *sp));
EXTERN int PASCAL               mlhistory DCL((void));
EXTERN int PASCAL               updscrollbars DCL((SCREEN_T *sp, char w_flag));
EXTERN VOID PASCAL NEAR         vtscreen DCL((SCREEN_T *sp));
#endif

#if CALLED
EXTERN int                      emacs DCL((int argc, char *argv[]));
#endif

#if HANDLE_WINCH
EXTERN VOID                     winch_changed DCL((int));
EXTERN VOID                     winch_new_size DCL((void));
EXTERN VOID                     winch_vtresize DCL((int rows, int cols));
#endif

#if DEBUG_SEARCH
EXTERN int PASCAL NEAR          mc_list DCL((int f, int n));
EXTERN int PASCAL NEAR          rmc_list DCL((int f, int n));
EXTERN VOID PASCAL NEAR         mctype_cat DCL((char pline[], int mc_type));
#endif

EXTERN VOID                     undo_insert_ DCL((OPTYPE op_type, long count, OBJECT op_erand, BUFFER *bp));
#define                         undo_insert(op_type, count, op_erand) \
                                    undo_insert_((op_type), (count), (op_erand), curbp)
/**END_OF_DEFINITION**/
EXTERN int                      undo_op DCL((void));
EXTERN VOID                     undo_dump DCL((void));
EXTERN VOID                     undo_zot DCL((BUFFER *bp));
EXTERN int PASCAL NEAR          undo DCL((int f, int n));
EXTERN int PASCAL NEAR          undo_delete DCL((int f, int n));
EXTERN int PASCAL NEAR          undo_list DCL((int f, int n));
EXTERN int PASCAL NEAR          ab_insert DCL((char *sym, CONST char *expansion));
EXTERN char * PASCAL NEAR       ab_lookup DCL((CONST char *sym));
EXTERN char * PASCAL NEAR       ab_taillookup DCL((CONST char *sym));
EXTERN int PASCAL NEAR          ab_delete DCL((CONST char *sym));
EXTERN int PASCAL NEAR          ab_clean DCL((void));
EXTERN BUFFER * PASCAL NEAR     bfind DCL((CONST char *bname, int cflag, int bflag));
EXTERN int PASCAL NEAR          subst_lines DCL((LINE *lp_new, LINE *lp_old));
EXTERN int PASCAL NEAR          unlink_line DCL((LINE *lp));
EXTERN BUFFER * PASCAL NEAR     getcbuf DCL((CONST char *prompt, CONST char *defval, int createflag));
EXTERN BUFFER * PASCAL NEAR     getdefb DCL((void));
EXTERN BUFFER * PASCAL NEAR     getoldb DCL((void));
EXTERN SCREEN_T * PASCAL NEAR   init_screen DCL((CONST char *, BUFFER *));
EXTERN SCREEN_T * PASCAL NEAR   lkp_screen DCL((CONST char *scr_name));
EXTERN SCREEN_T * PASCAL NEAR   index_screen DCL((int scr_num));
EXTERN int PASCAL NEAR          screen_index DCL((SCREEN_T *sp));
EXTERN int PASCAL NEAR          insert_screen DCL((SCREEN_T *sp));
EXTERN int PASCAL NEAR          select_screen DCL((SCREEN_T *sp, int announce));
EXTERN VOID PASCAL NEAR         free_screen DCL((SCREEN_T *sp));
EXTERN ulong_t PASCAL NEAR      mix_dword DCL((ulong_t x));
EXTERN char * PASCAL NEAR       xmalloc_ DCL((int size, CONST char *file, int line));
#define xmalloc(size)           xmalloc_((size), __FILE__, __LINE__)
EXTERN VOID PASCAL NEAR         xfree_ DCL((char *p, CONST char *file, int line));
#define xfree(p)                xfree_((char *)(p), __FILE__, __LINE__)
EXTERN char * PASCAL NEAR       xrealloc_ DCL((char *q, int size, CONST char *file, int line));
#define xrealloc(q, size)       xrealloc_((char *)(q), (size), __FILE__, __LINE__)
EXTERN char *                   dolock DCL((CONST char *fname));
EXTERN char * PASCAL NEAR       bytecopy DCL((char *dst, CONST char *src, int maxlen));
EXTERN char * PASCAL NEAR       getecnam DCL((int c, char *seq, int seqsiz));
EXTERN CONST char *             ectostr DCL((int ec));
EXTERN char * PASCAL NEAR       copystr_  DCL((CONST char *,      CONST char *, int));
EXTERN char * PASCAL NEAR       copystrl_ DCL((CONST char *, int, CONST char *, int));
#define copystr(s)              copystr_((s),       __FILE__, __LINE__)
#define copystrl(s, l)          copystrl_((s), (l), __FILE__, __LINE__)
EXTERN CONST char * PASCAL NEAR envval DCL((int i));
EXTERN CONST char * PASCAL NEAR fixnull DCL((CONST char *s));
EXTERN CONST char * PASCAL NEAR flookx DCL((CONST char *fname, int hflag, int cflag, int pflag, int tflag));
#define flook(fn, hflag, cflag) flookx((fn), (hflag), (cflag), TRUE, TRUE)
EXTERN CONST char * PASCAL NEAR funval DCL((int i));
EXTERN char * PASCAL NEAR       getctext DCL((char *rline));
EXTERN char * PASCAL NEAR       getffile DCL((char *fspec));
EXTERN CONST char * PASCAL NEAR getfname DCL((KEYTAB *key));
EXTERN char * PASCAL NEAR       getkill DCL((void));
EXTERN char * PASCAL NEAR       getnfile DCL((void));
EXTERN CONST char * PASCAL NEAR getreg DCL((char *value));
EXTERN CONST char * PASCAL NEAR getval DCL((CONST char *token));
EXTERN CONST char * PASCAL NEAR getwlist DCL((char *buf));
EXTERN CONST char * PASCAL NEAR gtenv DCL((CONST char *vname));
EXTERN CONST char * PASCAL NEAR gtfun DCL((CONST char *fname));
EXTERN CONST char * PASCAL NEAR gtusr DCL((CONST char *vname));
EXTERN char * PASCAL NEAR       int_asc DCL((int i));
EXTERN char * PASCAL NEAR       long_asc DCL((long num));
EXTERN CONST char * PASCAL NEAR ltos DCL((int val));
EXTERN CONST char * PASCAL NEAR makename DCL((char *bname, CONST char *fname));
EXTERN char * PASCAL NEAR       mklower DCL((char *str));
EXTERN char * PASCAL NEAR       mkupper DCL((char *str));
EXTERN CONST char * PASCAL NEAR namval DCL((int index));
EXTERN char * PASCAL NEAR       timeset DCL((void));
EXTERN char * PASCAL NEAR       token DCL((char *src, char *tok, int size));
EXTERN CONST char * PASCAL NEAR transbind DCL((CONST char *skey));
EXTERN char * PASCAL NEAR       trimstr DCL((char *s));
EXTERN char * PASCAL NEAR       xlat DCL((char *source, char *lookup, char *trans));
EXTERN char *                   undolock DCL((CONST char *fname));
EXTERN char * PASCAL NEAR       regtostr DCL((char *buf, REGION *region));
EXTERN int PASCAL NEAR          lowerc DCL((char ch));
EXTERN int PASCAL NEAR          cycle_ring DCL((int f, int n));
EXTERN int PASCAL NEAR          upperc DCL((char ch));
EXTERN ue_fnc_T                 fncmatch DCL((CONST char *fname));
EXTERN CONST char * PASCAL NEAR getbufname DCL((CONST char *prompt));
EXTERN CONST char * PASCAL NEAR getcmdname DCL((CONST char *prompt));
EXTERN CONST char * PASCAL NEAR getfilname DCL((CONST char *prompt));
EXTERN CONST char * PASCAL NEAR getfncname DCL((CONST char *prompt));
EXTERN CONST char * PASCAL NEAR getprcname DCL((CONST char *prompt));
EXTERN int PASCAL NEAR          asc_int DCL((CONST char *st));
EXTERN VOID                     dspram DCL((void));
EXTERN VOID                     lckerror DCL((char *errstr));
EXTERN int                      xlock DCL((CONST char *fname));
EXTERN int                      lockchk DCL((CONST char *fname));
EXTERN int                      lockrel DCL((void));
EXTERN int PASCAL NEAR          absv DCL((int x));
EXTERN int PASCAL NEAR          add_abbrev DCL((int f, int n));
EXTERN int PASCAL NEAR          del_abbrev DCL((int f, int n));
EXTERN int PASCAL NEAR          kill_abbrevs DCL((int f, int n));
EXTERN int PASCAL NEAR          ins_abbrevs DCL((int f, int n));
EXTERN int PASCAL NEAR          def_abbrevs DCL((int f, int n));
EXTERN int PASCAL NEAR          addline DCL((BUFFER *bp, CONST char *text));
# if MAGIC
EXTERN int PASCAL NEAR          amatch DCL((MC *mcptr, int direct, LINE **pcwline,
                                            int *pcwoff));
# endif
EXTERN int PASCAL NEAR          backhunt DCL((int f, int n));
EXTERN int PASCAL NEAR          backsearch DCL((int f, int n));
# if MAGIC
EXTERN int PASCAL NEAR          biteq DCL((int bc, EBITMAP cclmap));
# endif
EXTERN int PASCAL NEAR          bktoshell DCL((int f, int n));
EXTERN int PASCAL NEAR          boundry DCL((LINE *curline, int curoff, int dir));
# if MAGIC
EXTERN int PASCAL NEAR          cclmake DCL((char **ppatptr, MC *mcptr));
# endif
#if MSDOS
# if MOUSE
EXTERN int PASCAL NEAR          checkmouse DCL((void));
# endif
#endif
EXTERN int PASCAL NEAR          checknext DCL((int chr, int dir));
EXTERN int PASCAL NEAR          clear_ring DCL((int f, int n));
EXTERN int PASCAL NEAR          delins DCL((int dlength, char *instr, int use_rmc));
EXTERN int PASCAL NEAR          desfunc DCL((int f, int n));
EXTERN int PASCAL NEAR          dispvar DCL((int f, int n));
EXTERN int PASCAL NEAR          echochar DCL((unsigned char c));
EXTERN int PASCAL NEAR          echostring DCL((CONST char *, int, int));
EXTERN int PASCAL NEAR          eq DCL((unsigned char bc, unsigned char pc));
EXTERN long_t PASCAL NEAR       ernd DCL((void));
EXTERN int PASCAL NEAR          execkey_ DCL((KEYTAB *key, int f, int n, BUFFER *bp));
#define                         execkey(key, f, n)                    \
                                    execkey_((key), (f), (n), curbp)
/**END_OF_DEFINITION**/
#if VMS
EXTERN void PASCAL NEAR         expandargs DCL((int *pargc, char ***pargv));
#endif
#if ( MSDOS || OS2 )
# if ( !HP150 )
EXTERN int PASCAL NEAR          extcode DCL((unsigned c));
# endif
#endif
EXTERN int PASCAL NEAR          fbound DCL((DELTA *tbl,
                                            int   jump,
                                            LINE  **pcurline,
                                            int   *pcuroff,
                                            int   dir));
EXTERN int PASCAL NEAR          fexist DCL((CONST char *fname));
EXTERN int PASCAL NEAR          findcol DCL((LINE *lp, int pos));
EXTERN int PASCAL NEAR          fisearch DCL((int f, int n));
#if FLABEL
EXTERN int PASCAL NEAR          fnclabel DCL((int f, int n));
#endif
EXTERN int PASCAL NEAR          forwhunt DCL((int f, int n));
EXTERN int PASCAL NEAR          forwsearch DCL((int f, int n));
EXTERN int PASCAL NEAR          getcwnum DCL((void));
EXTERN int PASCAL NEAR          getgoal DCL((LINE *dlp));
EXTERN int PASCAL NEAR          getstring DCL((unsigned char *buf, int nbuf, int eolchar));
EXTERN int PASCAL NEAR          gettwnum DCL((void));
EXTERN int PASCAL NEAR          gettyp DCL((CONST char *token));
EXTERN int PASCAL NEAR          getkey DCL((void));
EXTERN int PASCAL NEAR          getwpos DCL((void));
EXTERN int PASCAL NEAR          get_char DCL((void));
EXTERN int PASCAL NEAR          global_var DCL((int f, int n));
#if USE_NOBLOCK_READ
EXTERN unsigned char PASCAL NEAR  grabnowait DCL((void));
#define grabnowait_TIMEOUT  ( 0xFF )
#endif  /*USE_NOBLOCK_READ*/
EXTERN unsigned char PASCAL NEAR  grabwait DCL((void));
#if DBCS
EXTERN int PASCAL NEAR          is2byte DCL((char *sp, char *cp));
#endif
EXTERN int PASCAL NEAR          is_letter DCL((char ch));
EXTERN int PASCAL NEAR          is_lower DCL((char ch));
EXTERN int PASCAL NEAR          is_num DCL((char *st));
EXTERN int PASCAL NEAR          isearch DCL((int dir));
EXTERN int PASCAL NEAR          is_upper DCL((char ch));
EXTERN int PASCAL NEAR          kinsert DCL((int back, char c));
EXTERN int PASCAL NEAR          ldelnewline DCL((void));
EXTERN int PASCAL NEAR          linstr DCL((CONST char *instr));
EXTERN int PASCAL NEAR          liteq DCL((LINE **curline,
                                           int  *curpos,
                                           int  direct,
                                           char *lstring));
# if MAGIC
EXTERN int PASCAL NEAR          litmake DCL((char **ppatptr, MC *mcptr));
# endif
EXTERN int PASCAL NEAR          lnewline DCL((void));
EXTERN int PASCAL NEAR          local_var DCL((int f, int n));
EXTERN int PASCAL NEAR          lkp_color DCL((char *sp));
EXTERN int PASCAL NEAR          lover DCL((char *ostr));
# if MAGIC
EXTERN int PASCAL NEAR          mceq DCL((unsigned char bc, MC *mt));
# endif
#if MSDOS
EXTERN VOID PASCAL NEAR         maxlines DCL((int lines));
#endif
# if MAGIC
EXTERN int PASCAL NEAR          mcscanner_ofs DCL((MC   *mcpatrn,
                                                   int  direct,
                                                   int  beg_or_end,
                                                   int  repeats,
                                                   int  offset));
#  define mcscanner(mcpatrn, direct, beg_or_end, repeats)   \
              mcscanner_ofs((mcpatrn),                      \
                            (direct),                       \
                            (beg_or_end),                   \
                            (repeats), 0)
/**END_OF_DEFINITION**/
# endif
EXTERN int PASCAL NEAR          mcstr DCL((void));
EXTERN int PASCAL NEAR          mlprompt DCL((CONST char *, CONST char *, int));
EXTERN int PASCAL NEAR          movelocalpoint DCL((int n, int *pcuroff, LINE **pcurline));
EXTERN int PASCAL NEAR          nextch DCL((LINE **pcurline, int *pcuroff, int dir));
EXTERN int PASCAL NEAR          pop DCL((BUFFER *popbuffer));
EXTERN int PASCAL NEAR          qreplace DCL((int f, int n));
EXTERN int PASCAL NEAR          readpattern DCL((CONST char *prompt, char apat[], int srch));
#if WINDOW_TEXT
EXTERN VOID PASCAL NEAR         rdw_screen DCL((SCREEN_T *sp));
#endif
EXTERN int PASCAL NEAR          reglines DCL((void));
EXTERN int PASCAL NEAR          rename_screen DCL((int f, int n));
EXTERN int PASCAL NEAR          replaces DCL((int kind, int f, int n));
EXTERN int PASCAL NEAR          risearch DCL((int f, int n));
EXTERN int PASCAL NEAR          rmcstr DCL((void));
EXTERN int PASCAL NEAR          savematch DCL((void));
EXTERN int PASCAL NEAR          scanmore DCL((int dir));
#if MAGIC == 0
EXTERN int PASCAL NEAR          scanner DCL((int direct, int beg_or_end, int repeats));
#endif
EXTERN int PASCAL NEAR          setlower DCL((char *ch, char *val));
EXTERN int PASCAL NEAR          setupper DCL((char *ch, char *val));
EXTERN int PASCAL NEAR          setvar DCL((int f, int n));
EXTERN int PASCAL NEAR          sindex DCL((CONST char *source, CONST char *pattern));
EXTERN int PASCAL NEAR          sreplace DCL((int f, int n));
EXTERN int PASCAL NEAR          stol DCL((CONST char *val));
#if DBCS
EXTERN int PASCAL NEAR          stopback DCL((void));
EXTERN int PASCAL NEAR          stopforw DCL((void));
#endif
EXTERN int PASCAL NEAR          svar DCL((VDESC *var, CONST char *value));
EXTERN int PASCAL NEAR          tgetc DCL((void));
EXTERN int PASCAL NEAR          uneat DCL((void));
EXTERN VOID PASCAL NEAR unlist_screen DCL((SCREEN_T *sp));
EXTERN int PASCAL NEAR          upscreen DCL((int f, int n));
EXTERN int PASCAL NEAR          vtinit DCL((void));
EXTERN int PASCAL NEAR          yank DCL((int f, int n));
EXTERN int PASCAL NEAR          yank_pop DCL((int f, int n));
EXTERN int PASCAL NEAR          z000_dsp_args DCL((int f, int n));
EXTERN int                      set_key DCL((KEYTAB *key, CONST char *name));
EXTERN CONST char * PASCAL NEAR gtspathnam DCL((int index));
EXTERN int                      xunlock DCL((char *fname));
EXTERN KEYTAB *                 getbind DCL((int c));
EXTERN LINE * PASCAL NEAR       lalloc DCL((int used));
EXTERN LINE * PASCAL NEAR       mouseline DCL((EWINDOW *wp, int row));
EXTERN long PASCAL NEAR         getlinenum DCL((BUFFER *bp, LINE *sline));
EXTERN LINE *                   getlineBUFFER DCL((BUFFER *bp, long lno));
EXTERN int PASCAL NEAR          addkey DCL((unsigned char * seq, int fn));
EXTERN int PASCAL NEAR          addkeymap DCL((int f, int n));
EXTERN int PASCAL NEAR          adjustmode DCL((int kind, int global));
EXTERN int PASCAL NEAR          anycb DCL((void));
EXTERN int PASCAL NEAR          apro DCL((int f, int n));
EXTERN int PASCAL NEAR          backchar DCL((int f, int n));
EXTERN int PASCAL NEAR          backdel DCL((int f, int n));
EXTERN int PASCAL NEAR          backline DCL((int f, int n));
EXTERN int PASCAL NEAR          backpage DCL((int f, int n));
EXTERN int PASCAL NEAR          backword DCL((int f, int n));
EXTERN int PASCAL NEAR          bclear DCL((BUFFER *bp));
EXTERN int PASCAL NEAR          binary DCL((CONST char    *key,
                                            ue_tvfetch_T  f,
                                            int           tlength,
                                            int           klength));
EXTERN int PASCAL NEAR          bindtokey DCL((int f, int n));
EXTERN int PASCAL NEAR          buildlist DCL((int type, CONST char *mstring));
EXTERN int PASCAL NEAR          capword DCL((int f, int n));
EXTERN int PASCAL NEAR          cex DCL((int f, int n));
EXTERN int PASCAL NEAR          cinsert DCL((void));
EXTERN int PASCAL NEAR          clean DCL((void));
EXTERN int PASCAL NEAR          clrmes DCL((int f, int n));
EXTERN int PASCAL NEAR          copyregion DCL((int f, int n));
EXTERN int PASCAL NEAR          ctlxe DCL((int f, int n));
EXTERN int PASCAL NEAR          ctlxlp DCL((int f, int n));
EXTERN int PASCAL NEAR          ctlxrp DCL((int f, int n));
EXTERN int PASCAL NEAR          ctoec DCL((int c));
EXTERN int PASCAL NEAR          ctrlg DCL((int f, int n));
EXTERN int PASCAL NEAR          cycle_screens DCL((int f, int n));
EXTERN VOID PASCAL NEAR         dcline DCL((int argc, char *argv[], int firstflag));
EXTERN int PASCAL NEAR          deblank DCL((int f, int n));
EXTERN int PASCAL NEAR          delbword DCL((int f, int n));
EXTERN int PASCAL NEAR          delete_screen DCL((int f, int n));
EXTERN int PASCAL NEAR          delfword DCL((int f, int n));
EXTERN int PASCAL NEAR          delgmode DCL((int f, int n));
EXTERN int PASCAL NEAR          delmode DCL((int f, int n));
EXTERN int PASCAL NEAR          delwind DCL((int f, int n));
EXTERN int PASCAL NEAR          desc_abbrevs DCL((int f, int n));
EXTERN int PASCAL NEAR          desbind DCL((int f, int n));
EXTERN int PASCAL NEAR          deskey DCL((int f, int n));
EXTERN int PASCAL NEAR          desvars DCL((int f, int n));
EXTERN int PASCAL NEAR          detab DCL((int f, int n));
EXTERN int PASCAL NEAR          dobuf_ DCL((BUFFER *bp, CONST char * file, int line));
#define                         dobuf(bp)     ( dobuf_((bp),    __FILE__, __LINE__) )
EXTERN int PASCAL NEAR          docmd_ DCL((char *cline, CONST char * file, int line));
#define                         docmd(cline)  ( docmd_((cline), __FILE__, __LINE__) )
EXTERN int PASCAL NEAR          dofile DCL((CONST char *fname));
EXTERN int PASCAL NEAR          ectoc DCL((int c));
EXTERN VOID PASCAL NEAR         edinit DCL((char bname[]));
EXTERN int PASCAL NEAR          editloop DCL((void));
EXTERN int PASCAL NEAR          endword DCL((int f, int n));
EXTERN int PASCAL NEAR          enlargewind DCL((int f, int n));
EXTERN int PASCAL NEAR          entab DCL((int f, int n));
EXTERN int PASCAL NEAR          execbuf DCL((int f, int n));
EXTERN int PASCAL NEAR          execcmd DCL((int f, int n));
EXTERN int PASCAL NEAR          execfile DCL((int f, int n));
EXTERN int PASCAL NEAR          execfile_r DCL((int f, int n));
EXTERN int PASCAL NEAR          execfunc DCL((int f, int n));
EXTERN int PASCAL NEAR          execprg DCL((int f, int n));
EXTERN int PASCAL NEAR          execproc DCL((int f, int n));
EXTERN int PASCAL NEAR          execute DCL((int c, int f, int n));
EXTERN int PASCAL NEAR          ffclose DCL((void));
EXTERN int PASCAL NEAR          ffgetline DCL((int *nbytes));
EXTERN int PASCAL NEAR          ffputline DCL((char *buf, int nbuf));
EXTERN int PASCAL NEAR          ffropen DCL((CONST char *fn));
EXTERN int PASCAL NEAR          ffwopen DCL((CONST char *fn, CONST char *mode));
EXTERN int PASCAL NEAR          fileapp DCL((int f, int n));
EXTERN int PASCAL NEAR          find_screen DCL((int f, int n));
EXTERN int PASCAL NEAR          filefind DCL((int f, int n));
EXTERN int PASCAL NEAR          filename DCL((int f, int n));
EXTERN int PASCAL NEAR          fileread DCL((int f, int n));
EXTERN int PASCAL NEAR          filesave DCL((int f, int n));
EXTERN int PASCAL NEAR          filewrite DCL((int f, int n));
EXTERN int PASCAL NEAR          f_filter DCL((int f, int n));
EXTERN VOID PASCAL NEAR         findvar DCL((char *var, VDESC *vd, int size, int scope));
EXTERN int PASCAL NEAR          fmatch DCL((char ch));
EXTERN int PASCAL NEAR          forwchar DCL((int f, int n));
EXTERN int PASCAL NEAR          forwdel DCL((int f, int n));
EXTERN int PASCAL NEAR          forwline DCL((int f, int n));
EXTERN int PASCAL NEAR          forwpage DCL((int f, int n));
EXTERN int PASCAL NEAR          forwword DCL((int f, int n));
EXTERN int PASCAL NEAR          getccol DCL((int bflg));
EXTERN int PASCAL NEAR          getcmd DCL((void));
EXTERN int PASCAL NEAR          getfence DCL((int f, int n));
EXTERN int PASCAL NEAR          getfile DCL((CONST char *fname, int lockfl));
#if b_IS_UNIX
EXTERN CONST char *             gettmpfname DCL((CONST char *ident));
#endif
EXTERN int PASCAL NEAR          get_key DCL((void));
EXTERN int PASCAL NEAR          getregion DCL((REGION *rp));
EXTERN int PASCAL NEAR          gotobob DCL((int f, int n));
EXTERN int PASCAL NEAR          gotobol DCL((int f, int n));
EXTERN int PASCAL NEAR          gotobop DCL((int f, int n));
EXTERN int PASCAL NEAR          gotoeob DCL((int f, int n));
EXTERN int PASCAL NEAR          gotoeol DCL((int f, int n));
EXTERN int PASCAL NEAR          gotoeop DCL((int f, int n));
EXTERN int PASCAL NEAR          gotoline DCL((int f, int n));
EXTERN int PASCAL NEAR          gotomark DCL((int f, int n));
EXTERN int PASCAL NEAR          help DCL((int f, int n));
EXTERN int PASCAL NEAR          ifile DCL((CONST char *fname));
EXTERN int PASCAL NEAR          indent DCL((int f, int n));
EXTERN int PASCAL NEAR          insbrace DCL((int n, int c));
EXTERN int PASCAL NEAR          insfile DCL((int f, int n));
EXTERN int PASCAL NEAR          inspound DCL((void));
EXTERN int PASCAL NEAR          insspace DCL((int f, int n));

/* Buffer names for specific purposes:  */
EXTERN CONST char * PASCAL NEAR spcl2bfn_ DCL((CONST char *name,
                                               CONST char *prefix,
                                               CONST char *suffix));
/* Naming conventions for special purpose buffers:
 * - `prefix' and `suffix' *must* be different for each type.
 * - To continue to support existing MicroEMACS macros "[" and "]"
 *   in procbfn() must not be changed!  */
#define intlbfn(name) ( spcl2bfn_((name), "{", "}") ) /* Internal use */
#define procbfn(name) ( spcl2bfn_((name), "[", "]") ) /* Macro store  */
#define tempbfn(name) ( spcl2bfn_((name), "<", ">") ) /* Temporaries  */
/* Invert the functions above:  */
EXTERN CONST char * PASCAL NEAR bfn2spcl_ DCL((CONST char *name,
                                               CONST char *prefix,
                                               CONST char *suffix));
#define bfnintl(name) ( bfn2spcl_((name), "{", "}") ) /* Internal use */
#define bfnproc(name) ( bfn2spcl_((name), "[", "]") ) /* Macro store  */
#define bfntemp(name) ( bfn2spcl_((name), "<", ">") ) /* Temporaries  */

EXTERN int PASCAL NEAR          inword DCL((void));
EXTERN int PASCAL NEAR          isinword DCL((char c));
EXTERN int PASCAL NEAR          ismodeline DCL((EWINDOW *wp, int row));
EXTERN int PASCAL NEAR          istring DCL((int f, int n));
EXTERN int PASCAL NEAR          killbuffer DCL((int f, int n));
EXTERN int PASCAL NEAR          killpara DCL((int f, int n));
EXTERN int PASCAL NEAR          killregion DCL((int f, int n));
EXTERN int PASCAL NEAR          killtext DCL((int f, int n));
EXTERN int PASCAL NEAR          lchange DCL((int flag));
EXTERN int PASCAL NEAR          ldelete DCL((long n, int kflag));
EXTERN int PASCAL NEAR          lfree DCL((LINE *lp));
EXTERN int PASCAL NEAR          linsert DCL((int n, char c));
EXTERN int PASCAL NEAR          listbuffers DCL((int f, int n));
EXTERN int PASCAL NEAR          list_screens DCL((int f, int n));
EXTERN int PASCAL NEAR          lowerregion DCL((int f, int n));
EXTERN int PASCAL NEAR          lowerword DCL((int f, int n));
EXTERN int PASCAL NEAR          lowrite DCL((char c));
EXTERN int PASCAL NEAR          macarg DCL((char *tok, int size));
EXTERN int PASCAL NEAR          macrotokey DCL((int f, int n));
EXTERN int PASCAL NEAR          makelist DCL((int iflag));
EXTERN VOID PASCAL NEAR         mouse_screen DCL((void));
EXTERN int PASCAL NEAR          screenlist DCL((int iflag));
EXTERN int PASCAL NEAR          meexit DCL((int status));
EXTERN int PASCAL NEAR          f_meta DCL((int f, int n));
EXTERN int PASCAL NEAR          mlreply DCL((CONST char *prompt, char *buf, int nbuf));
EXTERN int PASCAL NEAR          mlyesno DCL((CONST char *prompt));
EXTERN int PASCAL NEAR          mouseoffset DCL((EWINDOW *wp, LINE *lp, int col));
EXTERN int PASCAL NEAR          movemd DCL((int f, int n));
EXTERN int PASCAL NEAR          movemu DCL((int f, int n));
EXTERN int PASCAL NEAR          mregdown DCL((int f, int n));
EXTERN int PASCAL NEAR          mmove DCL((int f, int n));
EXTERN int PASCAL NEAR          mregup DCL((int f, int n));
EXTERN int PASCAL NEAR          mvdnwind DCL((int f, int n));
EXTERN int PASCAL NEAR          mvupwind DCL((int f, int n));
EXTERN int PASCAL NEAR          namebuffer DCL((int f, int n));
EXTERN int PASCAL NEAR          namedcmd DCL((int f, int n));
EXTERN int PASCAL NEAR          narrow DCL((int f, int n));
EXTERN int PASCAL NEAR          newline DCL((int f, int n));
EXTERN int PASCAL NEAR          new_col_org DCL((int f, int n));
EXTERN int PASCAL NEAR          new_row_org DCL((int f, int n));
EXTERN int PASCAL NEAR          newsize DCL((int f, int n));
EXTERN int PASCAL NEAR          newwidth DCL((int f, int n));
EXTERN int PASCAL NEAR          nextarg DCL((CONST char *prompt,
                                             char *buffer,
                                             int  size,
                                             int  terminator));
EXTERN int PASCAL NEAR          nextbuffer DCL((int f, int n));
EXTERN int PASCAL NEAR          nextdown DCL((int f, int n));
EXTERN int PASCAL NEAR          nextup DCL((int f, int n));
EXTERN int PASCAL NEAR          nextwind DCL((int f, int n));
EXTERN int PASCAL NEAR          nullproc DCL((int f, int n));
EXTERN int PASCAL NEAR          onlywind DCL((int f, int n));
EXTERN int PASCAL NEAR          openline DCL((int f, int n));
EXTERN int PASCAL NEAR          ostring DCL((CONST char *s));
EXTERN int PASCAL NEAR          outstring DCL((CONST char *s));
EXTERN int PASCAL NEAR          ovstring DCL((int f, int n));
EXTERN int PASCAL NEAR          pipecmd DCL((int f, int n));
EXTERN int PASCAL NEAR          popbuffer DCL((int f, int n));
EXTERN int PASCAL NEAR          prevwind DCL((int f, int n));
EXTERN int PASCAL NEAR          putctext DCL((char *iline));
EXTERN int PASCAL NEAR          putline DCL((int row, int col, char buf[]));
EXTERN int PASCAL NEAR          quickexit DCL((int f, int n));
EXTERN int PASCAL NEAR          quit DCL((int f, int n));
EXTERN int PASCAL NEAR          quote DCL((int f, int n));
EXTERN int PASCAL NEAR          rdonly DCL((void));
EXTERN int PASCAL NEAR          readinx DCL((const char *fname,
                                             int        lockfl,
                                             BUFFER     *bp,
                                             int        hook,
                                             int        chgflags));
#define                         readinbuf(fname, lockfl, bp)          \
                                    ( readinx((fname), (lockfl),      \
                                               (bp),                  \
                                               TRUE,                  \
                                               TRUE) )
#define                         readin(fname, lockfl)                 \
                                    readinbuf((fname), (lockfl), curbp)
/**END_OF_DEFINITION**/
/* readinfncA() won't change buffer flags when f == TRUE and n == 1.  */
/* Why `A'? Might need `B', `C', ... later on.                        */
#define                         readinfncA(f, n, fname, lockfl)       \
                                    ( readinx((fname), (lockfl),      \
                                               curbp,                 \
                                               TRUE,                  \
                                               UMC_BOOL(!UMC_SPECIAL(f, n))) )
/**END_OF_DEFINITION**/
EXTERN int PASCAL NEAR          refresh DCL((int f, int n));
EXTERN int PASCAL NEAR          remmark DCL((int f, int n));
EXTERN int PASCAL NEAR          reposition DCL((int f, int n));
EXTERN int PASCAL NEAR          resize DCL((int f, int n));
EXTERN int PASCAL NEAR          resizm DCL((int f, int n));
EXTERN int PASCAL NEAR          resizm2 DCL((int f, int n));
EXTERN int PASCAL NEAR          resterr DCL((void));
EXTERN int PASCAL NEAR          restwnd DCL((int f, int n));
EXTERN int PASCAL NEAR          savewnd DCL((int f, int n));
EXTERN int PASCAL NEAR          scwrite DCL((int  row,
                                             char *outstr,
                                             int  forg,
                                             int  bacg,
                                             int  revleft,
                                             int  revright));
EXTERN int PASCAL NEAR          setccol DCL((int pos));
EXTERN int PASCAL NEAR          bufsetekey DCL((int f, int n, BUFFER *bp));
EXTERN int PASCAL NEAR          setekey DCL((int f, int n));
EXTERN int PASCAL NEAR          setfillcol DCL((int f, int n));
EXTERN int PASCAL NEAR          setgmode DCL((int f, int n));
EXTERN int PASCAL NEAR          setmark DCL((int f, int n));
EXTERN int PASCAL NEAR          setmod DCL((int f, int n));
EXTERN int PASCAL NEAR          setwlist DCL((char *wclist));
EXTERN int PASCAL NEAR          shellprog DCL((char *cmd));
EXTERN int PASCAL NEAR          showcpos DCL((int f, int n));
EXTERN int PASCAL NEAR          showfiles DCL((int f, int n));
EXTERN int PASCAL NEAR          listkeymaps DCL((int f, int n));
EXTERN int PASCAL NEAR          shrinkwind DCL((int f, int n));
EXTERN int PASCAL NEAR          spal DCL((char *pstr));
EXTERN int PASCAL NEAR          spawn DCL((int f, int n));
EXTERN int PASCAL NEAR          spawncli DCL((int f, int n));
EXTERN int PASCAL NEAR          splitwind DCL((int f, int n));
EXTERN int PASCAL NEAR          startup DCL((CONST char *sfname));
EXTERN int PASCAL NEAR          storeproc DCL((int f, int n));
EXTERN int PASCAL NEAR          strinc DCL((CONST char *source, CONST char *sub));
EXTERN int PASCAL NEAR          swapmark DCL((int f, int n));
EXTERN VOID PASCAL NEAR         set_curbp_ DCL((BUFFER *in, char *file, int line));
#define                         set_curbp(in)  set_curbp_((in), __FILE__, __LINE__)
EXTERN BUFFER * PASCAL NEAR     get_curbp_ DCL((CONST char *file, int line));
#define                         curbp ( get_curbp_(__FILE__, __LINE__) )
EXTERN int PASCAL NEAR          swbuffer DCL((BUFFER *bp));
EXTERN int PASCAL NEAR          tab DCL((int f, int n));
EXTERN int PASCAL NEAR          TfmBuffer DCL((filter_func_T filter, VOIDP argp));
EXTERN int PASCAL NEAR          TfmParagraph DCL((filter_func_T filter, VOIDP argp));
EXTERN int PASCAL NEAR          TfmRegion DCL((filter_func_T filter, VOIDP argp));
EXTERN int PASCAL NEAR          trBufFill DCL((int f, int n));
EXTERN int PASCAL NEAR          trBufTest_ DCL((int f, int n));
EXTERN int PASCAL NEAR          trParFill DCL((int f, int n));
EXTERN int PASCAL NEAR          trParTest_ DCL((int f, int n));
EXTERN int PASCAL NEAR          trRegFill DCL((int f, int n));
EXTERN int PASCAL NEAR          trRegIndent DCL((int f, int n));
EXTERN int PASCAL NEAR          trRegTest_ DCL((int f, int n));
EXTERN int PASCAL NEAR          trRegUndent DCL((int f, int n));
EXTERN int PASCAL NEAR          trim DCL((int f, int n));
EXTERN int PASCAL NEAR          ttclose DCL((void));
EXTERN int PASCAL NEAR          ttflush DCL((void));
EXTERN int PASCAL NEAR          ttgetc DCL((void));
#if ( b_IS_UNIX || VMS )
# if USE_NOBLOCK_READ
EXTERN int                      ttgetc_nowait DCL((void));
# endif  /*USE_NOBLOCK_READ*/
#endif
EXTERN int PASCAL NEAR          ttopen DCL((void));
EXTERN int PASCAL NEAR          ttputc DCL((int c));
EXTERN int PASCAL NEAR          twiddle DCL((int f, int n));
EXTERN int PASCAL NEAR          typahead DCL((void));
#if b_IS_UNIX
/*======================================================================
 * CYGWIN/DJGPP_DOS need wrappers for some (but not all) functions with
 * file name arguments to be able to work with DOS and UNIX style file
 * names:
 * - access(), stat() (CYGWIN), rename(), unlink() (DJGPP_DOS) only
 *   work with UNIX style file names.
 * - fopen(), ... work with DOS and UNIX style file names.
 *====================================================================*/
EXTERN CONST char *             GetPathUNX    DCL((CONST char *path));
EXTERN int                      unx_access_   DCL((CONST char *path, int mode));
EXTERN int                      unx_rename_   DCL((CONST char *from, CONST char *to));
EXTERN int                      unx_stat_     DCL((CONST char *path, struct stat *sb));
# if      BEGIN_COMMENT_
EXTERN int                      unx_link_     DCL((CONST char* from, CONST char *to));
# endif /*END_COMMENT_*/
EXTERN int                      unx_unlink_   DCL((CONST char* path));
EXTERN int                      unx_mkdir_    DCL((CONST char* path));
EXTERN int                      unx_rmdir_    DCL((CONST char* path));
EXTERN char *                   unx_strerror_ DCL((int num));
#endif
/*====================================================================*/
EXTERN int PASCAL NEAR          unarg DCL((int f, int n));
EXTERN int PASCAL NEAR          unbindchar DCL((int c));
EXTERN int PASCAL NEAR          unbindkey DCL((int f, int n));
EXTERN int PASCAL NEAR          unmark DCL((int f, int n));
EXTERN int PASCAL NEAR          upperregion DCL((int f, int n));
EXTERN int PASCAL NEAR          upperword DCL((int f, int n));
EXTERN int PASCAL NEAR          usebuffer DCL((int f, int n));
EXTERN int PASCAL NEAR          viewfile DCL((int f, int n));
EXTERN VOID PASCAL NEAR         vteeol DCL((void));
EXTERN VOID PASCAL NEAR         vtmove DCL((int row, int col));
EXTERN VOID PASCAL NEAR         vtputc DCL((int c));
EXTERN VOID PASCAL NEAR         vttidy DCL((void));
EXTERN int PASCAL NEAR          widen DCL((int f, int n));
EXTERN int PASCAL NEAR          wordcount DCL((int f, int n));
EXTERN int PASCAL NEAR          wrapword DCL((int f, int n));
EXTERN int PASCAL NEAR          writemsg DCL((int f, int n));
EXTERN int PASCAL NEAR          writeout DCL((CONST char *fn, CONST char *mode));
EXTERN int PASCAL NEAR          zotbuf DCL((BUFFER *bp));
EXTERN unsigned int PASCAL NEAR chcase DCL((unsigned int ch));
EXTERN unsigned int PASCAL NEAR getckey DCL((int mflag));
EXTERN unsigned int PASCAL NEAR stock DCL((CONST char *keyname));
EXTERN VOID CDECL  NEAR         mlwrite DCL((CONST char *fmt, ...));
EXTERN VOID PASCAL NEAR         ab_init DCL((void));
EXTERN VOID PASCAL NEAR         ab_save DCL((char c));
EXTERN VOID PASCAL NEAR         ab_expand DCL((void));
EXTERN VOID PASCAL NEAR         clist_buffer DCL((CONST char *name, int *cpos));
EXTERN VOID PASCAL NEAR         clist_cmnd DCL((CONST char *name, int *cpos));
EXTERN VOID PASCAL NEAR         clist_func DCL((CONST char *name, int *cpos));
EXTERN VOID PASCAL NEAR         clist_file DCL((char *name, int *cpos));
EXTERN VOID PASCAL NEAR         clist_proc DCL((CONST char *name, int *cpos));
EXTERN VOID PASCAL NEAR         comp_buffer DCL((char *name, int *cpos));
EXTERN VOID PASCAL NEAR         comp_cmnd DCL((char *name, int *cpos));
EXTERN VOID PASCAL NEAR         comp_func DCL((char *name, int *cpos));
#if !WINDOW_MSWIN
EXTERN VOID PASCAL NEAR         comp_file DCL((char *name, int *cpos));
#endif
EXTERN VOID PASCAL NEAR         comp_proc DCL((char *name, int *cpos));
EXTERN VOID PASCAL NEAR         ecrypt DCL((char *bptr, unsigned len));
EXTERN VOID PASCAL NEAR         flong_asc DCL((char *buf, int width, long num));
EXTERN VOID PASCAL NEAR         getdtime DCL((char *ts));
EXTERN VOID PASCAL NEAR         initchars DCL((void));
EXTERN VOID PASCAL NEAR         kdelete DCL((void));
EXTERN VOID PASCAL NEAR         lowercase DCL((unsigned char *cp));
EXTERN VOID PASCAL NEAR         mcclear DCL((void));
EXTERN VOID PASCAL NEAR         mlabort DCL((CONST char *s));
EXTERN VOID PASCAL NEAR         mlerase DCL((void));
EXTERN VOID PASCAL NEAR         mlferase DCL((void));
EXTERN VOID PASCAL NEAR         mlforce DCL((CONST char *s));
EXTERN VOID PASCAL NEAR         mlout DCL((int c));
EXTERN VOID PASCAL NEAR         mlputf DCL((int s));
EXTERN VOID PASCAL NEAR         mlputi DCL((int i, int r));
EXTERN VOID PASCAL NEAR         mlputli DCL((long l, int r));
EXTERN VOID PASCAL NEAR         mlputs DCL((CONST char *s));
EXTERN VOID PASCAL NEAR         mlrquery DCL((void));
EXTERN VOID PASCAL NEAR         modeline DCL((EWINDOW *wp));
EXTERN VOID PASCAL NEAR         movecursor DCL((int row, int col));
EXTERN VOID PASCAL NEAR         next_kill DCL((void));
EXTERN VOID PASCAL NEAR         pad DCL((char *s, int len));
EXTERN VOID PASCAL NEAR         reeat DCL((int c));
EXTERN VOID PASCAL NEAR         reframe DCL((EWINDOW *wp));
EXTERN VOID PASCAL NEAR         rmcclear DCL((void));
# if MAGIC
EXTERN VOID PASCAL NEAR         umc_setbit DCL((int bc, EBITMAP cclmap));
# endif
EXTERN VOID PASCAL NEAR         setjtable DCL((void));
EXTERN VOID PASCAL NEAR         unbind_buf DCL((BUFFER *bp));
EXTERN VOID PASCAL NEAR         unqname DCL((char *name));
EXTERN VOID PASCAL NEAR         updall DCL((EWINDOW *wp));
EXTERN VOID PASCAL NEAR         update DCL((int force));
EXTERN VOID PASCAL NEAR         upt_size DCL((void));
EXTERN VOID PASCAL NEAR         upddex DCL((void));
EXTERN VOID PASCAL NEAR         updext DCL((void));
EXTERN VOID PASCAL NEAR         updgar DCL((void));
EXTERN VOID PASCAL NEAR         updone DCL((EWINDOW *wp));
EXTERN VOID PASCAL NEAR         updpos DCL((void));
EXTERN VOID PASCAL NEAR         updupd DCL((int force));
EXTERN VOID PASCAL NEAR         upmode DCL((void));
EXTERN VOID PASCAL NEAR         uppercase DCL((unsigned char *cp));
EXTERN VOID PASCAL NEAR         upwind DCL((void));
EXTERN VOID PASCAL NEAR         varinit DCL((void));
EXTERN VOID PASCAL NEAR         varclean DCL((UTABLE *ut));
EXTERN VOID PASCAL NEAR         uv_init DCL((UTABLE *ut));
EXTERN VOID PASCAL NEAR         uv_clean DCL((UTABLE *ut));
EXTERN VOID PASCAL NEAR         vtfree DCL((void));
#if ( b_IS_UNIX || VMS || MPE )
EXTERN VOID                     cook        DCL((void));
EXTERN int                      cook_nowait DCL((void));
EXTERN VOID                     qin  DCL((int ch));
EXTERN VOID                     qrep DCL((int ch));
EXTERN CONST int *              qget DCL((int *lp));
#endif

EXTERN EWINDOW * PASCAL NEAR    mousewindow DCL((int row));
EXTERN int PASCAL NEAR          wpopup DCL((BUFFER *popbuf));

#if CTAGS
EXTERN int PASCAL NEAR          tagword DCL((int f, int n));   /* vi-like tagging */
EXTERN int PASCAL NEAR          retagword DCL((int f, int n)); /* Try again (if redefined) */
EXTERN int PASCAL NEAR          backtagword DCL((int f, int n)); /* return from tagged word */
#endif

/*====================================================================*/
/* Dummy Functions to avoid empty compilation unit warnings           */
/*====================================================================*/
EXTERN VOID                     crypthello DCL((void));
EXTERN VOID                     dolockhello DCL((void));
EXTERN VOID                     lockhello DCL((void));
EXTERN VOID                     mousehello DCL((void));
EXTERN VOID                     tagshello DCL((void));
/*====================================================================*/
/**********************************************************************/


/**********************************************************************/
/* Some STAT(2) related macros not found on every UNIX:               */
/**********************************************************************/
#if b_IS_UNIX
# ifdef S_IFMT
#  if ( !defined(S_ISDIR) && defined(S_IFDIR) )
#   define S_ISDIR(x)   ( ((x) & S_IFMT) == S_IFDIR )
#  endif
#  if ( !defined(S_ISREG) && defined(S_IFREG) )
#   define S_ISREG(x)   ( ((x) & S_IFMT) == S_IFREG )
#  endif
# endif
#endif
/**********************************************************************/


/**********************************************************************/
/* MicroEMACS (umc_*) specific wrappers for some library functions:   */
/**********************************************************************/
#if b_IS_UNIX
# define umc_access   unx_access_
# define umc_rename   unx_rename_
# define umc_stat     unx_stat_
# define umc_unlink   unx_unlink_
# define umc_mkdir    unx_mkdir_
# define umc_rmdir    unx_rmdir_
# define umc_strerror unx_strerror_
#else
# define umc_access   access
# define umc_rename   rename
# define umc_stat     stat
# define umc_unlink   unlink
# if  ( (WINNT || WINXP ) && MSC )
#  include <direct.h>
#  define umc_mkdir   _mkdir
#  define umc_rmdir   _rmdir
# else
#  define umc_mkdir   mkdir
#  define umc_rmdir   rmdir
# endif
# define umc_strerror strerror
#endif
/**********************************************************************/


/**********************************************************************/
/* some library redefinitions */

#if (WINXP | ZTC | TURBO | MSC) == 0
EXTERN char *strrev DCL((char *));
#endif

#if MWC | MSC | ZTC
EXTERN char *ctime DCL((const char *));
#else
#if IC  /* TURBO already has it defined */
# include <time.h>  /* time_t */
EXTERN char *ctime DCL((const time_t *));
#endif
#endif
/**********************************************************************/


/**********************************************************************/
/* Memor (de-)allocation functions and wrapper macros                 */
/**********************************************************************/
/* ROOM:
 *
 * Allocate memory using malloc() on failure, discard oldest undo
 * information and retry. Memory region is initialized to zero.
 *
 * Return NULL on error.
 */
EXTERN char *room DCL((int, CONST char *, int));
/* XROOM:
 *
 * Allocate memory using malloc() on failure, discard oldest undo
 * information and retry. Memory region is initialized to zero.
 *
 * On Error: Write a message to Message-Line/STDERR/Trace and abort().
 */
EXTERN char *xroom DCL((int, CONST char *, int));
#define ROOM(nbytes)              ( room((nbytes),  __FILE__, __LINE__) )
#define XROOM(nbytes)             ( xroom((nbytes), __FILE__, __LINE__) )
/* REROOM:
 *
 * Allocate memory using realloc() on failure, discard oldest undo
 * information and retry
 *
 * Return NULL on error.
 */
EXTERN char *reroom DCL((VOIDP, int, CONST char *, int));
/* XREROOM:
 *
 * Allocate memory using relloc() on failure, discard oldest undo
 * information and retry. Memory region is initialized to zero.
 *
 * On Error: Write a message to Message-Line/STDERR/Trace and abort().
 */
EXTERN char *xreroom DCL((VOIDP, int, CONST char *, int));
#define REROOM(orig_ptr, nbytes)  ( reroom((VOIDP)(orig_ptr),  (nbytes), __FILE__, __LINE__) )
#define XREROOM(orig_ptr, nbytes) ( xreroom((VOIDP)(orig_ptr), (nbytes), __FILE__, __LINE__) )
EXTERN VOID deroom DCL((VOIDP p, CONST char *, int));
#define DEROOM(ptr)               ( deroom((VOIDP)(ptr), __FILE__, __LINE__) )

#if     BEGIN_COMMENT_
/* With DJGPP_DOS (gcc version 4.0.1) and `-O2' this leads to the warning:
 *  `dereferencing type-punned pointer will break strict aliasing rules'
 * *and* to generation of wrong code!
 */
#define CLROOM_DEACTIVATED(p) do  { \
    char **pp_  = (char **)&(p);    \
                                    \
    if ( NULL != *pp_ ) {           \
        DEROOM(*pp_);               \
        *pp_  = NULL;               \
    }                               \
} while ( 0 )
#endif  /*END_COMMENT_*/
#define CLROOM(p) do  {                     \
    char  *z_ = (char *)&(p);               \
    char  *p_ = NULL;                       \
    CASRT(sizeof(p) == sizeof(p_));         \
                                            \
    umc_memcpy(&p_, z_, sizeof(p_));        \
    if ( NULL != p_ )   {                   \
        DEROOM(p_);                         \
        p_  = NULL;                         \
        umc_memcpy(z_, &p_, sizeof(p));     \
    }                                       \
} while ( 0 )
/**********************************************************************/


/**********************************************************************/
/* Some helper macros:                                                */
/**********************************************************************/
#define ISDIGIT(x)  isdigit((unsigned char)(x))
#define ISLOWER(x)  islower((unsigned char)(x))
#define ISSPACE(x)  isspace((unsigned char)(x))
#define ISALPHA(x)  isalpha((unsigned char)(x))
#if     BEGIN_COMMENT_
#define ISALNUM(x)  isalnum((unsigned char)(x))
#define ISCNTRL(x)  iscntrl((unsigned char)(x))
#define ISGRAPH(x)  isgraph((unsigned char)(x))
#define ISPRINT(x)  isprint((unsigned char)(x))
#define ISPUNCT(x)  ispunct((unsigned char)(x))
#define ISUPPER(x)  isupper((unsigned char)(x))
#define ISXDIGIT(x) isxdigit((unsigned char)(x))
#define ISASCII(x)  isascii((unsigned char)(x))
#define ISBLANK(x)  isblank((unsigned char)(x))
#endif  /*END_COMMENT*/
/**********************************************************************/


/**********************************************************************/
/* Miscellaneous macro definitions                                    */
/**********************************************************************/

/* CHGCOL_():
 *
 * Change display column depending on output character.
 *
 * Used in random.c and mouse.c
 */
#if ( defined(RANDOM_C_) || defined (MOUSE_C_) )
# if UEMACS_FEATURE_NEW_DISPHIGH
#  define CHGCOL_(pcol, c) do  {                          \
    int           *pcol_  = (pcol);                       \
    unsigned char c_      = (c);                          \
                                                          \
    if        ( c_ == '\t' && tabsize > 0 ) {             \
        *pcol_ += -(*pcol_ % tabsize) + tabsize;          \
    } else if ( c_ < 0x20 || c_ == 0x7F )   {             \
        *pcol_ += 2;  /* e.g. `^H'    */                  \
    } else if ( disphigh && c_ > 0x7f )     {             \
        *pcol_ += 4;  /* e.g. `~x81'  */                  \
    } else                                  {             \
       ++*pcol_;      /* e.g. `a'     */                  \
    }                                                     \
} while ( 0 )
/**END_OF_DEFINITION**/
# else
#  define CHGCOL_(pcol, c)  do  {                         \
    int           *pcol_  = (pcol);                       \
    unsigned char c_      = (c);                          \
                                                          \
    if ( c_ == '\t' && tabsize > 0 )  {                   \
        *pcol_ += -(*pcol_ % tabsize) + (tabsize - 1);    \
    } else                            {                   \
        if ( disphigh && c_ > 0x7f )  {                   \
            *pcol_ += 2;                                  \
            c_ -= 0x80;                                   \
        }                                                 \
        if ( c_ < 0x20 || c_ == 0x7F )  {                 \
            ++*pcol_;                                     \
        }                                                 \
    }                                                     \
    ++*pcol_;                                             \
} while ( 0 )
/**END_OF_DEFINITION**/
# endif
#endif

/**********************************************************************/


/*====================================================================*/
#endif/**#ifndef EPROTO_H_**/
/*====================================================================*/

/**********************************************************************/
/* EOF                                                                */
/**********************************************************************/
