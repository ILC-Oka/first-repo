/* extfont.h */
/**	@file
		@brief	�g���e�L�X�g API �̐錾
		@author	���� ���
		@date	2005�N1��13��	����
		@date	2005�N1��17��	�����[�X��
		@date	2006�N1��23��	<ol><li>release_unicode_font ��ǉ�
									<li>UNIFONT �^�� const omron_ns::raster_font* �� typedef ���� const void* �� typedef �ɕύX�i�����f�[�^�\���̉B���j
									<li>NS5�p�v���R���t�H���g�̒萔��`(NS5_FONT_PROCON_BTC, NS5_FONT_PROCON_BTS)��ǉ�
								</ol>
		@date	2006�N1��30��	<ol><li>UNIFONT �^�� const void* �� typedef ���� const void * const �� typedef �ɕύX�iUNIFONT�^�̒l���̂��ύX�֎~�j
									<li>NS5�p�v���R���t�H���g�̒萔��`(NS5_FONT_PROCON_LCD)��ǉ�
									<li>ext_txt_draw_wcs_ex �֐����폜
									<li>get_unicode_font_ex �֐���ǉ�
								</ol>
		@date	2007�N1��24��	<ol>Arphic Mobile Font �Ή��v���g�^�C�v��
								</ol>
		@date	2007�N1��25��	<ol>Windows���p�̃C���^�t�F�[�X��`��ǉ�
								</ol>
		@date	2006�N2��6��	<ol><li>ext_txt_unifont_to_font_name ��ǉ��i�e�X�g�̃T�|�[�g�p�j
									<li>UNIFONT �^�� const void * const �� typedef ���� const void* �� typedef �ɕύX�i2006�N1��30���ɕύX�������̂̎������j<!--
									-->����́AUNIFONT font;  font = create_unicode_font(1); �̂悤�ȏ��������R���p�C���G���[�ɂȂ��Ă��܂����߁B
								</ol>
*/
#pragma once

/**	�A�v���P�[�V�������t�H���g����肷�邽�߂ɗp����t�H���g�n���h���^
	�iWindows�ł���HFONT�݂����Ȃ��́j
*/
#ifdef _LINUX
#include "XWrap.h"	//UNIFONT�^�𓱓�
#else
typedef const void* UNIFONT;
#endif

/**	�o�E���f�B���O�{�b�N�X�̃T�C�Y�v�Z���Ƀv�����X�^���C�Y����ꍇ�A�v�����X�^���C�Y�̌��ʂ����ʂ���ID�̌^
*/
typedef unsigned int EXT_TXT_PRERASTERIZE_ID;

/** ����8�{�Ɋg�傷��t���O */
#define	EXT_TXT_M8_WIDTH	(0x00080000)
/** ����4�{�Ɋg�傷��t���O */
#define	EXT_TXT_M4_WIDTH	(0x00040000)
/** ����3�{�Ɋg�傷��t���O */
#define	EXT_TXT_M3_WIDTH	(0x00020000)
/** ����2�{�Ɋg�傷��t���O */
#define	EXT_TXT_M2_WIDTH	(0x00010000)
/** ���𓙔{�ɂ���t���O */
#define	EXT_TXT_M1_WIDTH	(0x00000000)
/** ������8�{�Ɋg�傷��t���O */
#define	EXT_TXT_M8_HEIGHT	(0x00000008)
/** ������4�{�Ɋg�傷��t���O */
#define	EXT_TXT_M4_HEIGHT	(0x00000004)
/** ������3�{�Ɋg�傷��t���O */
#define	EXT_TXT_M3_HEIGHT	(0x00000002)
/** ������2�{�Ɋg�傷��t���O */
#define	EXT_TXT_M2_HEIGHT	(0x00000001)
/** �����𓙔{�ɂ���t���O */
#define	EXT_TXT_M1_HEIGHT	(0x00000000)
/** ����2�{�Ɋg�傷��t���O�iEXT_TXT_M2_WIDTH �Ɠ����j */
#define EXT_TXT_DBL_WIDTH	EXT_TXT_M2_WIDTH
/** ������2�{�Ɋg�傷��t���O�iEXT_TXT_M2_HEIGHT �Ɠ����j */
#define EXT_TXT_DBL_HEIGHT	EXT_TXT_M2_HEIGHT

/**	Rough �t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_ROUGH       (0)
/**	Standard �t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_STANDARD    (1)
/**	Fine �t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_FINE        (2)
/**	C�V���[�Y�����v���R���L�[�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_PROCON_BTC  (3)
/**	CS�V���[�Y�����v���R���L�[�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_PROCON_BTS  (4)
/**	�v���R���t�������p�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define NS_FONT_PROCON_LCD  (5)
/**	�yNS5��p�zC�V���[�Y�����v���R���L�[�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define FONT_PROCON_BTC_NS5 (6)
/**	�yNS5��p�zCS�V���[�Y�����v���R���L�[�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define FONT_PROCON_BTS_NS5 (7)
/**	�yNS5��p�z�v���R���t�������p�t�H���g�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define FONT_PROCON_LCD_NS5 (8)
/**	�X�P�[���u���S�V�b�N(ARP_MB_GOTHIC)�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
//===============================================================
//[NSV3 Porting]:: Scalable Font changes
//===============================================================
#define FONT_ARP_MB_GOTHIC  (20) //[NSV3 Porting]
/**	7�Z�O�t�H���g(OMR_COOL_7SEG)�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define FONT_OMR_COOL_7SEG  (30) //[NSV3 Porting]
/**	���l��p�r�b�g�}�b�v�t�H���g(OMR_NUM_GOTHIC)�̃t�H���gID �icreate_unicode_font �Ŏg�p�j */
#define FONT_OMR_NUM_GOTHIC (10) //[NSV3 Porting]


/** �t�H���g�̎�ނ����ł��Ȃ��������Ƃ������܂� (ext_txt_get_unifont_type �Ŏg�p) */
#define EXT_TXT_GUT_UNKNOWN          (0)
/** ���X�^�t�H���g�ł��邱�Ƃ������܂� (ext_txt_get_unifont_type �Ŏg�p) */
#define EXT_TXT_GUT_RASTER           (1)
/** Arphic Mobile Font�ł��邱�Ƃ������܂� (ext_txt_get_unifont_type �Ŏg�p) */
#define EXT_TXT_GUT_ARPHIC_MOBILE    (2)
/** 7�Z�O�t�H���g�ł��邱�Ƃ������܂� (ext_txt_get_unifont_type �Ŏg�p) */
#define EXT_TXT_GUT_7SEG             (3)
/** ���l��p���X�^�t�H���g�ł��邱�Ƃ������܂� (ext_txt_get_unifont_type �Ŏg�p) */
#define EXT_TXT_GUT_NUM_RASTER       (4)


/** CJK�D�揇�ʂ��w�肷�邽�߂̗񋓌^
*/
typedef enum {
	EXT_TXT_CJK_PRIORITY_JP_CH_TW_KR = 0,	/**< ���{�ꁨ�ȑ̎������ꁨ�ɑ̎�������(���؍���) */
	EXT_TXT_CJK_PRIORITY_CH_TW_JP_KR = 1,	/**< �ȑ̎������ꁨ�ɑ̎������ꁨ���{��(���؍���) */
	EXT_TXT_CJK_PRIORITY_TW_CH_JP_KR = 2	/**< �ɑ̎������ꁨ�ȑ̎������ꁨ���{��(���؍���) */
} ext_txt_cjk_priority_t;

/*######################################################## */
/*	�������� OS9000 �p�O���C���^�t�F�[�X�̒�`             */
/*######################################################## */

#if defined (__cplusplus)
	extern "C" {
#endif
		/**	�g���e�L�X�gAPI�����������܂�
			@retval	SUCCESS		�������͐���ɏI�����܂���
			@retval	����ȊO	�������Ɏ��s���܂����B�G���[�R�[�h��MAUI�܂���OS9�̃G���[�R�[�h�\�Ŋm�F���Ă��������B
		*/
		error_code ext_txt_draw_wcs_init();

		/**	�g���e�L�X�gAPI���I�����܂� */
		error_code ext_txt_draw_wcs_term();

		/** �t�H���g�R�[�h���w�肵�ăt�H���g�̃n���h���𓾂܂�
			@param	mode	[in]	�t�H���gID�iNS_FONT_�Ŏn�܂�萔�B�j
			@return	�t�H���g�̃n���h���B�Ή�����t�H���g��������Ȃ��ꍇ�� NULL ���Ԃ�܂�
		*/
		UNIFONT create_unicode_font(int mode);

		/** �t�H���g�����w�肵�ăt�H���g�̃n���h���𓾂܂�
			�t�H���g�����w�肵�ăt�H���g�̃n���h���𓾂܂�
			@param	font_name	[in]	�t�H���g���i"Rough","Standard","Fine","ProconBts",<!--
									-->	"ProconBtc","ProconLcd","ProconBts-NS5",<!--
									-->	"ProconBtc-NS5","ProconLcd-NS5" �̂����ꂩ�j
			@return	�t�H���g�̃n���h���B�Ή�����t�H���g��������Ȃ��ꍇ�� NULL ���Ԃ�܂�
		*/
		UNIFONT create_unicode_font_ex(const char* font_name);
		
		/** �t�H���g�n���h������t�H���g���𓾂܂�
			@note	���̊֐��̓e�X�g����Ă��܂���B���ʃf�o�b�O�p�ɂ̂ݎg�p���Ă��������B
		*/
		const char* ext_txt_unifont_to_font_name ( UNIFONT font );

		/** �t�H���g�n���h������t�H���g�̎�ނ𒲂ׂ܂�
			@param	font	[in]	�t�H���g�̃n���h��
			@return	�t�H���g�̎�ނ����ʂ��� EXT_TXT_GUT_ �Ŏn�܂�萔
		*/
		int ext_txt_get_unifont_type ( UNIFONT font );

		/**	�t�H���g��������܂�
			@param	font	[in]	�������t�H���g�̃n���h��
		*/
		error_code release_unicode_font(UNIFONT font);
		
		/**	�������`�悵�܂�
			@param	ret_width		[out]	�`�悳�ꂽ���������ɕԂ�܂�
			@param	drwctx			[in]	�`��̑ΏۂƂ���`��R���e�L�X�g
			@param	drwstring		[in]	�`�悷��Unicode������
			@param	char_len		[in]	������̒���
			@param	dstx			[in]	�`��J�n�ʒu�̍�������x���W
				�i�� MAUI�� txt_draw_mbs �֐��ł̓x�[�X���C���̍��[��y���W�����A<!--
				-->�g���e�L�X�gAPI�ɂ̓x�[�X���C���̊T�O���Ȃ����߁A<!--
				-->�������̍��W��x���W�Ƃ��Ĉ����j
			@param	dsty			[in]	�`��J�n�ʒu�̍�������y���W�i�� dstx�̒����Q�Ɓj
			@param	pad_array		[in]	�p�f�B���O���
			@param	attrib			[in]	�t�H���g�g�嗦�B�ڍׂ�parse_zoom_attribute�֐��̋L�q���Q��
			@param	unifont			[in]	�`��Ɏg�p����t�H���g�̃n���h��
			@param	win				[in]	�`��Ώۂ̃E�B���h�E
			@param	prerasterize_id	[in]	ext_txt_get_string_boundingbox �œ�������<!--
										-->���p���č����Ƀ��X�^���C�Y����ꍇ�A<!--
										-->ext_txt_get_string_boundingbox ��<!--
										-->pre_rasterized_id �ɕԂ����l��n���B<!--
										-->�n���ׂ��l���Ȃ��Ƃ��ɂ�0��n���B
		*/
		error_code ext_txt_draw_wcs(
				//===============================================================
				//[NSV3 Porting]:: Font Changes
				//===============================================================
#ifndef _LINUX  // [NSV3 Porting]: Temp change for font
			xw::GC& drwctx,
			const WCHAR *drwstring,
			size_t *char_len,
			GFX_POS dstx,
			GFX_POS dsty,
			UNIFONT unifont,
			xw::Window win
#else
			GFX_DIMEN *ret_width,
			DRW_CONTEXT_ID drwctx,
			const u_int16 *drwstring,
			size_t *char_len,
			GFX_POS dstx,
			GFX_POS dsty,
			const int16 *pad_array,
			u_int32 attrib,
			UNIFONT unifont,
			WIN_ID win,
			EXT_TXT_PRERASTERIZE_ID  prerasterize_id
#endif
			);



		/**	������̕`��ɕK�v�ȋ�`�̃T�C�Y���擾���܂�
			@param	drwstring		[in]	�`�悷��Unicode������
			@param	char_len		[in]	������̒���
			@param	pad_array		[in]	�p�f�B���O���
			@param	attrib			[in]	�t�H���g�g�嗦�B�ڍׂ�parse_zoom_attribute�֐��̋L�q���Q��
			@param	unifont			[in]	�`��Ɏg�p����t�H���g�̃n���h��
			@param	string_width	[out]	��`�̕��������ɓ��܂��B
			@param	string_height	[out]	��`�̍����������ɓ��܂��B
			@param	prerasterize_id	[out]	ext_txt_draw_wcs �Ŏg�p�\�ȕ⏕���̃n���h���������ɓ��܂��B<!--
										-->���̏���K�v�Ƃ��Ȃ��ꍇ��NULL���w�肵�܂��B
		*/
		error_code ext_txt_get_string_boundingbox(
				//===============================================================
				//[NSV3 Porting]:: FOnt changes
				//===============================================================
#ifndef _LINUX		//[NSV3 Porting]: temp change for FONT (EXTFONT lib)
			const WCHAR *drwstring,
			size_t *char_len,
			UNIFONT unifont,
			GFX_DIMEN *string_width,
			GFX_DIMEN *string_height
#else
			const u_int16 *drwstring,
			size_t *char_len,
			const int16 *pad_array,
			u_int32 attrib,
			UNIFONT unifont,
			GFX_DIMEN *string_width,
			GFX_DIMEN *string_height,
			EXT_TXT_PRERASTERIZE_ID *pre_rasterized_id
#endif
			);


		/**	MobileFont��CJK�D�揇�ʂ�ݒ肵�܂��B
			@param	new_priority	[in]	�V����CJK�D�揇��(EXT_TXT_CJK_PRIORITY_ �Ŏn�܂�萔)
			@sa	ext_txt_cjk_priority_t
			@note	���݂̎����ł͂��̊֐��͒P��SUCCESS��Ԃ������ŉ������܂���B��ɓ��{��D��ŕ\������܂��B
			@note	Unicode�ł́A���{�A�����A��p�A�؍��Ŏ��̂��قȂ镶���������R�[�h�ɐU���Ă��邱�Ƃ�����B<!--
				-->���̂悤�ȏꍇ�A�ǂ̒n��̎��̂���D�悵�ĕ\�����邩��ݒ肷��B
		*/
		error_code ext_txt_set_cjk_priority ( ext_txt_cjk_priority_t new_priority );


		/**	MobileFont��CJK�D�揇�ʂ��擾���܂��B
			@return	EXT_TXT_CJK_PRIORITY_ �Ŏn�܂�D�揇�ʂ������萔
			@sa	ext_txt_cjk_priority_t
		*/
		ext_txt_cjk_priority_t ext_txt_get_cjk_priority();

#if defined (__cplusplus)
	}
#endif

