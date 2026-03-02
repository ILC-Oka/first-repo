//img_cache.hのダミー関数
//
#include "runv3commoninclude.h"
#include "img_cache.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


void img_cache_term ( void )
{
	return ;
}

IMG_CACHE_BOOL img_cache_init (GFX_DEV_ID gfxdevid,u_int32 color)
{
	return 0;
}

typedef struct cache_node {
	struct {
		char *szname;
		unsigned int width;
		unsigned int height;
#ifdef NB_V1
		bool is_org_size;
#endif
	}key;
	void *data;
	cache_node *next;
}cache_node;
cache_node *HEAD_NODE = NULL;
cache_node *CURRENT_NODE = NULL;

#ifdef NB_V1
bool is_cache(char *name, unsigned int width, unsigned int height, bool is_org_size) {
#else
bool is_cache(char *name, unsigned int width, unsigned int height) {
#endif
	bool r_flag = false;
	TRACE19((" --is_cache-- \n"));

	if (HEAD_NODE != NULL) {
		cache_node *node_curr = HEAD_NODE;
		do {
#ifdef NB_V1
			TRACE19((" key[name=%s w=%d h=%d org=%d] node[name=%s w=%d h=%d org=%d] \n", name, width, height, is_org_size, node_curr->key.szname, node_curr->key.width, node_curr->key.height, node_curr->key.is_org_size));

			if (
				is_org_size ? (!strcmp(node_curr->key.szname, name) && node_curr->key.is_org_size == true) :
					(!strcmp(node_curr->key.szname, name) && node_curr->key.width==width && node_curr->key.height==height)
				){
#else
//			if (!strcmp(node_curr->key.szname, name) && node_curr->key.width==width && node_curr->key.height==height) {
			if (!strcmp(node_curr->key.szname, name)) {
#endif
				TRACE19((" is_cache hit[name=%s w=%d h=%d org=%d] node[name=%s w=%d h=%d org=%d data=%p] \n", name, width, height, is_org_size, node_curr->key.szname, node_curr->key.width, node_curr->key.height, node_curr->key.is_org_size, node_curr->data));
				r_flag = true;
				break;
			}
			node_curr = node_curr->next;
		}while (node_curr);
	}

	return r_flag;
}

#ifdef NB_V1
char* cache_data(char *name, unsigned int width, unsigned int height, char *data, bool is_org_size) {
#else
void cache_data(char *name, unsigned int width, unsigned int height, char *data) {
#endif
	cache_node *temp = (cache_node *)malloc(sizeof(cache_node));
	temp->key.szname = (char*)malloc(strlen(name)+1);
	strcpy(temp->key.szname, name);
    temp->key.width = width;
    temp->key.height = height;

#ifdef NB_V1
    temp->key.is_org_size = is_org_size;
    temp->data = (char*)malloc(width * height * 2);
    memcpy(temp->data, data, width * height * 2);
#else
    temp->data = (char*)malloc(width * height * 4);
    memcpy(temp->data, data, width * height * 4);
#endif

    temp->next = NULL;

    if (HEAD_NODE !=NULL) {
    	CURRENT_NODE->next = temp;
    	CURRENT_NODE = temp;
    } else {
    	HEAD_NODE = temp;
    	CURRENT_NODE = temp;
    }
#ifdef NB_V1
	return temp->data;
#endif
}

#ifdef NB_V1
char* get_cache_data(char *name, unsigned int *width, unsigned int *height, bool is_org_size) {
#else
char* get_cache_data(char *name, unsigned int *width, unsigned int *height) {
#endif
	char *temp = NULL;
	if (HEAD_NODE != NULL) {
		cache_node *node_curr = HEAD_NODE;
		do {

#ifdef NB_V1
			if (
				is_org_size ? (!strcmp(node_curr->key.szname, name) && node_curr->key.is_org_size == true) :
					(!strcmp(node_curr->key.szname, name) && node_curr->key.width==*width && node_curr->key.height==*height)
				){
#else
//			if (!strcmp(node_curr->key.szname, name) && node_curr->key.width==width && node_curr->key.height==height) {
			if (!strcmp(node_curr->key.szname, name)) {
#endif
				TRACE19((" get_cache_data hit[name=%s w=%d h=%d org=%d] node[name=%s w=%d h=%d org=%d data=%p] \n", name, *width, *height, is_org_size, node_curr->key.szname, node_curr->key.width, node_curr->key.height, node_curr->key.is_org_size, node_curr->data));
				temp = node_curr->data;
				*width = node_curr->key.width;
				*height = node_curr->key.height;
				break;
			}
			node_curr = node_curr->next;
		}while (node_curr);
	}

	return temp;
}

void clear_cache() {
	if (HEAD_NODE != NULL) {
		cache_node *node_curr = HEAD_NODE;
		do {
			cache_node *node_next = node_curr->next;
			free(node_curr->key.szname);
			free(node_curr->data);
			free(node_curr);
			node_curr = node_next;
		}while (node_curr);
	}
}
