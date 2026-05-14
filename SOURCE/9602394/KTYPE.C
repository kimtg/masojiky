/*
 * 2¤é¯¢µA¬á µw¢…¸a -> ¹¡ÐsÑw Á¡¬÷ ¥eÑÅ
 * ‰i‰Á Á¡¬÷·¡ ´a“¡¡e 0
 */
int isfirst(c)
int	c;
{
	static char	table[] = {
	/*E*/  6, /*F*/  0, /*G*/  0, /*H*/  0, /*I*/  0, /*J*/  0, /*K*/  0,
	/*L*/  0, /*M*/  0, /*N*/  0, /*O*/  0, /*P*/  0, /*Q*/ 10, /*R*/  3,
	/*S*/  0, /*T*/ 12, /*U*/  0, /*V*/  0, /*W*/ 15, /*X*/  0, /*Y*/  0,
	/*Z*/  0, /*[*/  0, /*\*/  0, /*]*/  0, /*^*/  0, /*_*/  0, /*`*/  0,
	/*a*/  8, /*b*/  0, /*c*/ 16, /*d*/ 13, /*e*/  5, /*f*/  7, /*g*/ 20,
	/*h*/  0, /*i*/  0, /*j*/  0, /*k*/  0, /*l*/  0, /*m*/  0, /*n*/  0,
	/*o*/  0, /*p*/  0, /*q*/  9, /*r*/  2, /*s*/  4, /*t*/ 11, /*u*/  0,
	/*v*/ 19, /*w*/ 14, /*x*/ 18, /*y*/  0, /*z*/ 17};

	if (c < 'E' || c > 'z')
		return 0;
	return table[c - 'E'];
}

/*
 * 2¤é¯¢µA¬á µw¢…¸a -> º—¬÷ ¥eÑÅ
 * ‰i‰Á: º—¬÷·¡ ´a“¡¡e 0
 */
int isvowel(c)
int	c;
{
	static char	table[] = {
	/*O*/  6, /*P*/ 12, /*Q*/  0, /*R*/  0, /*S*/  0, /*T*/  0, /*U*/  0,
	/*V*/  0, /*W*/  0, /*X*/  0, /*Y*/  0, /*Z*/  0, /*[*/  0, /*\*/  0,
	/*]*/  0, /*^*/  0, /*_*/  0, /*`*/  0, /*a*/  0, /*b*/ 26, /*c*/  0,
	/*d*/  0, /*e*/  0, /*f*/  0, /*g*/  0, /*h*/ 13, /*i*/  5, /*j*/  7,
	/*k*/  3, /*l*/ 29, /*m*/ 27, /*n*/ 20, /*o*/  4, /*p*/ 10, /*q*/  0,
	/*r*/  0, /*s*/  0, /*t*/  0, /*u*/ 11, /*v*/  0, /*w*/  0, /*x*/  0,
	/*y*/ 19};

	if (c < 'O' || c > 'y')
		return 0;
	return table[c - 'O'];
}

/*
 * 2¤é¯¢µA¬á µw¢…¸a -> ¤hÃ±
 * ‰i‰Á : ¤hÃ±·¡ ´a“¡¡e 0
 */
int islast(c)
int	c;
{
	static char table[] = {
	/*R*/  3, /*S*/  0, /*T*/ 22, /*U*/  0, /*V*/  0, /*W*/  0, /*X*/  0,
	/*Y*/  0, /*Z*/  0, /*[*/  0, /*\*/  0, /*]*/  0, /*^*/  0, /*_*/  0,
	/*`*/  0, /*a*/ 17, /*b*/  0, /*c*/ 25, /*d*/ 23, /*e*/  8, /*f*/  9,
	/*g*/ 29, /*h*/  0, /*i*/  0, /*j*/  0, /*k*/  0, /*l*/  0, /*m*/  0,
	/*n*/  0, /*o*/  0, /*p*/  0, /*q*/ 19, /*r*/  2, /*s*/  5, /*t*/ 21,
	/*u*/  0, /*v*/ 28, /*w*/ 24, /*x*/ 27, /*y*/  0, /*z*/ 26};

	if (c < 'R' || c > 'z')
		return 0;
	return table[c - 'R'];
}

/* 2¤é¯¢µA¬á (Ñe¸ ¤hÃ±, µw¢…¸a ·³b) -> ¤hÃ± ¥eÑÅ */

int iscomcon(k, c)
int	k;
int	c;
{
	switch (k) {
	case 2:				/* ˆA */
		switch (c) {
		case 't':
			return 4;	/* ˆA¬A */
		}
		break;
	case 5:				/* A */
		switch (c) {
		case 'w':		/* A¸A */
			return 6;
		case 'g':		/* AÐA */
			return 7;
		}
		break;
	case 9:				/* œA */
		switch (c) {
		case 'r':		/* œAˆA */
			return 10;
		case 'a':		/* œA A */
			return 11;
		case 'q':		/* œA¤A */
			return 12;
		case 't':		/* œA¬A */
			return 13;
		case 'x':		/* œAÈA */
			return 14;
		case 'v':		/* œAÌA */
			return 15;
		case 'g':		/* œAÐA */
			return 16;
		}
		break;
	case 19:			/* ¤A */
		switch (c) {
		case 't':		/* ¤A¬A */
			return 20;
		}
		break;
	}
	return 0;
}

/* 2¤é¯¢µA¬á (Ñe¸ º—¬÷, µw¢… ·³b) -> º—¬÷ ¥eÑÅ */

int iscomvow(v, c)
int	v;
int	c;
{
	switch (v) {
	case 13:			/* …¡ */
		switch (c) {
		case 'k':		/* …Á */
			return 14;
		case 'o':		/* …á */
			return 15;
		case 'l':		/* †A */
			return 18;
		}
		break;
	case 20:			/* † */
		switch (c) {
		case 'j':		/* †¡ */
			return 21;
		case 'p':		/* †Á */
			return 22;
		case 'l':		/* †á */
			return 23;
		}
		break;
	case 27:			/* ‡a */
		switch (c) {
		case 'l':		/* ‡ */
			return 28;
		}
		break;
	}
	return 0;
}
