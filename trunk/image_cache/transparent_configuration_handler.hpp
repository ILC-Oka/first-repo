///	@file
///	@brief	透過色設定マネージャクラスの定義と実装
///	@author	TAKAHASHI Daisuke (OMRON HMI)
///	@date	Apr 18 2008

#pragma once

//#include <MAUI/maui.h>

#include "image_cache_types.hpp"

#include <map>
#include <algorithm>
#include <string.h>
#include <stdio.h>
using std::map;
using std::for_each;


///	@brief	透過色設定マネージャクラス
class transparent_configuration_handler
{
	public:
		///	@brief	コンストラクタ
		transparent_configuration_handler() : inited_flag(false) {}
		
		///	@brief	初期化します。
		///	@return	現在の実装では常に true を返します。
		///	@note	既に初期化済みのインスタンスに対して init() を実行した場合、保持している設定をいったんクリアして再度 mask.cfg を読み直します
		bool init() {
			if ( inited_flag ) {
				transparent_color_info.clear();
			}
			FILE* fp = fopen("/fr1/mask.cfg","rb");
			if ( fp == NULL ) {
				// mask.cfgファイル自体がない場合は「透過色設定なしで成功」
				inited_flag = true;
				return true;
			}
			//構造体を読み出しマップに格納していく
			unsigned char buf[BYTES_PER_ELEMENT];
			while(fread(buf,BYTES_PER_ELEMENT,1,fp)==1)
			{
				//「透過色指定なし」ならばマップには格納しない
//				if ( *(reinterpret_cast<unsigned short*>(buf)+MAX_FNAME_LEN ) == 0 ) { continue; }
				// ファイル名を取り出す
				char fname[MAX_FNAME_LEN+1] = {0};
				bool break_flag = false;
				for ( size_t i=0; i<MAX_FNAME_LEN; ++i )
				{
					// 下位バイトのみを小文字化しながら拾っていく
					fname[i] = tolower(buf[i*2]);
					// UTF-16の上位バイトが0でない場合はOS9のファイル名として認められない
					if ( buf[i*2+1] != 0 ) { break_flag=true; break; }
				}
				if(break_flag) { continue; }

				// 透過色を取り出す
				const GFX_RGB transparent_color =
						( static_cast<GFX_RGB>(buf[26]) << 16 ) |
						( static_cast<GFX_RGB>(buf[27]) <<  8 ) |
						  static_cast<GFX_RGB>(buf[28]);
				// マップに登録
//===============================================================
// [NSV3 Porting] if there i NULL value then replace it with 0xFFFFFFFF value
// Since there is no transparent color setting for particular image
//===============================================================
#if 1
				if(transparent_color == 0)
					transparent_color_info[fname] = 0xFFFFFFFF;
				else
					transparent_color_info[fname] = transparent_color;

#else
				transparent_color_info[fname] = transparent_color;
#endif
			}
			inited_flag = true;
			return true;
		}

		///	@brief	指定のファイルに設定されている透過色を取得します
		GFX_RGB get_transparent_color (
			const char *filepath	///< [in] ファイルのパス（ファイル名のみでもフルパスでも可）
		) const
		{
			//スラッシュがあればその次の文字からがファイル名
			//スラッシュがない場合は文字列全体がファイル名
			const char* fname = strrchr ( filepath, '/' );
			if ( fname == NULL ) { fname = filepath; }
			else                 { ++fname; }

			//ファイル名が長すぎる(8+3形式より長い)場合は透過設定なしと見なす
			if ( strlen(fname) > MAX_FNAME_LEN ) { return 0xFFFFFFFF; }

			//小文字に変換して検索
			fname_t<MAX_FNAME_LEN> fname_lowercase(fname);
			for(fname_t<MAX_FNAME_LEN>::iterator it = fname_lowercase.begin();
			    it != fname_lowercase.end(); ++it)
			{ *it = tolower(*it); }

			transparent_color_info_t::const_iterator it = transparent_color_info.find(fname_lowercase);
			if ( it == transparent_color_info.end() )  { return 0xFFFFFFFF; }
			else { return (*it).second; }
		}
#if !defined (NDEBUG)
		///	@brief	登録されているファイル名と透過色の対応を標準出力に出力します
		///	@note	デバッグ版でのみビルドされます
		void dump()
		{
			for(transparent_color_info_t::const_iterator it = transparent_color_info.begin();
				it != transparent_color_info.end();  ++it )
			{
				printf("%s\t%8.8X\n",(*it).first.c_str(),(*it).second);
			}
		}
#endif

	private:
		///	@brief	透過色設定マネージャ内で使用する固定長文字列型
		template <size_t max_fname_len> class fname_t {
			public:
				///	@brief	デフォルトコンストラクタ
				///	@note	デフォルトコンストラクタは文字列をNULLで埋めます
				fname_t()                { memset(fname,0,max_fname_len+1); }
				///	@brief	コンストラクタ
				///	@param	src	[in] C文字列
				fname_t(const char* src) { strncpy(fname,src,max_fname_len); fname[max_fname_len]=0; }
				///	@brief	コピーコンストラクタ
				fname_t(const fname_t<max_fname_len>& src) { operator=(src); }
				///	@brief	代入演算子
#ifdef NB_V1 //暫定 ：6.6のツールチェイン対応 戻り値があるのにreturnしていない
				fname_t& operator=(const fname_t<max_fname_len>& src) { if(&src==this)return *this; memcpy(fname,src.fname,max_fname_len+1); return *this;}
#else
				fname_t& operator=(const fname_t<max_fname_len>& src) { if(&src==this)return; memcpy(fname,src.fname,max_fname_len+1); }
#endif

				///	@brief	順方向イテレータ型
				typedef char* iterator;
				///	@brief	最初の文字を指すイテレータを返します
				iterator begin() { return &fname[0]; }
				///	@brief	最後の文字の次を指すイテレータを返します
				iterator end()   { return &fname[max_fname_len+1]; }

				///	@brief	比較演算子（小なり）
				bool operator < (const fname_t<max_fname_len> &rhs) const {
					return strcmp(fname,rhs.fname)<0;
				}
				///	@brief	等値演算子
				bool operator == (const fname_t<max_fname_len> &rhs) const {
					return strcmp(fname,rhs.fname)==0;
				}
				///	@brief	文字列のC文字列表現を取得します
				const char* c_str() const { return &fname[0]; }

			private:
				///	@brief	文字列を保持するバッファ（固定長）
				char fname[max_fname_len+1];
		};

		///	@brief	設定1個分の mask.cfg ファイル内でのバイト数
		static const size_t BYTES_PER_ELEMENT = 30;
		///	@brief	mask.cfgに設定されているファイル名文字列の最大長
		///	@note	ファイル名8字 + '.' + 拡張子3字
		static const size_t MAX_FNAME_LEN = 12;

		///	@brief	透過色設定を保持する連想配列の型
		typedef map<fname_t<MAX_FNAME_LEN>,GFX_RGB> transparent_color_info_t;
		///	@brief	透過色設定を保持する連想配列
		transparent_color_info_t transparent_color_info;
		///	@brief	正しく初期化されているかどうかを示すフラグ
		bool inited_flag;

	///	単体テスト用関数の friend 宣言
	friend bool unit_test__class_transparent_configuration_handler();

};
