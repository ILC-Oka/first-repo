#ifndef _NSBS_H_
#error this file does not include directly. use nsbs.h
#endif /* !_NSBS_H_ */

#ifdef MEMORY_DEBUG
/*
 * i wanna include stdlib.h for get size_t definition, but some files uses
 * the same name macro in stdlib.h... sigh...
 */
#if defined(_OS9000) && !defined(USE_STDLIB)
#include <ansi_c.h>

#ifdef _SIZE_T
typedef	_SIZE_T		size_t;
#undef _SIZE_T
#endif
#else
#include <stdlib.h>
#endif

#define XMALLOC(x)	xmalloc(x, __FILE__, __LINE__)
#define XCALLOC(x, y)	xcalloc(x, y, __FILE__, __LINE__)
#define XREALLOC(x, y)	xrealloc(x, y, __FILE__, __LINE__)

#define	XFREE(x)	xfree(x, __FILE__, __LINE__)

#define malloc(x)	XMALLOC(x)
#define calloc(x, y)	XCALLOC(x, y)
#define realloc(x, y)	XREALLOC(x, y)

#define	free(x)		XFREE(x)

/* flags */
/* warn */
#define MEMORYVIRTUALSHORT		(1 << 0)
#define MEMORYREALSHORT			(1 << 1)
#define TABLENOTFOUND			(1 << 2)
#define BUFFEROVERFLOW			(1 << 3)
#define MULTITIMEFREE			(1 << 4)
#define WARNALL								\
	( MEMORYVIRTUALSHORT | MEMORYREALSHORT | TABLENOTFOUND		\
	| BUFFEROVERFLOW | MULTITIMEFREE )
/* verbose */
#define STARTMESSAGE			(1 << 0)
#define MALLOCCALLED			(1 << 1)
#define CALLOCCALLED			(1 << 2)
#define REALLOCCALLED			(1 << 3)
#define FREECALLED			(1 << 4)
#define CLEARTABLE			(1 << 5)
#define DUMPTAG				(1 << 6)
#define VERBOSEALL							\
	( STARTMESSAGE							\
	  | MALLOCCALLED | CALLOCCALLED | REALLOCCALLED | FREECALLED	\
	  | CLEARTABLE | DUMPTAG )


struct memorytable {
	struct {
		struct memorytable	*mt_next;
		struct memorytable	*mt_before;
	} header;
	struct {
		char			*filename;
		int			line;
	} fileinfo;
	void			*ptr;
	size_t			size;
	int			count;
};
extern struct memorytable *mt_head;
#ifdef _IN_MEMORY_
#define MT_NEXT(mt)	((mt)->header.mt_next)
#define MT_BEFORE(mt)	((mt)->header.mt_before)
#define MT_FILE(mt)	((mt)->fileinfo.filename)
#define MT_LINE(mt)	((mt)->fileinfo.line)
#define MT_PTR(mt)	((mt)->ptr)
#define MT_SIZE(mt)	((mt)->size)
#define MT_COUNT(mt)	((mt)->count)
#define MT_SET(table, nextmt, beforemt, _ptr, _size, file, _line)	\
do {									\
	MT_NEXT(table) = (nextmt);					\
	MT_BEFORE(table) = (beforemt);					\
	MT_PTR(table) = (_ptr);						\
	MT_SIZE(table) = (_size);					\
	MT_FILE(table) = (file);					\
	MT_LINE(table) = (_line);					\
	MT_COUNT(table) = 0;						\
} while (0)
#endif /* _IN_MEMORY_ */

typedef struct {
	long truecount;
	long falsecount;
	int count;
} randomcount_t;
#ifdef _IN_MEMORY_
#define RC_TRUE(rc)		((rc)->truecount)
#define RC_FALSE(rc)		((rc)->falsecount)
#define RC_COUNT(rc)		((rc)->count)
#define RC_STATICINIT(tc, fc)	{tr, fc, 0}
#define RC_SET(rc, tc, fc, c)						\
do {									\
	RC_TRUE(rc) = (tc);						\
	RC_FALSE(rc) = (fc);						\
	RC_COUNT(rc) = (c);						\
} while (0)
#endif /* _IN_MEMORY_ */

typedef void (*afterfree) (struct memorytable *);
typedef int (*randfunc) (char *, int);
typedef void *(*reallocfunc) (size_t, struct memorytable *);
typedef void (*padding) (void *, size_t);

typedef struct {
	int	inited;

	reallocfunc subrealloc;
	afterfree freefunc;

	struct {
		int	verbose;
		int	warn;
	} flag;

	struct {
		unsigned int malloc;
		unsigned int calloc;
		unsigned int realloc;
		unsigned int free;
	} called;

	struct {
		unsigned int malloc;
		unsigned int calloc;
		unsigned int realloc;
	} success;

	struct {
		int	padchar;
		padding	malloc;
		padding	realloc;
		padding	free;
	} padding;

	struct {
		randomcount_t	randomcount;
		randfunc	malloc;
		randfunc	calloc;
		randfunc	realloc;
	} nullreturn;
} mem_config_t;
extern mem_config_t mem_config;
#ifdef _IN_MEMORY_
#define verboseflag	flag.verbose
#define warnflag	flag.warn

#define malloc_called	called.malloc
#define calloc_called	called.calloc
#define realloc_called	called.realloc
#define free_called	called.free

#define malloc_success	success.malloc
#define calloc_success	success.calloc
#define realloc_success	success.realloc

#define paddingchar	padding.padchar
#define mallocpadding	padding.malloc
#define reallocpadding	padding.realloc
#define freepadding	padding.free

#define rc		nullreturn.randomcount
#define mallocrand	nullreturn.malloc
#define callocrand	nullreturn.calloc
#define reallocrand	nullreturn.realloc
#endif /* _IN_MEMORY_ */

void *xmalloc(size_t, char *, int);
void *xcalloc(size_t, size_t, char *, int);
void *xrealloc(void *, size_t, char *, int);

void xfree(void *, char *, int);

void memoryinit();
#define MEMORY_INIT()							\
do {									\
	if (mem_config.inited == 0)					\
		memoryinit();						\
} while (0)

void *realloc_newptr(size_t, struct memorytable *);
void *realloc_realloc(size_t, struct memorytable *);

void freecounting(struct memorytable *);
void removetable(struct memorytable *);

struct memorytable *creatememorytable();
void freememorytable(struct memorytable *);
struct memorytable *getmemorytable(void *, struct memorytable *);
void removememorytable(struct memorytable *, struct memorytable *);

int alwaystrue(char *, int);
int myrandom(char *, int);
int alwaysfalse(char *, int);
int falseaftertrue(char *, int);

void nopadding(void *, size_t);
void zeropadding(void *, size_t);
void charpadding(void *, size_t);
void randompadding(void *, size_t);

void dumptables();
void dumptable(struct memorytable *);
void dumpmemory(void *, size_t);
void dumpmemorytable(void *);

void cleartable();


#endif /* MEMORY_DEBUG */
