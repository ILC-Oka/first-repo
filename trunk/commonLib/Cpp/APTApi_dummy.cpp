#include "CprocCommonInclude.h"
#include "APTApi.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

/****************************************************************************/
/*  Local variable definition */
/****************************************************************************/
#define SERIAL_A    			1		// value when parameter Source is Serial A
#define SERIAL_B    			2		// Value when parameter Source is Serial B
#define ETN_CLK					3		// Value when parameter Source is ETN / CLK
#define	CMD_MAX					1024	// Fins command Maximum number of bytes
#define	FINS_HEAD_LENG			0x0A	// Number of bytes in FINS header
#define	NTLK_SUM_LENG			0x02	// Sum value number of bytes on NT link
#define	CMD_3225_HEAD_LEN		0x16	// 3225 Number of bytes in the command header
#define RES_3225_HEAD_LEN		0x1C	// 3225 Number of bytes in the response header
#define RES_NTLK_DIFF			0x04	// Length difference with response of NT link command

 int APT_3225Command_compose(short N,
						    short n,
						    short u,
						    LPVOID lpvS,
						    short S_leng,
						    short Source,
						    short Icf,
							LPFINSHEAD	lpHead,
							LPVOID		lpvMessage)
{
	 /// 1) Use FinsHead_compose function to generate FinsHead. (Specify by sid = -1: Automatic increment method)
	/// 2) Check the source, if 3, copy S_Leng to the parameter lpvS → lpvMessage. The return value shall be the copied length.
	/// 3) If Source is 1 or 2, convert the parameter lpvS to the 3225 command format and generate it in lpvMessage. The return value is
	///     Let it be the command length created.

	unsigned char	*send_command;					// received command
	unsigned char	*res_command;					// command to return (after generating 3225)
	unsigned char	command_3225[CMD_MAX];			// for generated 3225 storage
	unsigned char	ce_command[CMD_MAX];			// for storing CE command
	short	make_length = 0;						// Generated command length
	short	ce_length = 0;							// Length of CE command
	short	ce_sum = 0;								// sum value of CE command
	short	i;
	FINSADDR addr;									// pointer to reference destination Fins address
	FINSHEAD *make_head;							// pointers for reference after Fins header generation

	// Initialize variable
	memset( command_3225, 0, CMD_MAX );
	memset( ce_command, 0, CMD_MAX );
	send_command = (unsigned char *)lpvS;
	res_command = (unsigned char *)lpvMessage;
	make_head = lpHead;

	// Create FINS header
	if( Source == SERIAL_A ){
		addr.byNetAddr = 111;
		addr.byNodeAddr = 1;
		addr.byUnitAddr = 0;
	}
	else if( Source == SERIAL_B ){
		addr.byNetAddr = 112;
		addr.byNodeAddr = 1;
		addr.byUnitAddr = 0;
	}
	else{
		addr.byNetAddr = N;
		addr.byNodeAddr = n;
		addr.byUnitAddr = u;
	}
	FinsHead_compose( lpHead, Icf, &addr, -1 );

	// Confirm Source and convert it to FINS command
	if( Source == SERIAL_A || Source == SERIAL_B ){ // When it is Serial A or Serial B
		//*********** CE Command generation ***********
			//CE Find command command length
		ce_length = FINS_HEAD_LENG + S_leng +  NTLK_SUM_LENG;
			// Command header storage
		ce_command[0] = 0xCE;
			// Command length storage
		ce_command[1] = ( ce_length & 0xFF00 ) >> 8; // command length
		ce_command[2] = ce_length & 0x00FF;
			// Store FINS header in CE command
		ce_command[3] = Icf | 0x80;
		ce_command[4] = 0x00;
		ce_command[5] = 0x02;
		ce_command[6] = N;
		ce_command[7] = n;
		ce_command[8] = u;
		ce_command[9] = 0x00;
		ce_command[10] = 0x00;
		ce_command[11] = 0x00;
		ce_command[12] = 0x00;
			// Store FINS command in CE command
		memcpy( (ce_command + 3 + FINS_HEAD_LENG), send_command, S_leng );
			// CE command sum value calculation
		for( i = 0; i < 3 + FINS_HEAD_LENG + S_leng; i ++ ){
			ce_sum += ce_command[i];
		}
			// Store CE command sum value
		ce_command[3 + FINS_HEAD_LENG + S_leng] = ( ce_sum & 0xFF00 ) >> 8;
		ce_command[3 + FINS_HEAD_LENG + S_leng + 1] = ce_sum & 0x00FF;

		//********** 3225 Assign command header **********
		command_3225[0] = 0x32;		command_3225[1] = 0x25;		command_3225[2] = 0x24;
		command_3225[3] = 0x27;		command_3225[4] = 0x86;		command_3225[5] = 0x40;
		command_3225[6] = 0x9B;		command_3225[7] = 0x1A;		command_3225[8] = 0x11;
		command_3225[9] = 0xD3;		command_3225[10] = 0x83;	command_3225[11] = 0x1F;
		command_3225[12] = 0x00;	command_3225[13] = 0x00;	command_3225[14] = 0xF4;
		command_3225[15] = 0x90;	command_3225[16] = 0x31;	command_3225[17] = 0x26;
		command_3225[18] = 0x00;	command_3225[19] = 0x00;	command_3225[20] = 0x00;
		command_3225[21] = 0x06;
			// Combining with CE command
		memcpy( ( command_3225 + CMD_3225_HEAD_LEN ), ce_command, (ce_length + 3 ) );
		//********** Copy to original data **********
			// Find the length to copy
		make_length = CMD_3225_HEAD_LEN + 3 + ce_length;
			// Copy data
		memcpy( res_command, command_3225, make_length );
	}
	else {	// When it is Ethernet or CLK
		memcpy( res_command, send_command, S_leng );
			// Command length generated by S_leng copied
		make_length = S_leng;
	}
	// Return the generated command length
	return( make_length );
}

int APT_3225Command_removal(
						    short 	Source,
						    short 	MessLen, 
						    LPVOID 	lpvMessage, 
							LPVOID	lpvS)
{
	/// 1) Confirm Source, if 3, Copy MessLen to parameter lpvMessage → lpvS. The return value shall be the copied length.
	/// 2) If Source is 1 or 2, remove the 3225 command format part from lpvMessage of the parameter and copy it to lpvS. The return value is
	///     Let it be the command length created.

	short			remove_length;	// Generated command length
	short			i,j = 0;
	unsigned char	rmv_tmp[CMD_MAX];
	unsigned char	*remove_command;
	unsigned char	*res_command;

	// Initialize variable
	memset( rmv_tmp, 0, CMD_MAX );
	remove_command = (unsigned char *)lpvS;
	res_command = (unsigned char *)lpvMessage;

	// Check the Source and retrieve the FINS command
	//2002.08.28 Corrected offset mistake (+6)
	if( Source == SERIAL_A || Source == SERIAL_B ){ // When it is Serial A or Serial B
		j = 0;
		for( i = RES_3225_HEAD_LEN + FINS_HEAD_LENG + 3; i < MessLen - 2; i ++ ){
			rmv_tmp[j] = res_command[i];
			j ++;
		}
		// Generated command length
		//2002.08.28 Fixed error in offset (-6)
		remove_length = MessLen - RES_3225_HEAD_LEN - FINS_HEAD_LENG - 3 - 2;
		// Set the generated command
		memcpy( lpvS, rmv_tmp, remove_length );
	}
//	02.09.13 T.Ohtani Fixed not to return error when Source is larger than 3
//	else if( Source == ETN_CLK ){
	else{
		memcpy( lpvS, res_command, MessLen );
		// Generated command length
		remove_length = MessLen;
	}
//	else return( -1 );

	// Return the generated command length
	return( remove_length );
}
