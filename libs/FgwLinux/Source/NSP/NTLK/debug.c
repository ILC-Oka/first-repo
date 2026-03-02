#ifdef NTLK_DBG_THREAD
extern pUnitLocalInfo gUnitLocalInfo;	/* ユニット情報 */
struct dbgput_work	dbgputs;

int dbgput_prepare(int len){
	char* ptr = (char*)malloc( len );
	if ( ptr ){
		memset( &dbgputs, 0, sizeof(dbgputs) );
		memset( ptr, 0, len );
		dbgputs.r = dbgputs.w = dbgputs.wS = ptr;
		dbgputs.wE = dbgputs.wS + len;
		dbgputs.cnt = len;
	}

	return	(ptr != 0);
}

int dbgput_init(void){
	dbgputs.cnt = 0;
	return	dbgput_prepare( 16 * 1000 * 1000 );
}

void dbgput_add(char c){
	if ( dbgputs.cnt > 0 ){
		dbgputs.cnt--;

		*dbgputs.w++ = c;
		if ( dbgputs.w == dbgputs.wE )
			dbgputs.w = dbgputs.wS;
	}
}

void dbgput_s(char id, char* s){
	char*	ss = s;
	int 	len = strlen( s ) + 1;
	if ( dbgputs.cnt > len + 2){
		dbgput_add( id );
		dbgput_add( len >> 8 );
		dbgput_add( len );
		while( len-- ){
			dbgput_add( *ss++ );
		}
	}
}

void dbgput_p(char id, char* s, int len){
	if ( dbgputs.cnt > len + 3 ){
		dbgput_add( id );
		dbgput_add( len >> 8 );
		dbgput_add( len );
		while( len-- ){
			dbgput_add( *s++ );
		}
	}
}

void dbgput_1C(char s){
	if ( dbgputs.cnt > 4 ){
		dbgput_add( DBGPUT_CHAR );
		dbgput_add( s );
	}
}

void dbgput_1B(char s){
	if ( dbgputs.cnt > 4 ){
		dbgput_add( DBGPUT_BYTE );
		dbgput_add( s );
	}
}

void dbgput_1W(short s){
	if ( dbgputs.cnt > 5 ){
		dbgput_add( DBGPUT_WORD );
		dbgput_add( s >> 8);
		dbgput_add( s );
	}
}

void dbgput_1L(long s){
	if ( dbgputs.cnt > 7 ){
		dbgput_add( DBGPUT_LONG );
		dbgput_add( s >> 24 );
		dbgput_add( s >> 16);
		dbgput_add( s >>  8);
		dbgput_add( s );
	}
}

void dbgput_TK(void){
	if ( dbgputs.cnt > 8 ){
		struct timespec now;

		clock_gettime(CLOCK_REALTIME, &now);

		dbgput_add( DBGPUT_TICK );
		dbgput_add( now.tv_sec );
		dbgput_add( now.tv_nsec >> 24);
		dbgput_add( now.tv_nsec >> 16);
		dbgput_add( now.tv_nsec >>  8);
//		dbgput_add( now.tv_nsec);
	}
}

int dbgput_parser( char c )
{
	dbgputs.cnt++;

	switch( dbgputs.sta ){
	case 0:
		dbgputs.id = c;
		dbgputs.sta++;
		break;

	case 1:
		switch( dbgputs.id ){
		case DBGPUT_STR:	//string
		case DBGPUT_nBYTE:	//char hex
			dbgputs.sz = c * 256;
			dbgputs.sta++;
			break;

		case DBGPUT_CHAR:	//char hex
			printf( "%c", c );
			dbgputs.sta = 0;
			break;
			
		case DBGPUT_BYTE:	//char hex
			printf( "%02X.", c );
			dbgputs.sta = 0;
			break;
			
		case DBGPUT_WORD:	//word hex
		case DBGPUT_LONG:	//dword hex
			dbgputs.par = c;
			dbgputs.sta++;
			break;

		case DBGPUT_TICK:	//tick hex
			dbgputs.tsec = c;
			dbgputs.par = 0;
			dbgputs.sta++;
			break;

		default:
			dbgputs.sta = 0;
			break;
		}
		break;

	case 2:
		switch( dbgputs.id ){
		case DBGPUT_STR:	//string
		case DBGPUT_nBYTE:	//char hex
			dbgputs.sz += c;
			dbgputs.sta++;
			break;

		case DBGPUT_WORD:	//word hex
			dbgputs.par *= 256;
			dbgputs.par += c;
			printf( "%04X.", dbgputs.par );
			dbgputs.sta = 0;
			break;

		case DBGPUT_LONG:	//dword hex
		case DBGPUT_TICK:	//tick hex
			dbgputs.par *= 256;
			dbgputs.par += c;
			dbgputs.sta++;
			break;

		default:
			dbgputs.sta = 0;
			break;
		}
		break;

	case 3:
		switch( dbgputs.id ){
		case DBGPUT_STR:	//string
			if ( dbgputs.sz-- > 0 )
				printf( "%c", c );
			if ( dbgputs.sz <= 0 )
				dbgputs.sta = 0;
			break;

		case DBGPUT_nBYTE:	//char hex
			if ( dbgputs.sz-- > 0 )
				printf( "%02X.", c );
			if ( dbgputs.sz <= 0 )
				dbgputs.sta = 0;
			break;

		case DBGPUT_LONG:	//dword hex
		case DBGPUT_TICK:	//tick hex
			dbgputs.par *= 256;
			dbgputs.par += c;
			dbgputs.sta++;
			break;

		default:
			dbgputs.sta = 0;
			break;
		}
		break;

	case 4:
		switch( dbgputs.id ){
		case DBGPUT_LONG:	//DWORD hex
			dbgputs.par *= 256;
			dbgputs.par += c;
			printf( "%08X.", dbgputs.par );
			dbgputs.sta = 0;
			break;

		case DBGPUT_TICK:	//tick hex
			dbgputs.par *= 256;
			dbgputs.par += c;
			printf( "[%d.%ds]", dbgputs.tsec, dbgputs.par * 256 );
			dbgputs.sta = 0;
			break;

		default:
			dbgputs.sta = 0;
			break;
		}
		break;

	default:
		dbgputs.sta = 0;
		break;
	}

	return	0;
}

int dbgput_print(void)
{
	while( dbgputs.r != dbgputs.w ){
		char	c = *dbgputs.r++;
		dbgput_parser( c );
	}

	usleep( 1000 );
	return 0;
}

//--------------------------------------------------------------------

void*	DB_thread(void *arg_nouse)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	(void)arg_nouse;
	while( ! sd->signalOccurred ){
#ifdef	TRANSACTION_DUMP
		printf("-DB:%d\n", dbgputs.cnt );
#endif
		dbgput_print();
		sleep( 5 );
	}

	pthread_exit(& sd->DB_tret);
	return	NULL;
}

int DB_thread_start(void)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	pthread_attr_init( &(sd->DB_tattr) );
	return	pthread_create( &(sd->DB_tid), &(sd->DB_tattr), DB_thread, "");
}
void DB_thread_end(void)
{
	pUnitLocalInfo ld = gUnitLocalInfo;
	pUnitSharedInfo sd = ld->pSharedUnitInfo;
	void* ret;
	pthread_join( sd->DB_tid, &ret );
}
#else
	#define	DB_thread_start()	
	#define DB_thread_end()
#endif

//--------------------------------------------------------------------


#ifdef	DEBUG_NTLK_SID			//debug
void	dbgSID_dump_cmd(){
	printf("<dump_cmdF2N:frmCnt=%d>\n", sd.frmCnt);
	dispBufDump( sd.finsCmd.data, sd.finsCmd.dataSize );

	// dump NTLK frame 1
	dispBufDump( sd.seriCmd[0].data, sd.seriCmd[0].dataSize );

	if ( sd.frmCnt >= 2 ){
		// dump NTLK frame 2 (it is 2 that max in the current implementation)
		dispBufDump( sd.seriCmd[1].data, sd.seriCmd[1].dataSize );
	}
	printf("<dump_cmdF2N:dump_end>\n");
}
#else
#define	dbgSID_dump_cmd()
#endif

#ifdef	DEBUG_NTLK_SID			//debug
void dbgSID_dump_rsp(){
	//	dump for checking correspondence between FINS command and FINS response with SID
	printf("<dump_rspS2F:frm[0/%d]>\n", sd.frmCnt);
	// dump NTLK frame 1
		dispBufDump( sd.seriRsp[0].data, sd.seriRsp[0].dataSize );
	if ( sd.frmCnt >= 2 ){
		// dump NTLK frame 2 (it is 2 that max in the current implementation)
		printf("\nfrm[1/%d]\n", sd.frmCnt);
		dispBufDump( sd.seriRsp[1].data, sd.seriRsp[1].dataSize );
	}
	// dump Fins response frame
	printf("rspFins\n");
	dispBufDump( sd.finsRsp.data, sd.finsRsp.dataSize );
	printf("<dump_rspS2F:end_dump>\n");
}
#else
#define dbgSID_dump_rsp()
#endif


