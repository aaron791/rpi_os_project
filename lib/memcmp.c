#include <string.h>
int memcmp(const void *s1, const void *s2, size_t n){
	const unsigned char *str1 = s1;
	const unsigned char *str2 = s2;
	int res = 0;
	while(n > 0 && res == 0){
		res = *str1 - *str2;
		str1++;
		str2++;
		n--;
	}
	return res;
}
