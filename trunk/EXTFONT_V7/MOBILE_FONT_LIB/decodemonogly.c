





#include "platform.h"
#include "bi_lib.h"

#define IIIllIllIl



BI_INT32 lIllllllllI(PTArVarGlobalAll pp, BI_INT32 lllllIllll,BI_UBYTE *
IlIllllIII,BI_UBYTE *GLfontdata)
{
	BI_INT32 IIllllIIIl;
	BI_INT32 IIIllIIIII;
	BI_UBYTE lIIlIlIIll,lIIIlIllll,IllllIlIII;
	BI_UBYTE IlIIllIlIl,IlllIIIlII,lIlllIIIII,IlIlllIlIl,lIIIIlIlIl,lIIIIIIlIl,
llIlIlIlIl;
	BI_UBYTE IIIIlIIlIl=0;
	BI_UBYTE lllIllllll=0;
	BI_INT32 IIlIIIlIIl,IlllIIIIII,lIIIllIllI;
	BI_UBYTE IIlllllIIl=0;
	BI_INT16 IlIIllllIl,lIlIIlIIlll;
	BI_INT32  IlIIIlllll;
	BI_INT16 IIIIlllllI;
	BI_UBYTE lIllIIIlII[10];

	
    BI_INT32 lIIIIllIll;
    BI_INT32 lIIIIIlllIl;
    BI_INT32 IIIllIIIlII;
    BI_INT32 IIIlIIIlIII;
#ifdef IIIllIllIl
#if FOR_ROM_POINTER_ACCESS
    BI_UBYTE *llIIIllllI;
#else
    BI_UBYTE llIIIllllI[1024];
#endif
#endif

    IIIllIIIII=0;
 
    pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+0), 4, (BI_VOID*)lIllIIIlII);
    lIIIIllIll=(BI_INT32)ConvertDWORD((BI_UBYTE*)lIllIIIlII);
    if ((lIIIIllIll&0x80000000)!=0)
    {
      BI_UBYTE buffer[8];
      pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,((BI_INT32)GLfontdata)+8, 8, (BI_VOID*)buffer);

      lIIIIllIll=(BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[4]);
      lIIIIIlllIl=1<<lIIIIllIll;
	  
	  IIIlIIIlIII=(BI_INT32)ConvertDWORD((BI_UBYTE*)&buffer[0]);
      IIIllIIIlII=(*(BI_INT32*)&IIIlIIIlIII)/lIIIIIlllIl+1;
	  
      pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(((BI_INT32)GLfontdata)+16+((lllllIllll>>lIIIIllIll)<<2))
, 4, (BI_VOID*)lIllIIIlII);
      IlIIIlllll=(BI_INT32)ConvertDWORD((BI_UBYTE*)lIllIIIlII);
      pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(((BI_INT32)GLfontdata)+16+(IIIllIIIlII<<2)+(lllllIllll<<
1)), 4, (BI_VOID*)lIllIIIlII);
      IIIIlllllI=(BI_INT16)(BI_INT32)ConvertDWORD((BI_UBYTE*)lIllIIIlII);
    }
    else
    {
	pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(((BI_INT32)GLfontdata)+12+(lllllIllll>>7)*4), 4, (BI_VOID*)lIllIIIlII)
;
	IlIIIlllll=(BI_INT32)ConvertDWORD((BI_UBYTE*)lIllIIIlII);
	
	pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(((BI_INT32)GLfontdata)+12+1024*2+lllllIllll*2), 2, (BI_VOID*)
lIllIIIlII);
	IIIIlllllI=(BI_INT16)ConvertWORD((BI_UBYTE*)lIllIIIlII);
    }


	
	IIllllIIIl=(IlIIIlllll)+(IIIIlllllI&0x1fff);
	IlIIllllIl=(BI_INT16)(IIIIlllllI&0xc000);
	lIlIIlIIlll=(BI_INT16)(IIIIlllllI&0x2000);


#ifdef IIIllIllIl
#if FOR_ROM_POINTER_ACCESS
	pp->BI_Internal->GetDataFuncs->GetDataDirect(pp->BI_Internal->GetDataFuncs->
Instance,(((BI_INT32)GLfontdata)+IIllllIIIl), 512, (BI_VOID**)&llIIIllllI);
#else
	pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(((BI_INT32)GLfontdata)+IIllllIIIl), 512, (BI_VOID*)llIIIllllI);
#endif
        IIllllIIIl=0;
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
#else
	pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(((BI_INT32)GLfontdata)+IIllllIIIl), 3, (BI_VOID*)lIllIIIlII);
	IIllllIIIl+=3;
#endif

	lIIlIlIIll=lIllIIIlII[0];
	lIIIlIllll=lIllIIIlII[1];
	lIlllIIIII=lIllIIIlII[2];
	IlIIllIlIl=(BI_UBYTE)((lIlllIIIII>>2)&0xf);
	
	if (IlIIllIlIl==0)
	{
		IlIllllIII[IIIllIIIII++]=lIIlIlIIll;
		IlIllllIII[IIIllIIIII++]=lIIIlIllll;
		IlIllllIII[IIIllIIIII++]=(BI_UBYTE)(lIlllIIIII&1); 
		IlIllllIII[IIIllIIIII++]=IlIIllIlIl;
		return IIIllIIIII;
	}

	if (lIlIIlIIlll==0)
		IlllIIIlII=1;
	else
		IlllIIIlII=2;
	if (IlIIllIlIl==0xf)
	{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
		pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
		IIllllIIIl++;
#endif
		IlIIllIlIl=lIllIIIlII[0];
	}

    IllllIlIII=(BI_UBYTE)((lIlllIIIII>>6)&0x3);
    lIlllIIIII=(BI_UBYTE)(lIlllIIIII&3);

    IlIllllIII[IIIllIIIII++]=lIIlIlIIll;
    IlIllllIII[IIIllIIIII++]=lIIIlIllll;
    IlIllllIII[IIIllIIIII++]=(BI_UBYTE)(lIlllIIIII&1); 
    IlIllllIII[IIIllIIIII++]=IlIIllIlIl;
    IlIllllIII[IIIllIIIII++]=IlllIIIlII;
	
    if (IllllIlIII==3)
    {
		IlIlllIlIl=lIIlIlIIll;
		lIIIIlIlIl=lIIIlIllll;
    }
    else if (IllllIlIII==2)
    {
		IlIlllIlIl=lIIlIlIIll;
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
		pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
		IIllllIIIl++;
#endif                
		lIIIIlIlIl=lIllIIIlII[0];
    }
    else if (IllllIlIII==1)
    {
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
		pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
		IIllllIIIl++;
#endif
		IlIlllIlIl=lIllIIIlII[0];
		lIIIIlIlIl=lIIIlIllll;
    }
    else
    {
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
#else
		pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs->
Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 2, (BI_VOID*)lIllIIIlII);
		IIllllIIIl+=2;
#endif
		IlIlllIlIl=lIllIIIlII[0];
		lIIIIlIlIl=lIllIIIlII[1];
    }
	
    if ((lIlllIIIII&2)!=0)
    {
		IIIIlIIlIl=0;
		lllIllllll=0xff;
		if (IlIIllllIl==(BI_INT16)(BI_UINT16)0xc000)
		{
			lIIIIIIlIl=IlIlllIlIl;
			llIlIlIlIl=lIIIIlIlIl;
		}
		else if (IlIIllllIl==(BI_INT16)(BI_UINT16)0x8000)
		{
			lIIIIIIlIl=IlIlllIlIl;
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
			IIllllIIIl++;
#endif
			llIlIlIlIl=lIllIIIlII[0];
		}
		else if (IlIIllllIl==(BI_INT16)0x4000)
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
			IIllllIIIl++;
#endif
			lIIIIIIlIl=lIllIIIlII[0];
			llIlIlIlIl=lIIIIlIlIl;
		}
		else
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 2, (BI_VOID*)lIllIIIlII);
			IIllllIIIl+=2;
#endif
			lIIIIIIlIl=lIllIIIlII[0];
			llIlIlIlIl=lIllIIIlII[1];
		}

	}
	else
	{
		if (IlIIllllIl==0)
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[3]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 4, (BI_VOID*)lIllIIIlII);
			IIllllIIIl+=4;
#endif
			IIIIlIIlIl=lIllIIIlII[0];
			lllIllllll=lIllIIIlII[1];
			lIIIIIIlIl=lIllIIIlII[2];
			llIlIlIlIl=lIllIIIlII[3];
		}
		else
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)lIllIIIlII);
			IIllllIIIl+=3;
#endif
			IIlllllIIl=lIllIIIlII[0];
			lIIIIIIlIl=lIllIIIlII[1];
			llIlIlIlIl=lIllIIIlII[2];
			
			IIIIlIIlIl=(BI_UBYTE)( (((BI_UINT16 )IlIlllIlIl+(BI_UINT16 )lIIIIIIlIl)>>1)-(
((IIlllllIIl>>4)&0xf)-7) );
			lllIllllll=(BI_UBYTE)( (((BI_UINT16 )lIIIIlIlIl+(BI_UINT16 )llIlIlIlIl)>>1)-(
(IIlllllIIl&0xf)-7) );
		}
		
	}

    IlIllllIII[IIIllIIIII++]=IlIlllIlIl;
    IlIllllIII[IIIllIIIII++]=lIIIIlIlIl;
    IlIllllIII[IIIllIIIII++]=IIIIlIIlIl;
    IlIllllIII[IIIllIIIII++]=lllIllllll;
    IlIllllIII[IIIllIIIII++]=lIIIIIIlIl;
    IlIllllIII[IIIllIIIII++]=llIlIlIlIl;

    for (IIlIIIlIIl=0;IIlIIIlIIl<IlIIllIlIl;IIlIIIlIIl++)
    {
		if ((IIlIIIlIIl==0)&&(lIlIIlIIlll==0))
			continue;
		else if (IIlIIIlIIl==0)
		{

#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
			if ( (lIllIIIlII[0]==(BI_UBYTE)0xff) && (lIllIIIlII[1]==(BI_UBYTE)0xff) )
			{
				IlllIIIlII=lIllIIIlII[2];
			}
			else
			{
				IIllllIIIl-=3;
				IlllIIIlII=lIllIIIlII[0];
				IlllIIIlII=(BI_UBYTE)((IlllIIIlII>>4)&0xf);
			}
			IlIllllIII[IIIllIIIII-7]=(BI_UBYTE)(IlllIIIlII+1);
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)lIllIIIlII);
			if ( (lIllIIIlII[0]==(BI_UBYTE)0xff) && (lIllIIIlII[1]==(BI_UBYTE)0xff) )
			{
				IIllllIIIl+=3;
				IlllIIIlII=lIllIIIlII[2];
			}
			else
			{
				IlllIIIlII=lIllIIIlII[0];
				IlllIIIlII=(IlllIIIlII>>4)&0xf;
			}
			IlIllllIII[IIIllIIIII-7]=IlllIIIlII+1;
#endif
			}
		else
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
			if ( (lIllIIIlII[0]==(BI_UBYTE)0xff) && (lIllIIIlII[1]==(BI_UBYTE)0xff) )
        	{
				IlllIIIlII=lIllIIIlII[2];
		}
		else
		{
				IIllllIIIl-=3;
				IlllIIIlII=lIllIIIlII[0];
				IlllIIIlII=(BI_UBYTE)((IlllIIIlII>>4)&0xf);
			}
			IlIllllIII[IIIllIIIII++]=IlllIIIlII;
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)lIllIIIlII);
			if ( (lIllIIIlII[0]==(BI_UBYTE)0xff) && (lIllIIIlII[1]==(BI_UBYTE)0xff) )
        	{
				IIllllIIIl+=3;
				IlllIIIlII=lIllIIIlII[2];
			}
			else  
			{
				IlllIIIlII=lIllIIIlII[0];
				IlllIIIlII=(BI_UBYTE)((IlllIIIlII>>4)&0xf);
			}
			IlIllllIII[IIIllIIIII++]=IlllIIIlII;
#endif
		}
		
		for (IlllIIIIII=0;IlllIIIIII<IlllIIIlII;IlllIIIIII++)
		{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
			pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->GetDataFuncs
->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)lIllIIIlII);
			IIllllIIIl++;
#endif
			lIIIllIllI=(BI_INT32)lIllIIIlII[0];

			if ((lIIIllIllI&3)==0)
			{
				IlIlllIlIl=lIIIIIIlIl;
				lIIIIlIlIl=llIlIlIlIl;
				if ((lIIIllIllI&4)==0)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[3]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 4, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=4;
#endif
					IIIIlIIlIl=lIllIIIlII[0];
					lllIllllll=lIllIIIlII[1];
					lIIIIIIlIl=lIllIIIlII[2];
					llIlIlIlIl=lIllIIIlII[3];
				}
				else
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=3;
#endif
					IIlllllIIl=lIllIIIlII[0];
					lIIIIIIlIl =lIllIIIlII[1];
					llIlIlIlIl =lIllIIIlII[2];
					IIIIlIIlIl=(BI_UBYTE)( (((BI_UINT16 )IlIlllIlIl+(BI_UINT16 )lIIIIIIlIl)>>1)
-(((IIlllllIIl>>4)&0xf)-7) );
					lllIllllll=(BI_UBYTE)( (((BI_UINT16 )lIIIIlIlIl+(BI_UINT16 )llIlIlIlIl)>>1)
-((IIlllllIIl&0xf)-7) );
				}
			}
			else if ((lIIIllIllI&3)==1)
			{
				if ((lIIIllIllI&4)==0)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[3]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[4]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[5]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 6, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=6;
#endif
					IlIlllIlIl=lIllIIIlII[0];
					lIIIIlIlIl=lIllIIIlII[1];
					IIIIlIIlIl=lIllIIIlII[2];
					lllIllllll=lIllIIIlII[3];
					lIIIIIIlIl=lIllIIIlII[4];
					llIlIlIlIl=lIllIIIlII[5];
				}
				else
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[3]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[4]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 5, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=5;
#endif
					IlIlllIlIl =lIllIIIlII[0];
					lIIIIlIlIl =lIllIIIlII[1];
					IIlllllIIl=lIllIIIlII[2];
					lIIIIIIlIl =lIllIIIlII[3];
					llIlIlIlIl =lIllIIIlII[4];
				}
				
				if ((lIIIllIllI&4)!=0)
				{
					IIIIlIIlIl=(BI_UBYTE)( (((BI_UINT16 )IlIlllIlIl+(BI_UINT16 )lIIIIIIlIl)>>1)
-(((IIlllllIIl>>4)&0xf)-7) );
					lllIllllll=(BI_UBYTE)( (((BI_UINT16 )lIIIIlIlIl+(BI_UINT16 )llIlIlIlIl)>>1)
-((IIlllllIIl&0xf)-7) );
				}
			}
			else if ((lIIIllIllI&3)==2)
			{
				IlIlllIlIl=lIIIIIIlIl;
				lIIIIlIlIl=llIlIlIlIl;
				IIIIlIIlIl=0;
				lllIllllll=0xff;
				if ((lIIIllIllI&0xc)==0xc)
				{
					lIIIIIIlIl=IlIlllIlIl;
					llIlIlIlIl=lIIIIlIlIl;
				}
				else if ((lIIIllIllI&0xc)==0x8)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl++;
#endif
					lIIIIIIlIl=IlIlllIlIl;
					llIlIlIlIl=lIllIIIlII[0];
				}
				else if ((lIIIllIllI&0xc)==0x4)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 1, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl++;
#endif
					lIIIIIIlIl=lIllIIIlII[0];
					llIlIlIlIl=lIIIIlIlIl;
				}
				else
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 2, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=2;
#endif
					lIIIIIIlIl=lIllIIIlII[0];
					llIlIlIlIl=lIllIIIlII[1];
				}
			}
			else if ((lIIIllIllI&3)==3)
			{
				IIIIlIIlIl=0;
				lllIllllll=0xff;
				if ((lIIIllIllI&0xc)==0xc)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 2, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=2;
#endif
					IlIlllIlIl=lIllIIIlII[0];
					lIIIIlIlIl=lIllIIIlII[1];
					lIIIIIIlIl=IlIlllIlIl;
					llIlIlIlIl=lIIIIlIlIl;
				}
				else if ((lIIIllIllI&0xc)==0x8)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=3;
#endif
					IlIlllIlIl=lIllIIIlII[0];
					lIIIIlIlIl=lIllIIIlII[1];
					lIIIIIIlIl=IlIlllIlIl;
					llIlIlIlIl=lIllIIIlII[2];
				}
				else if ((lIIIllIllI&0xc)==0x4)
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 3, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=3;
#endif
					IlIlllIlIl=lIllIIIlII[0];
					lIIIIlIlIl=lIllIIIlII[1];
					lIIIIIIlIl=lIllIIIlII[2];
					llIlIlIlIl=lIIIIlIlIl;
				}
				else
				{
#ifdef IIIllIllIl
        lIllIIIlII[0]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[1]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[2]=llIIIllllI[IIllllIIIl++];
        lIllIIIlII[3]=llIIIllllI[IIllllIIIl++];
#else
					pp->BI_Internal->GetDataFuncs->GetDataToBuffer(pp->BI_Internal->
GetDataFuncs->Instance,(BI_INT32)(GLfontdata+IIllllIIIl), 4, (BI_VOID*)
lIllIIIlII);
					IIllllIIIl+=4;
#endif
					IlIlllIlIl=lIllIIIlII[0];
					lIIIIlIlIl=lIllIIIlII[1];
					lIIIIIIlIl=lIllIIIlII[2];
					llIlIlIlIl=lIllIIIlII[3];
				}
			}

			IlIllllIII[IIIllIIIII++]=IlIlllIlIl;
			IlIllllIII[IIIllIIIII++]=lIIIIlIlIl;
			IlIllllIII[IIIllIIIII++]=IIIIlIIlIl;
			IlIllllIII[IIIllIIIII++]=lllIllllll;
			IlIllllIII[IIIllIIIII++]=lIIIIIIlIl;
			IlIllllIII[IIIllIIIII++]=llIlIlIlIl;
		} 
	} 

    return IIIllIIIII;
}




