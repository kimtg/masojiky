/*
 * 2¤é¯¢µA¬á µw¢…¸a -> ¹¡ÐsÑw Á¡¬÷ ¥eÑÅ
 * ‰i‰Á Á¡¬÷·¡ ´a“¡¡e 0
 */
int	isfirst(int);

/*
 * 2¤é¯¢µA¬á µw¢…¸a -> º—¬÷ ¥eÑÅ
 * ‰i‰Á: º—¬÷·¡ ´a“¡¡e 0
 */
int isvowel(int);

/*
 * 2¤é¯¢µA¬á µw¢…¸a -> ¤hÃ±
 * ‰i‰Á : ¤hÃ±·¡ ´a“¡¡e 0
 */
int islast(int);

/* 2¤é¯¢µA¬á (Ñe¸ ¤hÃ±, µw¢…¸a ·³b) -> ¤hÃ± ¥eÑÅ */
int iscomcon(int,int);

/* 2¤é¯¢µA¬á (Ñe¸ º—¬÷, µw¢… ·³b) -> º—¬÷ ¥eÑÅ */
int iscomvow(int,int);
