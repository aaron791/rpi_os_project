#include <string.h>
void *memcpy(void * restrict s1, const void * restrict s2, size_t n){
	char * restrict str1 = s1;
	const char * restrict str2 = s2;
	while(n > 0){
		*str1 = *str2;
		str1++;
		str2++;
		n--;
	}
	return s1;
}
