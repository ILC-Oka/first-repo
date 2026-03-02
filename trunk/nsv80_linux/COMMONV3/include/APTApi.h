/**
 * FINSヘッダ、コマンドを生成する関数です \n
 * シリアルポートへ送信する場合は、３２２５コマンドを生成します。
 * イーサネット／ＣＬＫへ送信する場合は、指定されたコマンドそのままとする。
 *
 * @param short N \n
 *         I: 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ \n
 * @param short n \n
 *         I: 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ \n
 * @param short u \n
 *         I: 送信先ﾕﾆｯﾄNo \n
 * @param LPVOID lpvS \n
 *         I: 送信するFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｯﾌｧのﾎﾟｲﾝﾀ（Binaryﾃﾞｰﾀとして入っている） \n
 * @param short S_Leng \n
 *         I: 送信するFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｲﾄ数 \n
 * @param short Source \n
 *         I: ｺﾏﾝﾄﾞ送信を行うNSの通信ﾎﾟｰﾄ（1=SerialA,2=SerialB,3=Ethernet/CLK) \n
 * @param BOOL Icf \n
 *         I: ﾚｽﾎﾟﾝｽ要／不要ﾋﾞｯﾄ（0=要／1=不要) \n
 * @param LPFINSHEAD lpHead \n
 *         O: 生成されたFINSﾍｯﾀﾞ \n
 * @param LPVOID lpvMessage \n
 *         O: 生成されたFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｯﾌｧのﾎﾟｲﾝﾀ（呼び出し元で1024ﾊﾞｲﾄの領域を確保する） \n
 *
 * @return int 生成コマンド長 / 0=生成異常
 *
 * @see SendFinsCommand() 
 *
 */
 int APT_3225Command_compose(short N,
						    short n,
						    short u,
						    LPVOID lpvS,
						    short S_leng,
						    short Source,
						    short Icf,
							LPFINSHEAD	lpHead,
							LPVOID		lpvMessage);

/**
 * 受信したコマンドから３２２５コマンド部を取り外す関数です \n
 * シリアルポートへ送信する場合は、３２２５コマンドを取り外したデータを返す。
 * イーサネット／ＣＬＫへ送信する場合は、指定されたコマンドそのまま返す。
 *
 * @param short Source \n
 *         I: ｺﾏﾝﾄﾞ送信を行うNSの通信ﾎﾟｰﾄ（1=SerialA,2=SerialB,3=Ethernet/CLK) \n
 * @param short MessLen \n
 *         I: 受信したFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｲﾄ数 \n
 * @param LPVOID lpvMessage \n
 *         I: 受信したFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｯﾌｧのﾎﾟｲﾝﾀ \n
 * @param LPVOID lpvS \n
 *         O: ｺﾏﾝﾄﾞ部のみのFINSｺﾏﾝﾄﾞﾃﾞｰﾀﾊﾞｯﾌｧのﾎﾟｲﾝﾀ（Binaryﾃﾞｰﾀで返すこと） \n
 *
 * @return int コマンド長 / 0=コマンド異常
 *
 * @see ReadFinsCommand() 
 *
 */
int APT_3225Command_removal(
						    short 	Source,
						    short 	MessLen, 
						    LPVOID 	lpvMessage, 
							LPVOID	lpvS);
