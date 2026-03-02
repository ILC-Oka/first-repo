#include "runv3commoninclude.h"
#include "t_buzzer.h"
#include <errno.h>
#include<fcntl.h>


#define EXPORT_GPIO "/sys/class/gpio/export"
#define GPIO_DIRECTION "/sys/class/gpio/gpio55/direction"
#define BUZ_OP "/sys/class/gpio/gpio55/value"

#define BUZ_ON 1
#define BUZ_ONOFF 2
#define BUZ_OFF 3
#define BUZ_TOUCH 4
#define BUZ_LONG 5
#define BUZ_SHORT 6

#ifdef DMALLOC
#include "dmalloc.h"
#endif
sem_t *semphore;
buz_control *ptr;
void buz_TOUCH() {
	if (ptr->sync == 0)
	{
		//printf("nvs80_buz_touch+++++++++++++return\n");
		return ;
	}
	//printf("nvs80_buz_touch+++++++++++++\n");
	ptr->st = BUZ_TOUCH;
	sem_post(semphore);

}
void buz_ON() {
	
	ptr->st = BUZ_ON;
	sem_post(semphore);
}
void buz_SHORT() {
	ptr->st = BUZ_SHORT;
	sem_post(semphore);
}

void buz_LONG() {
	ptr->st = BUZ_LONG;
	sem_post(semphore);
}

void buz_OFF() {
	ptr->st = BUZ_OFF;
	sem_post(semphore);

}

void buz_term() {
	return;
}

void buz_init() {

	error_code	ec;

	mh_com *pmod_head_buzzer=NULL;
	int res;
	char *	pmname =  "SHM_BUZZER";
	static void *	pmod_exec = NULL;
	u_int16			attr_rev = mkattrevs(MA_REENT,1);		// ｱﾄﾘﾋﾞｭｰﾄ/ﾘﾋﾞｼﾞｮﾝ用
	u_int16			type_lang = mktypelang(MT_DATA,ML_ANY);

semphore=sem_open("BUZ_SEMA",O_CREAT);
ec = _os_link(&pmname, &pmod_head_buzzer, &pmod_exec, &type_lang, &attr_rev);

if( ec != SUCCESS ) {
	printf("cannot open sharedmem------------>\n");
			return( NULL );

		}
ptr=(buz_control *)pmod_exec;
ptr->sync = 1;
	FILE *fp_buz = NULL;
	fp_buz = fopen(EXPORT_GPIO, "w");    //request the gpio 55 from kernel
	if (fp_buz == NULL) {
		printf("fopen failed for %s, errno = %d\n", EXPORT_GPIO, errno);
	} else {
		const char gpioNo[3] = "55";
		printf("fopen succeeded for %s\n", EXPORT_GPIO);
		fwrite(gpioNo, sizeof(gpioNo), strlen(gpioNo), fp_buz);
		fclose(fp_buz);
	}

	fp_buz = fopen(GPIO_DIRECTION, "w");
	if (fp_buz == NULL) {
		printf("fopen failed for %s, errno = %d\n", GPIO_DIRECTION, errno);
	} else {
		printf("fopen succeeded for %s\n", GPIO_DIRECTION); //making gpio 55 output pin
		fwrite("out", sizeof("out"), 3, fp_buz);
		fclose(fp_buz);
	}


}

short pop_graphics(AGSWINDOW_SYS *agsGS) {
	agswindowLIST *p;
	agswindow *pa;

	ASSERT(agsGS != NULL);

	if (agsGS->pagsList == NULL) {
		ags_error(agsGS, NO_PUSHED_GFX);
		return (0);
	}

	agsGS->agsUser = agsGS->pagsList->agsX;
	p = agsGS->pagsList;
	agsGS->pagsList = p->agsLast;
	free(p);

	/* 復元 */
	pa = &agsGS->agsUser;
	drawing_mode(agsGS, pa->penmode); /*	ラスタオペレーション	*/
	pen_color(agsGS, pa->fcol); /*	ペン色(前景色)			*/
	back_color(agsGS, pa->bcol); /*	背景色					*/
	pen_join(agsGS, pa->penjoin); /*	線接続					*/
	pen_dash(agsGS, pa->pendash); /*	線種類					*/
	pen_size(agsGS, pa->pensize.X, pa->pensize.Y); /*ペンのサイズ			*/
	move_to(agsGS, pa->penloc.X, pa->penloc.Y); /*	ペンの移動				*/

	if (pa->virtmode == 1) {
		clip_rect2(agsGS, &pa->rectClip);
		set_virtual(agsGS);
	} else {
		set_local(agsGS);
		clip_rect2(agsGS, &pa->rectClip); /*	クリップのセット		*/
	}

	return (1);
}

short pop_graphics2(AGSWINDOW_SYS *agsGS) {
	agswindowLIST *p;
	agswindow *pa;

	ASSERT(agsGS != NULL);

	agsGS->agsUser = agsGS->pagsList->agsX;
	p = agsGS->pagsList;
	agsGS->pagsList = p->agsLast;
	free(p);

	/* 復元 */
	pa = &agsGS->agsUser;
	drawing_mode(agsGS, pa->penmode); /*	ラスタオペレーション	*/
	pen_color(agsGS, pa->fcol); /*	ペン色(前景色)			*/
	back_color(agsGS, pa->bcol); /*	背景色					*/
	pen_join(agsGS, pa->penjoin); /*	線接続					*/
	pen_dash(agsGS, pa->pendash); /*	線種類					*/
	pen_size(agsGS, pa->pensize.X, pa->pensize.Y); /*ペンのサイズ			*/
	move_to(agsGS, pa->penloc.X, pa->penloc.Y);/*	ペンの移動				*/

/// todo 1.
//	set_font(agsGS, pa->font_num);				/*	フォントのセット		*/
//	textalign(agsGS, pa->txalign);				/*	テキストアライン		*/

	/* locslrectとvirtrectのズレを修正[右下座標は先頭＋幅(高さ)-1)]で求める */
	xw::Rect rect;
	agsGS->win.GetRect(rect);
	set_rect(&pa->localrect, 0, 0, rect.width - 1, rect.height - 1);
	/*
	 /// クリップ領域の更新 (物理座標対応) '98/01/22
	 */
	set_rect(&pa->cliprect, agsGS->agsUser.localorigin.X,
			agsGS->agsUser.localorigin.Y,
			agsGS->agsUser.localorigin.X + agsGS->rectClient.Xmax,
			agsGS->agsUser.localorigin.Y + agsGS->rectClient.Ymax);

	if (pa->virtmode == 1) {
		set_local(agsGS);
		clip_rect(agsGS, &pa->cliprect); /*	クリップのセット		*/
		set_virtual(agsGS);
	} else {
		set_local(agsGS);
		clip_rect(agsGS, &pa->cliprect); /*	クリップのセット		*/
	}

	return (1);
}


