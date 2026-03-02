#ifndef COMPARISON_H_
#define COMPARISON_H_


//実装補助
#define __MEMBER_LESS_IMPL(a) \
	if(a < rhs.a) \
		return true; \
	else if(rhs.a < a) \
		return false;
	//a==rhs.aのときのみ、次の変数の比較を行う


#define __MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	if(ca) {__MEMBER_LESS_IMPL(a);}



/**	比較関数opertor<(rhs), Less(rhs)をメンバ関数として実装するとき、その中身を書いてくれるマクロ
	・比較対象とするオブジェクトは、rhsという名前で定義されているものとします。
	・比較対象とするメンバ変数の型には、operator<が定義されているものとします。
	@param[in] a,b,c,... 比較対象とするメンバ変数
*/
#define MEMBER_LESS_IMPL1(a) \
	return a < rhs.a

#define MEMBER_LESS_IMPL2(a,b) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL1(b)

#define MEMBER_LESS_IMPL3(a,b,c) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL2(b,c)

#define MEMBER_LESS_IMPL4(a,b,c,d) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL3(b,c,d)

#define MEMBER_LESS_IMPL5(a,b,c,d,e) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL4(b,c,d,e)

#define MEMBER_LESS_IMPL6(a,b,c,d,e,f) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL5(b,c,d,e,f)

#define MEMBER_LESS_IMPL7(a,b,c,d,e,f,g) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL6(b,c,d,e,f,g)

#define MEMBER_LESS_IMPL8(a,b,c,d,e,f,g,h) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL7(b,c,d,e,f,g,h)

#define MEMBER_LESS_IMPL9(a,b,c,d,e,f,g,h,i) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL8(b,c,d,e,f,g,h,i)

#define MEMBER_LESS_IMPL10(a,b,c,d,e,f,g,h,i,j) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL9(b,c,d,e,f,g,h,i,j)

#define MEMBER_LESS_IMPL11(a,b,c,d,e,f,g,h,i,j,k) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL10(b,c,d,e,f,g,h,i,j,k)

#define MEMBER_LESS_IMPL12(a,b,c,d,e,f,g,h,i,j,k,l) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL11(b,c,d,e,f,g,h,i,j,k,l)

#define MEMBER_LESS_IMPL13(a,b,c,d,e,f,g,h,i,j,k,l,m) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL12(b,c,d,e,f,g,h,i,j,k,l,m)

#define MEMBER_LESS_IMPL14(a,b,c,d,e,f,g,h,i,j,k,l,m,n) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL13(b,c,d,e,f,g,h,i,j,k,l,m,n)

#define MEMBER_LESS_IMPL15(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL14(b,c,d,e,f,g,h,i,j,k,l,m,n,o)

#define MEMBER_LESS_IMPL16(a,b,c,d,e,f,g,h,i,j,k,l,m,n,o,p) \
	__MEMBER_LESS_IMPL(a); \
	MEMBER_LESS_IMPL15(b,c,d,e,f,g,h,i,j,k,l,m,n,o,p)



/**	比較関数opertor<(rhs), Less(rhs)をメンバ関数として実装するとき、その中身を書いてくれるマクロ
	・比較対象とするオブジェクトは、rhsという名前で定義されているものとします。
	・比較対象とするメンバ変数の型には、operator<が定義されているものとします。
	@param[in] a,b,c,...	比較対象とするメンバ変数
	@param[in] ca,cb,cc,... 各メンバ変数を比較対象とする条件(trueのときに比較対象とする)
*/
#define MEMBER_LESS_IMPL_WITH_COND1(a,ca) \
	if(ca) \
	{ \
		return a < rhs.a; \
	} \
	return false;

#define MEMBER_LESS_IMPL_WITH_COND2(a,ca,b,cb) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND1(b,cb)

#define MEMBER_LESS_IMPL_WITH_COND3(a,ca,b,cb,c,cc) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND2(b,cb,c,cc)

#define MEMBER_LESS_IMPL_WITH_COND4(a,ca,b,cb,c,cc,d,cd) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND3(b,cb,c,cc,d,cd)

#define MEMBER_LESS_IMPL_WITH_COND5(a,ca,b,cb,c,cc,d,cd,e,ce) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND4(b,cb,c,cc,d,cd,e,ce)

#define MEMBER_LESS_IMPL_WITH_COND6(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND5(b,cb,c,cc,d,cd,e,ce,f,cf)

#define MEMBER_LESS_IMPL_WITH_COND7(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND6(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg)

#define MEMBER_LESS_IMPL_WITH_COND8(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND7(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch)

#define MEMBER_LESS_IMPL_WITH_COND9(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND8(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci)

#define MEMBER_LESS_IMPL_WITH_COND10(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND9(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj)

#define MEMBER_LESS_IMPL_WITH_COND11(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND10(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck)

#define MEMBER_LESS_IMPL_WITH_COND12(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND11(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl)

#define MEMBER_LESS_IMPL_WITH_COND13(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND12(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm)

#define MEMBER_LESS_IMPL_WITH_COND14(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND13(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn)

#define MEMBER_LESS_IMPL_WITH_COND15(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn,o,co) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND14(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn,o,co)

#define MEMBER_LESS_IMPL_WITH_COND16(a,ca,b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn,o,co,p,cp) \
	__MEMBER_LESS_IMPL_WITH_COND(a,ca) \
	MEMBER_LESS_IMPL_WITH_COND15(b,cb,c,cc,d,cd,e,ce,f,cf,g,cg,h,ch,i,ci,j,cj,k,ck,l,cl,m,cm,n,cn,o,co,p,cp)





/**	operator==とoperator<から、!=,>,<=,>=を生成するマクロ
*/
#define DEFINE_MEMBER_COMPARISONS \
	inline bool operator!=(const CNSAddress& rhs) const {return *this == rhs;} \
	inline bool operator> (const CNSAddress& rhs) const {return rhs < *this;} \
	inline bool operator<=(const CNSAddress& rhs) const {return !(*this > rhs);} \
	inline bool operator>=(const CNSAddress& rhs) const {return !(*this < rhs);}


#endif /*COMPARISON_H_*/
