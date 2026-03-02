						GPI Windows版サンプルについて
																	2009/02/03
														株式会社アイ･エル･シー

1.GENIFA3用ライブラリについて
	○ワークスペース格納場所
	GENIFA3用GPIライブラリのVC6用ワークスペースは以下のフォルダに格納されていま
	す。
	\GPILIB\VC6\GPI.DSW
	GENIFA3用GPIライブラリのVC8用ワークスペースは以下のフォルダに格納されていま
	す。
	\GPILIB\VC8\GPI.SLN

	○生成モジュールの使用方法
	生成したモジュールは、GENWARE3の以下のBSPのGENIFA3のGPIライブラリとして使
	用できます。
	・STANDARD
	・LAYER
	・ANIMATION
	・ANIMA_LAYER

	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\STANDARD\LIB\VC6
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\LAYER\LIB\VC6
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\ANIMATION\LIB\VC6
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\ANIMA_LAYER\LIB\VC6
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\STANDARD\LIB\VC8
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\LAYER\LIB\VC8
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\ANIMATION\LIB\VC8
	\[GENWARE3インストールフォルダ]\GENWARE3\BSPANIMA_\LAYER\LIB\VC8
	にファイルをコピーして使用してください。なお、コピーする前に既存のライブラリ
	をバックアップとして保管しておいてください。

2.GENSKETCH3用DLLについて
	○ワークスペース格納場所
	GENSKETCH3用GPIDLLのVC6用ワークスペースは以下のフォルダに格納されています。
	\GPIDLL\GPI.DSW

	○生成モジュールの使用方法
	生成したモジュールは、GENWARE3の以下のBSPのGENIFA2のGPI.DLLとして使用できま
    す。
	・STANDARD
	・LAYER
	・ANIMATION
	・ANIMA_LAYER

	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\STANDARD
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\LAYER
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\ANIMATION
	\[GENWARE3インストールフォルダ]\GENWARE3\BSP\ANIMA_LAYER
	にファイルをコピーして使用してください。なお、コピーする前に既存のライブ
	ラリをバックアップとして保管しておいてください。

	○本モジュールについて
　　GPI.DLLはGENSKETCH上で実機上のフォントと同じフォントを表示するためのDLLで
	す。
	Windows版GPI.DLLでは、Windowsに組み込まれたフォントを使用できるようになり
	ます。

以上
