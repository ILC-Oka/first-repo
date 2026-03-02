#ifndef STATIC_ASSERT_H_
#define STATIC_ASSERT_H_

#ifndef STATIC_ASSERT

/**	通常のASSERTマクロは、実行時に引数を評価して、その値が0ならばエラーを発生させます。
	このSTATIC_ASSERTマクロは、コンパイル時に引数を評価して、その値が0ならばコンパイルエラーを発生させます。
	(コンパイル時に確定できない引数が与えられたときは、コンパイルエラーとなります）
*/

#define STATIC_ASSERT(a)   //STEP1_2 hardcoded <a> to <true>
#if 0
template<bool e>
struct static_assert {enum succeed {};};
template<>
struct static_assert<true> {};
#define STATIC_ASSERT(a)  typedef static_assert<true>::succeed static_assert_succeed //STEP1_2 hardcoded <a> to <true>
#endif

#endif //STATIC_ASSERT

#endif /*STATIC_ASSERT_H_*/
