/* ハードウェア情報取得API */

#include <sys/types.h>

#define HWINFOLENGTH	64

#ifdef __cplusplus
extern "C" {
#endif

error_code getHWInfo(char * info) ;
#ifdef __cplusplus
}
#endif
