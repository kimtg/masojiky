/*
 *		Hangul Automata
 *		Made by Yoo Seung-mok
 *      1996. 1. 5.
 */
#include <string.h>
#include "ktype.h"

#define ENGLISH		0
#define HANGUL		1

/* States of 2¤é¯¢ Hangul Automaton */
#define HS_START	0
#define HS_FIRST	1
#define HS_VOWEL	2
#define HS_DVOWEL	3
#define HS_LAST		4
#define HS_DLAST	5
#define HS_ENGLISH	6

#define ERROR		-1

#define MAX_WORD	128

convert(f,m,l)
int	f,m,l;
{
	return (0x8000 | f << 10 | m << 5 | l);
}

ncopy(dest,src,len)
int	*dest;
char	*src;
int	len;
{
	register int	i=0;

	while (i <= len) {
		dest[i] = src[i];
		i++;
	}

	return i;
}

int2char(dest,src)
char	*dest;
int	*src;
{
	register int	i,j=0;

	for (i = 0 ; src[i] != '\0' ; i++) {
		if (src[i] & 0x8000) {
			dest[j++] = (char)((src[i] >> 8) & 0xff);
			dest[j++] = (char)(src[i] & 0xff);
		}
		else
			dest[j++] = (char)src[i];
	}
	dest[j] = '\0';
}

/* hangul automata */
int han_automata(raw_data)
char	*raw_data;
{
	register int	i,ptr,han_state;
	char		first,vowel,last;
	int		ch;
	int		result[MAX_WORD];
	int		state;

	state = ENGLISH;
	han_state = HS_START;
	ptr = 0;
	i = 0;

	while (raw_data[ptr] != '\0') {
		switch(han_state) {
		case HS_START:
			if (ch = isfirst(raw_data[ptr])) {
				han_state = HS_FIRST;
				first = ch;
			}
			else {
				han_state = HS_ENGLISH;
				result[i++] = raw_data[ptr];
			}
			break;
		case HS_FIRST:
			if (ch = isvowel(raw_data[ptr])) {
				han_state = HS_VOWEL;
				vowel = ch;
				result[i++] = convert(first,ch,1);
			}
			else {
				han_state = HS_ENGLISH;
				i = ncopy(result,raw_data,ptr);
			}
			break;
		case HS_VOWEL:
			if ((ch = islast(raw_data[ptr])) && first) {
				han_state = HS_LAST;
				result[i-1] = convert(first,vowel,ch);
				last = ch;
			}
			else if (ch = isfirst(raw_data[ptr])) {
				han_state = HS_FIRST;
				first = ch;
			}
			else if (ch = iscomvow(vowel,raw_data[ptr])){
				han_state = HS_DVOWEL;
				vowel = ch;
				result[i-1] = convert(first,vowel,1);
			}
			else {
				han_state = HS_ENGLISH;
				i = ncopy(result,raw_data,ptr);
			}
			break;
		case HS_DVOWEL:
			if (ch = islast(raw_data[ptr])) {
				han_state = HS_LAST;
				result[i-1] = convert(first,vowel,ch);
				last = ch;
			}
			else if ((ch = isfirst(raw_data[ptr])) && first) {
				han_state = HS_FIRST;
				first = ch;
			}
			else {
				han_state = HS_ENGLISH;
				i = ncopy(result,raw_data,ptr);
			}
			break;
		case HS_LAST:
			if ((ch = iscomcon(last,raw_data[ptr])) && first) {
				han_state = HS_DLAST;
				result[i-1] = convert(first,vowel,ch);
			}
			else if (ch = isfirst(raw_data[ptr])) {
				han_state = HS_FIRST;
				first = ch;
			}
			else if (ch = isvowel(raw_data[ptr])) {
				han_state = HS_VOWEL;	/* backtrack */
				ptr -= 2;
				first = 0;
				result[i-1] &= 0xffe0;	/* remove last */
				result[i-1]++;
			}
			else {
				han_state = HS_ENGLISH;
				i = ncopy(result,raw_data,ptr);
			}
			break;
		case HS_DLAST:
			if (ch = isfirst(raw_data[ptr])) {
				han_state = HS_FIRST;
				first = ch;
			}
			else if (isvowel(raw_data[ptr])) {
				han_state = HS_LAST;	/* backtrack */
				result[i-1] = convert(first,vowel,last);
				ptr -= 2;
				first = 0;
			}
			else {
				han_state = HS_ENGLISH;
				i = ncopy(result,raw_data,ptr);
			}
			break;
		case HS_ENGLISH:
			return ENGLISH;
			break;
		default:		/* never reached */
			return (state = ERROR);
		} /* end of switch */
		ptr++;
	} /* end of while */

	result[i] = '\0';

	if (han_state > 1 && han_state < 6) {
		int2char(raw_data,result);
		return HANGUL;
	}
	return ENGLISH;
} /* han_automata() */
