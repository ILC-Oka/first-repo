// ============================================================================
// @(h) Genifa.cpp
/*
	INTACORE for OS-9
		SH-4の構造体境界問題対策処理
		Windows構造体(2Pack)のOS-9構造体へのコンバート
*/
/*KIMURA 2000/09/27 形状指定（ランプ）が正しく表示されない*/

/* XXX */

#include "IPSSCommonInclude.h"
#include "static_assert.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

typedef struct _disp_item_end{
	rect	bounds;
	short	nBitFld1;
	short	nBitFld2;
	short	nBitFld3;
	short color;
	short fill;
    union item_data data;
	struct dsp_item	*sub_item;
	struct dsp_item	*nxt_item;
	struct dsp_item	*last_item;
} disp_item_end;

/*********************************************************************/
void cpy_disp_item( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	dsp_item *pOS9 = (dsp_item *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->bounds, (void *)&pOrg[0], 18 );
	memcpy( (void *)&pOS9->data, (void *)&pOrg[18], 14 );
	memcpy( (void *)&pOS9->sub_item, (void *)&pOrg[32], 12 );
} /* dsp_item ( Size = 44 ) */


void cpy_item_data( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	dsp_item *pOS9 = (dsp_item *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)pOS9, (void *)&pOrg[0], 14 );
} /* item_data ( Size = 14 ) */

void cpy_poly_edit( void *pTo, void *pFrom )
{
	ASSERT(pTo != NULL);

	poly *pOS9 = (poly *)pTo;
	char *pOrg = (char *)pFrom;
	memcpy( (void *)&pOS9->num_pts, (void *)&pOrg[0], 2 );
	memcpy( (void *)&pOS9->bounds, (void *)&pOrg[6], 8 );
} /* poly ( Size = 14 ) */

/*********************************************************************/
/* ＳＨ－４用構造体に合わせて取出し */
short get_disp_item( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,44);/* XXX */
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,44,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_disp_item( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_item_data( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,14);/* XXX */
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,14,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_item_data( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

short get_poly( void *pTo, FILE *fp )
{
	char *pOrg;
	pOrg = (char *)calloc(1,14);/* XXX */
	if(pOrg == NULL) return( -1 );
	if ( IPSSfread_sh(pOrg,14,1,fp) != 1 ){
		free(pOrg);
		return( -2 );
	}

	cpy_poly_edit( (void *)pTo, (void *)pOrg );

	free( pOrg );
	return( 1 );
}

/*********************************************************************/
/* エンディアン変換 */
void chg_vect_head( void *pBuf )
{
	ASSERT(pBuf != NULL);

	vect_head		BufWk;
	memcpy( &BufWk, pBuf, sizeof(vect_head) );
	IPSSChgEndian16( &BufWk.id );
	IPSSChgEndian16( (short *)&BufWk.max_index );
	IPSSChgEndian32( &BufWk.next_free );
	IPSSChgEndian32( &BufWk.offset_table );
	memcpy( pBuf, &BufWk, sizeof(vect_head) );
}

void chg_point( void *pBuf )
{
	ASSERT(pBuf != NULL);

	point		BufWk;
	memcpy( &BufWk, pBuf, sizeof(point) );
	IPSSChgEndian16( &BufWk.X );
	IPSSChgEndian16( &BufWk.Y );
	memcpy( pBuf, &BufWk, sizeof(point) );
}

void chg_line( void *pBuf )
{
	ASSERT(pBuf != NULL);

	line		BufWk;
	memcpy( &BufWk, pBuf, sizeof(line) );
	IPSSChgEndian16( &BufWk.X1 );
	IPSSChgEndian16( &BufWk.Y1 );
	IPSSChgEndian16( &BufWk.X2 );
	IPSSChgEndian16( &BufWk.Y2 );
	memcpy( pBuf, &BufWk, sizeof(line) );
}

void chg_rect( void *pBuf )
{
	ASSERT(pBuf != NULL);

	rect		BufWk;
	memcpy( &BufWk, pBuf, sizeof(rect) );
	IPSSChgEndian16( &BufWk.Xmin );
	IPSSChgEndian16( &BufWk.Xmax );
	IPSSChgEndian16( &BufWk.Ymin );
	IPSSChgEndian16( &BufWk.Ymax );
	memcpy( pBuf, &BufWk, sizeof(rect) );
}

void chg_rrect( void *pBuf )
{
	ASSERT(pBuf != NULL);

	rrect		BufWk;
	memcpy( &BufWk, pBuf, sizeof(rrect) );
	IPSSChgEndian16( &BufWk.r.Xmin );
	IPSSChgEndian16( &BufWk.r.Xmax );
	IPSSChgEndian16( &BufWk.r.Ymin );
	IPSSChgEndian16( &BufWk.r.Ymax );
	IPSSChgEndian16( &BufWk.x );
	IPSSChgEndian16( &BufWk.y );
	IPSSChgEndian16( &BufWk.nType );
	memcpy( pBuf, &BufWk, sizeof(rrect) );
}

void chg_poly( void *pBuf )
{
	short		i;
	poly		BufWk;
	memcpy( &BufWk, pBuf, sizeof(poly) );
	IPSSChgEndian16( &BufWk.num_pts );
	IPSSChgEndian16( &BufWk.bounds.Xmin );
	IPSSChgEndian16( &BufWk.bounds.Xmax );
	IPSSChgEndian16( &BufWk.bounds.Ymin );
	IPSSChgEndian16( &BufWk.bounds.Ymax );
	memcpy( pBuf, &BufWk, sizeof(poly) );
}

void chg_rpoly_pt( void *pBuf )
{
	rpoly_pt		BufWk;
	char			*pcwk;
	memcpy( &BufWk, pBuf, sizeof(rpoly_pt) );
	chg_point( (void *)&BufWk.pt );
	chg_point( (void *)&BufWk.cpt1 );
	chg_point( (void *)&BufWk.cpt2 );
	pcwk = (char *)&BufWk.cpt2;
	pcwk += 4;
	IPSSChgEndian16( (short *)pcwk );
	memcpy( pBuf, &BufWk, sizeof(rpoly_pt) );
}

void chg_rpoly( void *pBuf )
{
	short		i;
	rpoly		BufWk;
	memcpy( &BufWk, pBuf, sizeof(rpoly) );
	IPSSChgEndian16( (short *)&BufWk );
	IPSSChgEndian16( &BufWk.bounds.Xmin );
	IPSSChgEndian16( &BufWk.bounds.Xmax );
	IPSSChgEndian16( &BufWk.bounds.Ymin );
	IPSSChgEndian16( &BufWk.bounds.Ymax );
	memcpy( pBuf, &BufWk, sizeof(rpoly) );
}

void chg_is_arc( void *pBuf )
{
	typedef struct is_arc SARC;
	SARC		BufWk;
	memcpy( &BufWk, pBuf, sizeof(SARC) );
	chg_rect( &BufWk.box );
	IPSSChgEndian16( &BufWk.bgn );
	IPSSChgEndian16( &BufWk.end );
	IPSSChgEndian16( &BufWk.no_pie );
	memcpy( pBuf, &BufWk, sizeof(SARC) );
}

void chg_is_str( void *pBuf )
{
	typedef struct is_str SSTR;
	SSTR		BufWk;
	memcpy( &BufWk, pBuf, sizeof(SSTR) );
	IPSSChgEndian16( &BufWk.font_num );
	IPSSChgEndian16( &BufWk.num_chars );
	IPSSChgEndian16( (short *)((&BufWk.num_chars)+2) );
	IPSSChgEndian16( &BufWk.point );
	memcpy( pBuf, &BufWk, sizeof(SSTR) );
}

void chg_item_data( void *pBuf, short nType )
{
	switch( nType ){
		case ARC:
			chg_is_arc( pBuf );
		    break;
		case RECT_:
			chg_rect( pBuf );
	       break;
		case RRECT:
			chg_rrect( pBuf );
			break;
		case DTEXT:
			chg_is_str( pBuf );
			break;
		case BMP_IMG:
			break;
		case LINE:
			chg_line( pBuf );
			break;
		case OVAL:
			chg_rect( pBuf );
			break;
		case IMAGE:
			break;
		case GRP_HEAD://♪
			{
			}
			break;
		default :
			break;
	}
}

void chg_disp_item( void *pBuf )
{
	short nwk;
	disp_item_end		BufWk;
	memcpy( &BufWk, pBuf, sizeof(disp_item) );
	chg_rect( &BufWk.bounds );
	IPSSChgEndian16( &BufWk.nBitFld1 );
	IPSSChgEndian16( &BufWk.nBitFld2 );
	IPSSChgEndian16( &BufWk.nBitFld3 );
	IPSSChgEndian16( &BufWk.color );
	IPSSChgEndian16( &BufWk.fill );
	nwk = BufWk.nBitFld1;
	nwk &= 0x00FF;
	chg_item_data( &BufWk.data, nwk );
	memcpy( pBuf, &BufWk, sizeof(disp_item) );
}

