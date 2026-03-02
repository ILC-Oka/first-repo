/*
*	Unit Testing Framwork
*/

#ifndef ___TEST_FRAMEWORK_H___
#define ___TEST_FRAMEWORK_H___

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "nsbs.h"

typedef void (*testfunction)(void);

void AssertNumberEqual(int expect, int actual, char *file, int lines);
void AssertLongEqual(long expect, long actual, char *file, int lines);
void AssertDoubleEqual(double expect, double actual, double delta, char *file, int lines);
void AssertPtrEqual(const void *expect, const void *actual, char *file, int lines);
void AssertMemEqual(const void *expect, const void *actual, size_t size, char *file, int lines);
void AssertStrEqual(const char *expect, const char *actual, char *file, int lines);
void AssertAllocatedNumEqual(int count, char *file, int line);

void testrun(void);
void addtest(testfunction func);

#define UNEXPECTED_ERROR() \
do { \
	printf("Unexpect Error!!\nExit test."); \
	exit(1); \
} while (0)

#define NUM_EQUAL(expect, actual) \
	AssertNumberEqual((expect), (actual), __FILE__, __LINE__)

#define LONG_EQUAL(expect, actual) \
	AssertLongEqual((expect), (actual), __FILE__, __LINE__)

#define DBL_EQUAL(expect, actual, delta) \
	AssertDoubleEqual((expect), (actual), (delta), __FILE__, __LINE__)

#define PTR_EQUAL(expect, actual) \
	AssertPtrEqual((expect), (actual), __FILE__, __LINE__)

#define MEM_EQUAL(expect, actual, size) \
	AssertMemEqual((expect), (actual), (size), __FILE__, __LINE__)

#define STRING_EQUAL(expect, actual) \
	AssertStrEqual((expect), (actual), __FILE__, __LINE__)

#define STRUCT_EQUAL(t, expect, actual) \
	ASSERT_STRUCT_EQUAL(t, expect, actual, __FILE__, __LINE__)

#ifdef MEMORY_DEBUG

void allocTestStart(void);
void setmallocfrequency(int truecount, int falsecount);
void setcallocfrequency(int truecount, int falsecount);
void setreallocfrequency(int truecount, int falsecount);
void setmemoryleakfrequency(int truecount, int falsecount);
void allocTestEnd(void);

#define ALLOC_FAILED_CHK(count, expect, actual, setfrequencyfunc) \
do { \
	allocTestStart(); \
	setfrequencyfunc(((count) - 1), 1); \
	AssertNumberEqual((expect), (actual), __FILE__, __LINE__); \
	allocTestEnd(); \
} while (0)

#define MALLOC_FAILED_CHK(count, expect, actual) \
	ALLOC_FAILED_CHK(count, expect, actual, setmallocfrequency)

#define CALLOC_FAILED_CHK(count, expect, actual) \
	ALLOC_FAILED_CHK(count, expect, actual, setcallocfrequency)

#define REALLOC_FAILED_CHK(count, expect, actual) \
	ALLOC_FAILED_CHK(count, expect, actual, setreallocfrequency)

#define MEMORY_LEAK_CHK(truecount, falsecount, expectcount, testfunc) \
do { \
	allocTestStart(); \
	setmemoryleakfrequency(truecount, falsecount); \
	testfunc; \
	AssertAllocatedNumEqual(expectcount, __FILE__, __LINE__); \
	allocTestEnd(); \
} while (0)

#endif /* MEMORY_DEBUG */

#endif /* __TEST_FRAMEWORK_H__ */



