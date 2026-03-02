#define TEXT_FILE_ID 1008		/* short int to identify text file */
#pragma pack(2)

struct text_head{				/* text_file_header */
	short	id;					/* file identity */
	ushort	max_index;			/* maximum number of text messages */
	long	next_free;			/* offset of first free byte */
	long	offset_table;		/* offset of text offset table */
	};

typedef struct _text_fd{
	FILE				*fd;		/* dos file descriptor */
	struct text_head     th;		/* mem copy of file header */
	long				*offsets;	/* mem copy of text offset tables */
	}text_fd;

#pragma pack()
