#include <string.h>
void *memmove(void *s1, const void *s2, size_t n){
	char * str1 = s1;
	const char * str2 = s2;
	if(str1 < str2){
		while(n>0){
			*str1 = *str2;
			str1++;
			str2++;
			n--;
		}
	} else {
		while(n>0){
			n--;
			*(str1 + n) = *(str2 + n);
		}

	}
	return s1;
}
