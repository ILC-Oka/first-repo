



#define lllIIlIlII 0

#include "bi_types.h"


BI_VOID lIllIIllll(BI_INT32 x,BI_INT32 y,BI_INT16* IIllIlIIll,BI_INT32* 
IIIlIIlIlI)
{
  BI_INT32 a,IlIllIIIIl;
  if ((*IIIlIIlIlI>0)&&
	  (IIllIlIIll[(*IIIlIIlIlI-1)<<1]==x)&&
	  (IIllIlIIll[((*IIIlIIlIlI-1)<<1)+1]==y))
	  return;

	  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)x;
	  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)y;

	  if (*IIIlIIlIlI>1)
	  {
		a = IIllIlIIll[*IIIlIIlIlI<<1] - IIllIlIIll[(*IIIlIIlIlI-2)<<1];
		IlIllIIIIl = IIllIlIIll[(*IIIlIIlIlI<<1)+1] - IIllIlIIll[((*IIIlIIlIlI-2)<<1)+
1];
        if(a<0)a=-a;
        if(IlIllIIIIl<0)IlIllIIIIl=-IlIllIIIIl;
		if ((a<=1)&&(IlIllIIIIl<=1))
		{
		  IIllIlIIll[(*IIIlIIlIlI-1)<<1]= IIllIlIIll[*IIIlIIlIlI<<1];
		  IIllIlIIll[((*IIIlIIlIlI-1)<<1)+1]= IIllIlIIll[(*IIIlIIlIlI<<1)+1];
		  (*IIIlIIlIlI)--;
		}
	  } 
	  (*IIIlIIlIlI)++;
}

BI_VOID llllIlIlIll(BI_INT32 x1,BI_INT32 y1,BI_INT32 x2,BI_INT32 y2,BI_INT16* 
IIllIlIIll,BI_INT32* IIIlIIlIlI)
{
  BI_INT32 X, Y, DX,DY,lIlIIIlIll,IlllIllIIl,lIlIllIlIl,lllllIllll,len;
#if lllIIlIlII
  X=(x1+0x80)>>8;
  Y=(y1+0x80)>>8;
#else
  X=x1;
  Y=y1;
#endif
  lIllIIllll(X,Y,IIllIlIIll,IIIlIIlIlI);
#if lllIIlIlII
  DX=(x2-x1+0x80)>>8;
  DY=(y2-y1+0x80)>>8;
#else
  DX=x2-x1;
  DY=y2-y1;
#endif
  if (DX<0)
  {
	lIlIIIlIll=-1;
	DX=-DX;
  }
  else
    lIlIIIlIll=1;
  if (DY<0)
  {
    IlllIllIIl=-1;
    DY=-DY;
  }
  else
    IlllIllIIl=1;
  lIlIllIlIl=0;
  lllllIllll=0;
  if (DX<DY)
  {
    len=DY+0;
    while (lllllIllll<len)
    {
      Y=Y+IlllIllIIl;
	  lIlIllIlIl=lIlIllIlIl+DX;
      if (lIlIllIlIl>=DY)
      {
        X=X+lIlIIIlIll;
        lIlIllIlIl=lIlIllIlIl-DY;
	  }
      lIllIIllll(X,Y,IIllIlIIll,IIIlIIlIlI);
      lllllIllll++;
    }
  }
  else
  {
    len=DX+0;
    while (lllllIllll<len)
    {
	  X=X+lIlIIIlIll;
      lIlIllIlIl=lIlIllIlIl+DY;
      if (lIlIllIlIl>=DX)
      {
        Y=Y+IlllIllIIl;
		lIlIllIlIl=lIlIllIlIl-DX;
      }
	  lIllIIllll(X,Y,IIllIlIIll,IIIlIIlIlI);
      lllllIllll++;
	}
  }
}

BI_VOID IIlIllIIIll(BI_INT32 x1,BI_INT32 y1,BI_INT32 x2,BI_INT32 y2,BI_INT16* 
IIllIlIIll,BI_INT32* IIIlIIlIlI)
{
  int lllllIllll,IIlIIIlIIl,lIIlllIIIl,lIIIIlllII;
  int dx,dy,llIIlIIlll;

  if(x2-x1>0)
	  dx=x2-x1+1;
  else
	  dx=x1-x2+1;
  if(y2-y1>0)
	  dy=y2-y1+1;
  else
	  dy=y1-y2+1;

  if ((dx>5)&&(dy>5))
  	{llllIlIlIll(x1,y1,x2,y2,IIllIlIIll,IIIlIIlIlI); return;}

  if (dx<dy)
  {
    lllllIllll=dy/dx;
    IIlIIIlIIl=dy%dx;
    if (y1<y2)
      llIIlIIlll=1;
    else
      llIIlIIlll=-1;
    if (x1<x2)
    {
      for (lIIlllIIIl=x1;lIIlllIIIl<=x2;lIIlllIIIl++)
      {
        if (lIIlllIIIl<x1+IIlIIIlIIl)
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll+1);lIIIIlllII++)
        {
		  lIllIIllll(lIIlllIIIl,y1,IIllIlIIll,IIIlIIlIlI);
		  y1=y1+llIIlIIlll;
        }
        else
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll);lIIIIlllII++)
        {
          lIllIIllll(lIIlllIIIl,y1,IIllIlIIll,IIIlIIlIlI);
          y1=y1+llIIlIIlll;
        }
      }
    }
    else
    {
      for (lIIlllIIIl=x1;lIIlllIIIl>=x2;lIIlllIIIl--)
      {
        if (lIIlllIIIl>x1-IIlIIIlIIl)
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll+1);lIIIIlllII++)
        {
		  lIllIIllll(lIIlllIIIl,y1,IIllIlIIll,IIIlIIlIlI);
          y1=y1+llIIlIIlll;
        }
        else
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll);lIIIIlllII++)
        {
		  lIllIIllll(lIIlllIIIl,y1,IIllIlIIll,IIIlIIlIlI);
		  y1=y1+llIIlIIlll;
		}
	  }
	}

  }
  else
  {

	lllllIllll=dx/dy;
	IIlIIIlIIl=dx%dy;
	if (x1<x2)
	  llIIlIIlll=1;
	else
	  llIIlIIlll=-1;
	if (y1<y2)
	{
	  for (lIIlllIIIl=y1;lIIlllIIIl<=y2;lIIlllIIIl++)
	  {
		if (lIIlllIIIl<y1+IIlIIIlIIl)
		for (lIIIIlllII=0;lIIIIlllII<(lllllIllll+1);lIIIIlllII++)
		{
		  lIllIIllll(x1,lIIlllIIIl,IIllIlIIll,IIIlIIlIlI);
		  x1=x1+llIIlIIlll;
		}
		else
		for (lIIIIlllII=0;lIIIIlllII<(lllllIllll);lIIIIlllII++)
		{
		  lIllIIllll(x1,lIIlllIIIl,IIllIlIIll,IIIlIIlIlI);
		  x1=x1+llIIlIIlll;
		}
      }
    }
    else
    {
      for (lIIlllIIIl=y1;lIIlllIIIl>=y2;lIIlllIIIl--)
      {
        if (lIIlllIIIl>y1-IIlIIIlIIl)
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll+1);lIIIIlllII++)
        {
          lIllIIllll(x1,lIIlllIIIl,IIllIlIIll,IIIlIIlIlI);
          x1=x1+llIIlIIlll;
        }
        else
        for (lIIIIlllII=0;lIIIIlllII<(lllllIllll);lIIIIlllII++)
        {
		  lIllIIllll(x1,lIIlllIIIl,IIllIlIIll,IIIlIIlIlI);
		  x1=x1+llIIlIIlll;
		}
	  }
	}

  }
}




BI_VOID lIIIIlIIIl(BI_INT32 IlIlllIlIl,BI_INT32 lIIIIlIlIl,BI_INT32 IIIIlIIlIl,
BI_INT32 lllIllllll,BI_INT32 lIIIIIIlIl,BI_INT32 llIlIlIlIl,BI_INT16* IIllIlIIll
,BI_INT32* IIIlIIlIlI,BI_BYTE* IllIIIlIIIl)
{
  BI_INT16 *llIlIIIIll = (BI_INT16*)IllIIIlIIIl;
  BI_INT32 IlIllIlIII;
  BI_INT32 x1,y1,x2,y2,x3,y3,x4,y4,llIIllIIIl,IIIlllllll,IlIIlllIlI,IlllllIIIl;
  BI_INT32 a,IlIllIIIIl,x,y;
  BI_INT32 IIIllIlIlI,lllIlIlllI;

  *IIIlIIlIlI=0;
  if (((lllIllllll==-32768)&&(IIIIlIIlIl==0))&&(IlIlllIlIl==lIIIIIIlIl)){
      if(llIlIlIlIl>=lIIIIlIlIl){
#if lllIIlIlII
          IlIlllIlIl = (IlIlllIlIl+0x80)>>8;
          for(y1=(lIIIIlIlIl+0x80)>>8;y1<=((llIlIlIlIl+0x80)>>8);y1++)
#else
          for(y1=lIIIIlIlIl;y1<=llIlIlIlIl;y1++)
#endif
		  {
			  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlIlllIlIl;
			  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)y1;
			  (*IIIlIIlIlI)++;
          }
      }else{
#if lllIIlIlII
          IlIlllIlIl = (IlIlllIlIl+0x80)>>8;
          for(y1=(llIlIlIlIl+0x80)>>8;y1<=((lIIIIlIlIl+0x80)>>8);y1++)
#else
          for(y1=llIlIlIlIl;y1<=lIIIIlIlIl;y1++)
#endif
		  {
			  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlIlllIlIl;
			  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)y1;
			  (*IIIlIIlIlI)++;
          }
	  }
      return;
  }else if(((lllIllllll==-32768)&&(IIIIlIIlIl==0))&&(lIIIIlIlIl==llIlIlIlIl)){
      if(lIIIIIIlIl>=IlIlllIlIl){
#if lllIIlIlII
          lIIIIlIlIl = (lIIIIlIlIl+0x80)>>8;
          for(x1=(IlIlllIlIl+0x80)>>8;x1<=((lIIIIIIlIl+0x80)>>8);x1++)
#else
          for(x1=IlIlllIlIl;x1<=lIIIIIIlIl;x1++)
#endif          
		  {
			  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)x1;
			  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lIIIIlIlIl;
			  (*IIIlIIlIlI)++;
          }
      }else{
#if lllIIlIlII
          lIIIIlIlIl = (lIIIIlIlIl+0x80)>>8;
          for(x1=(lIIIIIIlIl+0x80)>>8;x1<=((IlIlllIlIl+0x80)>>8);x1++)
#else
          for(x1=lIIIIIIlIl;x1<=IlIlllIlIl;x1++)
#endif          
		  {
			  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)x1;
			  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lIIIIlIlIl;
			  (*IIIlIIlIlI)++;
          }
      }
      return;
  }else if ((lllIllllll==-32768)&&(IIIIlIIlIl==0)){
	  IIlIllIIIll(IlIlllIlIl,lIIIIlIlIl,lIIIIIIlIl,llIlIlIlIl,IIllIlIIll,IIIlIIlIlI
);
      return;
  }

#if lllIIlIlII
  IIllIlIIll[*IIIlIIlIlI<<1]=(IlIlllIlIl+0x80)>>8;
  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(lIIIIlIlIl+0x80)>>8;
#else
  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)IlIlllIlIl;
  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)lIIIIlIlIl;
#endif
  (*IIIlIIlIlI)++;
  if (((IlIlllIlIl-lIIIIIIlIl)==0)&&((lIIIIlIlIl-llIlIlIlIl)==0))
    return;

#if lllIIlIlII
  IIIllIlIlI=0;
  if (IlIlllIlIl>lIIIIIIlIl)
    IIIllIlIlI=1;
  lllIlIlllI=0;
  if (lIIIIlIlIl>llIlIlIlIl)
    lllIlIlllI=1;
#else
  IIIllIlIlI=0;
  if (IlIlllIlIl>lIIIIIIlIl)
    IIIllIlIlI=1;
  lllIlIlllI=0;
  if (lIIIIlIlIl>llIlIlIlIl)
    lllIlIlllI=1;
#endif

  IlIllIlIII=0;
#if lllIIlIlII
  llIlIIIIll[IlIllIlIII*6  ]=(BI_INT16)(IlIlllIlIl);
  llIlIIIIll[IlIllIlIII*6+1]=(BI_INT16)(lIIIIlIlIl);
  llIlIIIIll[IlIllIlIII*6+2]=(BI_INT16)(IIIIlIIlIl);
  llIlIIIIll[IlIllIlIII*6+3]=(BI_INT16)(lllIllllll);
  llIlIIIIll[IlIllIlIII*6+4]=(BI_INT16)(lIIIIIIlIl);
  llIlIIIIll[IlIllIlIII*6+5]=(BI_INT16)(llIlIlIlIl);
#else
  llIlIIIIll[IlIllIlIII*6  ]=(BI_INT16)(IlIlllIlIl<<4);
  llIlIIIIll[IlIllIlIII*6+1]=(BI_INT16)(lIIIIlIlIl<<4);
  llIlIIIIll[IlIllIlIII*6+2]=(BI_INT16)(IIIIlIIlIl<<4);
  llIlIIIIll[IlIllIlIII*6+3]=(BI_INT16)(lllIllllll<<4);
  llIlIIIIll[IlIllIlIII*6+4]=(BI_INT16)(lIIIIIIlIl<<4);
  llIlIIIIll[IlIllIlIII*6+5]=(BI_INT16)(llIlIlIlIl<<4);
#endif
  IlIllIlIII++;
  while (IlIllIlIII!=0)
  {
	  IlIllIlIII--;
	  
	  x1=llIlIIIIll[IlIllIlIII*6  ];
	  y1=llIlIIIIll[IlIllIlIII*6+1];
	  x2=llIlIIIIll[IlIllIlIII*6+2];
	  y2=llIlIIIIll[IlIllIlIII*6+3];
	  x3=llIlIIIIll[IlIllIlIII*6+4];
	  y3=llIlIIIIll[IlIllIlIII*6+5];

	  a = x3-x1;
      if(a < 0) a = -a;
      IlIllIIIIl = y3-y1;
      if(IlIllIIIIl < 0) IlIllIIIIl = -IlIllIIIIl;
#if lllIIlIlII
      if ((a>=16)||(IlIllIIIIl>=16))
#else
      if ((a>=16)||(IlIllIIIIl>=16))
#endif
      {
          x4=(x1+x2+1)>>1;
          y4=(y1+y2+1)>>1;
          llIIllIIIl=(x3+x2+1)>>1;
          IIIlllllll=(y3+y2+1)>>1;
          IlIIlllIlI=(x4+llIIllIIIl+1)>>1;
		  IlllllIIIl=(y4+IIIlllllll+1)>>1;
		  llIlIIIIll[IlIllIlIII*6  ]=(BI_INT16)IlIIlllIlI;
		  llIlIIIIll[IlIllIlIII*6+1]=(BI_INT16)IlllllIIIl;
		  llIlIIIIll[IlIllIlIII*6+2]=(BI_INT16)llIIllIIIl;
		  llIlIIIIll[IlIllIlIII*6+3]=(BI_INT16)IIIlllllll;
		  llIlIIIIll[IlIllIlIII*6+4]=(BI_INT16)x3;
		  llIlIIIIll[IlIllIlIII*6+5]=(BI_INT16)y3;
		  IlIllIlIII++;
		  llIlIIIIll[IlIllIlIII*6  ]=(BI_INT16)x1;
		  llIlIIIIll[IlIllIlIII*6+1]=(BI_INT16)y1;
		  llIlIIIIll[IlIllIlIII*6+2]=(BI_INT16)x4;
		  llIlIIIIll[IlIllIlIII*6+3]=(BI_INT16)y4;
		  llIlIIIIll[IlIllIlIII*6+4]=(BI_INT16)IlIIlllIlI;
		  llIlIIIIll[IlIllIlIII*6+5]=(BI_INT16)IlllllIIIl;
          IlIllIlIII++;
      }else{
          
		  
#if lllIIlIlII
          x = (x3+0x80-IIIllIlIlI)>>8;
          y = (y3+0x80-lllIlIlllI)>>8;
#else
          x = (x3+8-IIIllIlIlI)>>4;
          y = (y3+8-lllIlIlllI)>>4;
#endif
		  if(!((IIllIlIIll[(*IIIlIIlIlI-1)<<1]==x)&&
			   (IIllIlIIll[((*IIIlIIlIlI-1)<<1)+1]==y)))
		  {
			  IIllIlIIll[*IIIlIIlIlI<<1]=(BI_INT16)x;
			  IIllIlIIll[(*IIIlIIlIlI<<1)+1]=(BI_INT16)y;

			  if (*IIIlIIlIlI>1)
			  {
				a = IIllIlIIll[*IIIlIIlIlI<<1]-IIllIlIIll[(*IIIlIIlIlI-2)<<1];
				IlIllIIIIl = IIllIlIIll[(*IIIlIIlIlI<<1)+1]-IIllIlIIll[((*IIIlIIlIlI-2)<<1)+
1];
				if(a<0)a=-a;
				if(IlIllIIIIl<0)IlIllIIIIl=-IlIllIIIIl;
				if ((a<=1)&&(IlIllIIIIl<=1))
				{
				  IIllIlIIll[(*IIIlIIlIlI-1)<<1]=IIllIlIIll[*IIIlIIlIlI<<1];
                  IIllIlIIll[((*IIIlIIlIlI-1)<<1)+1]=IIllIlIIll[(*IIIlIIlIlI<<1)
+1];
				  (*IIIlIIlIlI)--;
                }
			  }
			  (*IIIlIIlIlI)++;
          }
      }
  }
}



