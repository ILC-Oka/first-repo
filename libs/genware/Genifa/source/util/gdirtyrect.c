/*  2004.08.17 mod by ILC GEN2ALL-43 >> */
#include <gdirtyrect.h>

void GDRAddDirtyRect( GDirtyRect *pDirtyRect, GRect *pRefreshRect, int nDrawForce )
{
	int min_area = 2147483647;
	int min_a = 0;
	int min_i = 0,min_j = 0;
	GRect grMinUnion,grUnion;
	int i,j;
	int nAI,nAJ,nAC,nADiff ;
	int nRectLast = pDirtyRect->nRectLast;

	memcpy( &pDirtyRect->agrDirtyRect[nRectLast], pRefreshRect, sizeof(GRect) );

	pDirtyRect->anDirtyRectArea[nRectLast] = 
			(pDirtyRect->agrDirtyRect[nRectLast].nXmax - pDirtyRect->agrDirtyRect[nRectLast].nXmin + 1)*(pDirtyRect->agrDirtyRect[nRectLast].nYmax - pDirtyRect->agrDirtyRect[nRectLast].nYmin + 1);
	pDirtyRect->anDrawForce[nRectLast] = nDrawForce;
	if( nRectLast != GW_MAX_DIRTY_RECT_NUM ){
		pDirtyRect->nRectLast++;
		return;
	}

	for( i = 0; i < nRectLast; i++ ){
		for( j = i + 1; j < nRectLast + 1; j++ ){
			nAI = pDirtyRect->anDirtyRectArea[i];
			nAJ = pDirtyRect->anDirtyRectArea[j];

			GRUnionRect( &pDirtyRect->agrDirtyRect[i], &pDirtyRect->agrDirtyRect[j], &grUnion );
			nAC = (grUnion.nXmax - grUnion.nXmin + 1)*(grUnion.nYmax - grUnion.nYmin + 1);
			nADiff = nAC - (nAI + nAJ );
			if( nADiff < min_area ){
				min_a = nAC;
				min_area = nADiff;
				min_i = i;
				min_j = j;
				memcpy( &grMinUnion, &grUnion, sizeof(GRect) );
			}
		}
	}

	pDirtyRect->anDirtyRectArea[min_i] = min_a;
	memcpy( &pDirtyRect->agrDirtyRect[min_i], &grMinUnion, sizeof(GRect) );
	if( pDirtyRect->anDrawForce[min_i] == GW_REFRESH_BGNOERASE && pDirtyRect->anDrawForce[min_j] == GW_REFRESH_BGNOERASE ){
		pDirtyRect->anDrawForce[min_i] = GW_REFRESH_BGNOERASE;
	}else{
		pDirtyRect->anDrawForce[min_i] = GW_REFRESH_BGERASE;
	}
	if( min_j != nRectLast ){
		pDirtyRect->anDirtyRectArea[min_j] = pDirtyRect->anDirtyRectArea[nRectLast];
		memcpy( &pDirtyRect->agrDirtyRect[min_j], &pDirtyRect->agrDirtyRect[nRectLast], sizeof(GRect) );
		pDirtyRect->anDrawForce[min_j] = pDirtyRect->anDrawForce[nRectLast];
	}
}

void GDRRefreshDirtyRect( GDirtyRect *pDirtyRect )
{
	int i,j;
	GRect grUnion;
	int nAI,nAJ,nAC,nADiff ;
	int nRectLast = pDirtyRect->nRectLast;

	for( i = 0; i < nRectLast - 1; i++ ){
		for( j = i + 1; j < nRectLast;){
			nAI = pDirtyRect->anDirtyRectArea[i];
			nAJ = pDirtyRect->anDirtyRectArea[j];

			GRUnionRect( &pDirtyRect->agrDirtyRect[i], &pDirtyRect->agrDirtyRect[j], &grUnion );
			nAC = (grUnion.nXmax - grUnion.nXmin + 1)*(grUnion.nYmax - grUnion.nYmin + 1);
			nADiff = nAC - (nAI + nAJ );
			if( nADiff <= 0 ){
				pDirtyRect->anDirtyRectArea[i] = nAC;
				memcpy( &pDirtyRect->agrDirtyRect[i], &grUnion, sizeof(GRect) );
				if( pDirtyRect->anDrawForce[i] == GW_REFRESH_BGNOERASE && pDirtyRect->anDrawForce[j] == GW_REFRESH_BGNOERASE ){
					pDirtyRect->anDrawForce[i] = GW_REFRESH_BGNOERASE;
				}else{
					pDirtyRect->anDrawForce[i] = GW_REFRESH_BGERASE;
				}
				if( j != nRectLast-1 ){
					pDirtyRect->anDirtyRectArea[j] = pDirtyRect->anDirtyRectArea[nRectLast-1];
					memcpy( &pDirtyRect->agrDirtyRect[j], &pDirtyRect->agrDirtyRect[nRectLast-1], sizeof(GRect) );
					pDirtyRect->anDrawForce[j] = pDirtyRect->anDrawForce[nRectLast-1];
				}
				nRectLast--;
			}else{
				j++;
			}
		}
	}

	pDirtyRect->nRectLast = nRectLast;
}

void GDRClearDirtyRect( GDirtyRect *pDirtyRect )
{
	pDirtyRect->nRectLast = 0;
}

int GDRGetDirtyRectNum( GDirtyRect *pDirtyRect )
{
	return pDirtyRect->nRectLast;
}

GRect* GDRGetDirtyRect( GDirtyRect *pDirtyRect )
{
	return &pDirtyRect->agrDirtyRect[0];
}

void GDRDuplicateDirtyRect( GDirtyRect *pSrc, GDirtyRect *pDest )
{
	memcpy( pDest, pSrc, sizeof(GDirtyRect) );
}

int* GDRGetDrawForce( GDirtyRect *pDirtyRect )
{
	return &pDirtyRect->anDrawForce[0];
}
/*  2004.08.17 mod by ILC GEN2ALL-43 << */
