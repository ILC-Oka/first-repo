/*
 * bmp_header.h
 *
 *  Created on: 23-Apr-2021
 *      Author: Agiliad
 */

#ifndef INCLUDE_BMP_HEADER_H_
#define INCLUDE_BMP_HEADER_H_


#pragma pack(1)

struct  bmp_header {
	/* Header */
	char signature[2];
	DWORD	file_size;
	DWORD	reserved;
	DWORD	data_offset;
	/* InfoHeader */
	DWORD	size;
	DWORD	width;
	DWORD	height;
	WORD	planes;
	WORD	bit_count;
	DWORD	compression;
	DWORD	image_size;
	DWORD	x_pixels_per_m;
	DWORD	y_pixels_per_m;
	DWORD	colors_used;
	DWORD	colors_important;
	/* ColorTable */
};
#pragma pack()




#endif /* INCLUDE_BMP_HEADER_H_ */
