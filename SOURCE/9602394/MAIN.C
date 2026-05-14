#include <stdio.h>
#include <string.h>
#include <ctype.h>

extern int	han_automata(char*);

main()
{
	int	i,j,len;
	char	str[256],word[64];

	while (gets(str) != (char *) NULL) {
		len = strlen(str);
		i = 0;
		while (i < len) {
			j = 0;
			while (isalpha(str[i]))
				word[j++] = str[i++];
			word[j] = '\0';
			if (j != 0) {
				han_automata(word);
			}
			else {
				word[0] = str[i++];
				word[1] = '\0';
			}
			printf("%s",word);
		}
		printf("\n");
	}

	return 0;
}
