/*======================================================================
 *      EVAR.H: Environment and user variable definitions
 *              for MicroEMACS
 *
 *              written 1993 by Daniel Lawrence
 *====================================================================*/

/*====================================================================*/
#ifndef EVAR_INC_
#define EVAR_INC_
/*====================================================================*/

/*====================================================================*/
/*       1         2         3         4         5         6         7*/
/*34567890123456789012345678901234567890123456789012345678901234567890*/
/*====================================================================*/


#ifdef EVAL_C_


# define MAXVARS    (512) /* Maximum number of global user variables  */

/*  list of recognized environment variables
 *
 *      THE TABLE MUST BE SORTED ALPHABETICALLY IT IS LOOKED UP BY
 *      THE BINARY() function.
 */
static NOSHARE CONST char *envars[] =
{
    "abbell",             /* ring bell on abbreviation expansion?     */
    "abcap",              /* match capitolization in expansions       */
    "abfull",             /* full expansion? (exceeds abquick)        */
    "abquick",            /* quick, aggressive expansions enabled?    */
    "acount",             /* # of chars until next auto-save          */
    "asave",              /* # of chars between auto-saves            */
    "bof",                /* beginning of file? --- i.e. cur. buffer  */
    "bufhook",            /* enter buffer switch hook                 */
    "cbflags",            /* current buffer flags                     */
    "cbufname",           /* current buffer name                      */
    "cfname",             /* current file name                        */
    "cmdhook",            /* command loop hook                        */
    "cmode",              /* mode of current buffer                   */
    "cquote",             /* close quote character                    */
    "curchar",            /* current character under the cursor       */
    "curcol",             /* current column pos of cursor             */
    "curline",            /* current line in file                     */
    "curwidth",           /* current screen width                     */
    "curwind",            /* current window ordinal on current screen */
    "cwline",             /* current screen line in window            */
    "debug",              /* macro debugging                          */
    "deskcolor",          /* desktop color                            */
    "diagflag",           /* diagonal mouse movements enabled?        */
    "discmd",             /* display commands on command line         */
    "disinp",             /* display command line input characters    */
    "disphigh",           /* display high bit characters escaped      */
    "dispundo",           /* display undo depth on command line       */
    "emacsrc",            /* initialization file name, e.g. emacs.rc  */
    "eof",                /* end of file? --- i.e. cur. buffer        */
    "exbhook",            /* exit buffer switch hook                  */
    "exithook",           /* exiting emacs hook                       */
    "fcol",               /* first displayed column in curent window  */
    "fillcol",            /* current fill column                      */
    "flicker",            /* flicker supression                       */
    "fmtlead",            /* format command lead characters           */
    "gflags",             /* global internal emacs flags              */
    "gmode",              /* global modes                             */
    "hardtab",            /* current hard tab size                    */
    "hilight",            /* region # to hilight (255 to turn off)    */
                          /* BE CAREFUL: The corresponding case       */
                          /* code (EVHILITE) and C-variable (hilite)  */
                          /* are spelled differntly!                  */
    "hjump",              /* horizontal screen jump size              */
    "hscrlbar",           /* horizontal scroll bar flag               */
    "hscroll",            /* horizontal scrolling flag                */
    "isterm",             /* incremental-search terminator character  */
    "kill",               /* kill buffer (read only)                  */
    "language",           /* language of text messages                */
    "lastkey",            /* last keyboard char struck                */
    "lastmesg",           /* last string mlwrite()ed                  */
    "line",               /* text of current line                     */
    "lterm",              /* current line terminator for writes       */
    "lwidth",             /* width of current line                    */
    "match",              /* last matched magic pattern               */
    "mmove",              /* mouse moves events style                 */
    "modeflag",           /* Modelines displayed flag                 */
    "msflag",             /* activate mouse?                          */
    "newscreen",          /* new screen with new buffer?              */
    "numwind",            /* number of windows on current screen      */
    "oquote",             /* open quote character                     */
    "orgcol",             /* screen origin column                     */
    "orgrow",             /* screen origin row                        */
    "os",                 /* what Operating System?                   */
    "overlap",            /* line overlap when paging                 */
    "pagelen",            /* number of lines used by editor           */
    "palette",            /* current palette string                   */
    "paralead",           /* paragraph leadin characters              */
    "parindent",          /* paragraph first line indent with fill    */
    "pending",            /* type ahead pending flag                  */
    "popflag",            /* pop-up windows active?                   */
    "popwait",            /* user wait on end of pop-up window?       */
    "posflag",            /* display point position on modeline?      */
    "progname",           /* returns current prog name - "MicroEMACS" */
    "ram",                /* ram in use by malloc                     */
    "readhook",           /* read file execution hook before read     */
    "readhookb",          /* read file execution hook before read     */
    "readhooke",          /* read file execution hook after read      */
    "region",             /* current region (read only)               */
    "replace",            /* replacement pattern                      */
    "rval",               /* child process return value               */
    "scrname",            /* current screen name                      */
    "search",             /* search pattern                           */
    "searchpnt",          /* differing search styles (term point)     */
    "seed",               /* current random number seed               */
    "softtab",            /* current soft tab size                    */
    "sres",               /* current screen resolution                */
    "ssave",              /* safe save flag                           */
    "sscroll",            /* smooth scrolling flag                    */
    "status",             /* returns the status of the last command   */
    "sterm",              /* search terminator character              */
    "target",             /* target for line moves                    */
    "tbuf",               /* name of tmp. (not existing) buffer (ro)  */
    "time",               /* date and time                            */
    "timeflag",           /* display time?                            */
    "tpause",             /* length to pause for paren matching       */
    "undoflag",           /* currently processing undos               */
    "version",            /* current version number                   */
    "vscrlbar",           /* vertical scroll bar flag                 */
    "wchars",             /* set of characters legal in words         */
    "wline",              /* # of lines in current window             */
    "wraphook",           /* wrap word execution hook                 */
    "writehook",          /* write file hook                          */
    "xpos",               /* current mouse X position                 */
    "yankflag",           /* point placement at yanked/included text  */
    "ypos"                /* current mouse Y position                 */
};

/*  and its preprocesor definitions     */

# define EVABBELL        (0)
# define EVABCAP         (1)
# define EVABFULL        (2)
# define EVABQUICK       (3)
# define EVACOUNT        (4)
# define EVASAVE         (5)
# define EVBOF           (6)
# define EVBUFHOOK       (7)
# define EVCBFLAGS       (8)
# define EVCBUFNAME      (9)
# define EVCFNAME       (10)
# define EVCMDHK        (11)
# define EVCMODE        (12)
# define EVCQUOTE       (13)
# define EVCURCHAR      (14)
# define EVCURCOL       (15)
# define EVCURLINE      (16)
# define EVCURWIDTH     (17)
# define EVCURWIND      (18)
# define EVCWLINE       (19)
# define EVDEBUG        (20)
# define EVDESKCLR      (21)
# define EVDIAGFLAG     (22)
# define EVDISCMD       (23)
# define EVDISINP       (24)
# define EVDISPHIGH     (25)
# define EVDISPUNDO     (26)
# define EVEMACSRC      (27)
# define EVEOF          (28)
# define EVEXBHOOK      (29)
# define EVEXITHOOK     (30)
# define EVFCOL         (31)
# define EVFILLCOL      (32)
# define EVFLICKER      (33)
# define EVFMTLEAD      (34)
# define EVGFLAGS       (35)
# define EVGMODE        (36)
# define EVHARDTAB      (37)
# define EVHILITE       (38)
# define EVHJUMP        (39)
# define EVHSCRLBAR     (40)
# define EVHSCROLL      (41)
# define EVISTERM       (42)
# define EVKILL         (43)
# define EVLANG         (44)
# define EVLASTKEY      (45)
# define EVLASTMESG     (46)
# define EVLINE         (47)
# define EVLTERM        (48)
# define EVLWIDTH       (49)
# define EVMATCH        (50)
# define EVMMOVE        (51)
# define EVMODEFLAG     (52)
# define EVMSFLAG       (53)
# define EVNEWSCRN      (54)
# define EVNUMWIND      (55)
# define EVOQUOTE       (56)
# define EVORGCOL       (57)
# define EVORGROW       (58)
# define EVOS           (59)
# define EVOVERLAP      (60)
# define EVPAGELEN      (61)
# define EVPALETTE      (62)
# define EVPARALEAD     (63)
# define EVPARINDENT    (64)
# define EVPENDING      (65)
# define EVPOPFLAG      (66)
# define EVPOPWAIT      (67)
# define EVPOSFLAG      (68)
# define EVPROGNAME     (69)
# define EVRAM          (70)
# define EVREADHK       (71)
# define EVREADHKBEG    (72)
# define EVREADHKEND    (73)
# define EVREGION       (74)
# define EVREPLACE      (75)
# define EVRVAL         (76)
# define EVSCRNAME      (77)
# define EVSEARCH       (78)
# define EVSEARCHPNT    (79)
# define EVSEED         (80)
# define EVSOFTTAB      (81)
# define EVSRES         (82)
# define EVSSAVE        (83)
# define EVSSCROLL      (84)
# define EVSTATUS       (85)
# define EVSTERM        (86)
# define EVTARGET       (87)
# define EVTBUF         (88)
# define EVTIME         (89)
# define EVTIMEFLAG     (90)
# define EVTPAUSE       (91)
# define EVUNDOFLAG     (92)
# define EVVERSION      (93)
# define EVVSCRLBAR     (94)
# define EVWCHARS       (95)
# define EVWLINE        (96)
# define EVWRAPHK       (97)
# define EVWRITEHK      (98)
# define EVXPOS         (99)
# define EVYANKFLAG    (100)
# define EVYPOS        (101)


/*  list of recognized user functions   */

typedef struct UFUNC {
    CONST char  *f_name;  /* name of function         */
    int         f_type;   /* 1 = monamic, 2 = dynamic */
} UFUNC;

# define NILNAMIC       (0)
# define MONAMIC        (1)
# define DYNAMIC        (2)
# define TRINAMIC       (3)
# define TETNAMIC       (4)
# define PENNAMIC       (5)

/*  Function name table
 *
 *      These names must be unique in the first MINFLEN characters.
 */
static NOSHARE UFUNC  funcs[] =
{
    { "abbrev",   MONAMIC   },  /* look up abbreviation */
    { "abs",      MONAMIC   },  /* absolute value of a number */
    { "add",      DYNAMIC   },  /* add two numbers together */
    { "and",      DYNAMIC   },  /* logical and */
    { "ascii",    MONAMIC   },  /* char to integer conversion */
    { "band",     DYNAMIC   },  /* bitwise and   9-10-87  jwm */
    { "bind",     MONAMIC   },  /* loopup what function name is bound to a key */
    { "bnot",     MONAMIC   },  /* bitwise not */
    { "bor",      DYNAMIC   },  /* bitwise or    9-10-87  jwm */
    { "bxor",     DYNAMIC   },  /* bitwise xor   9-10-87  jwm */
    { "call",     MONAMIC   },  /* call a procedure */
    { "cat",      DYNAMIC   },  /* concatenate string */
    { "chr",      MONAMIC   },  /* integer to char conversion */
    { "divide",   DYNAMIC   },  /* division */
    { "env",      MONAMIC   },  /* retrieve a system environment var */
    { "equal",    DYNAMIC   },  /* logical equality check */
    { "exist",    MONAMIC   },  /* check if a file exists */
    { "find",     MONAMIC   },  /* look for a file on the path... */
    { "fnd",      PENNAMIC  },  /* look for a file on a restricted path... */
    { "greater",  DYNAMIC   },  /* logical greater than */
    { "group",    MONAMIC   },  /* return group match in MAGIC mode */
    { "gtc",      NILNAMIC  },  /* get 1 emacs command */
    { "gtk",      NILNAMIC  },  /* get 1 charater */
    { "indirect", MONAMIC   },  /* evaluate indirect value */
    { "isnum",    MONAMIC   },  /* is the arg a number? */
    { "left",     DYNAMIC   },  /* left string(string, len) */
    { "length",   MONAMIC   },  /* string length */
    { "less",     DYNAMIC   },  /* logical less than */
    { "lower",    MONAMIC   },  /* lower case string */
    { "mid",      TRINAMIC  },  /* mid string(string, pos, len) */
    { "mkcol",    MONAMIC   },  /* column position of a mark */
    { "mkline",   MONAMIC   },  /* line number of a mark */
    { "modulo",   DYNAMIC   },  /* mod */
    { "negate",   MONAMIC   },  /* negate */
    { "not",      MONAMIC   },  /* logical not */
    { "or",       DYNAMIC   },  /* logical or */
    { "reverse",  MONAMIC   },  /* reverse */
    { "right",    DYNAMIC   },  /* right string(string, pos) */
    { "rnd",      MONAMIC   },  /* get a random number */
    { "sequal",   DYNAMIC   },  /* string logical equality check */
    { "sgreater", DYNAMIC   },  /* string logical greater than */
    { "sindex",   DYNAMIC   },  /* find the index of one string in another */
    { "sless",    DYNAMIC   },  /* string logical less than */
    { "slower",   DYNAMIC   },  /* set lower to upper char translation */
    { "subtract", DYNAMIC   },  /* subtraction */
    { "supper",   DYNAMIC   },  /* set upper to lower char translation */
    { "times",    DYNAMIC   },  /* multiplication */
    { "trim",     MONAMIC   },  /* trim whitespace off the end of a string */
    { "true",     MONAMIC   },  /* Truth of the universe logical test */
    { "upper",    MONAMIC   },  /* uppercase string */
    { "xlate",    TRINAMIC  }   /* XLATE character string translation */
};

/*  and its preprocesor definitions     */

# define UFABBREV        (0)
# define UFABS           (1)
# define UFADD           (2)
# define UFAND           (3)
# define UFASCII         (4)
# define UFBAND          (5)
# define UFBIND          (6)
# define UFBNOT          (7)
# define UFBOR           (8)
# define UFBXOR          (9)
# define UFCALL         (10)
# define UFCAT          (11)
# define UFCHR          (12)
# define UFDIV          (13)
# define UFENV          (14)
# define UFEQUAL        (15)
# define UFEXIST        (16)
# define UFFIND         (17)
# define UFFINDX        (18)
# define UFGREATER      (19)
# define UFGROUP        (20)
# define UFGTCMD        (21)
# define UFGTKEY        (22)
# define UFIND          (23)
# define UFISNUM        (24)
# define UFLEFT         (25)
# define UFLENGTH       (26)
# define UFLESS         (27)
# define UFLOWER        (28)
# define UFMID          (29)
# define UFMKCOL        (30)
# define UFMKLINE       (31)
# define UFMOD          (32)
# define UFNEG          (33)
# define UFNOT          (34)
# define UFOR           (35)
# define UFREVERSE      (36)
# define UFRIGHT        (37)
# define UFRND          (38)
# define UFSEQUAL       (39)
# define UFSGREAT       (40)
# define UFSINDEX       (41)
# define UFSLESS        (42)
# define UFSLOWER       (43)
# define UFSUB          (44)
# define UFSUPPER       (45)
# define UFTIMES        (46)
# define UFTRIM         (47)
# define UFTRUTH        (48)
# define UFUPPER        (49)
# define UFXLATE        (50)


#endif  /* EVAL_C_  */


/*====================================================================*/
#endif/**#ifndef EVAR_INC_**/
/*====================================================================*/

/**********************************************************************/
/* EOF                                                                */
/**********************************************************************/
