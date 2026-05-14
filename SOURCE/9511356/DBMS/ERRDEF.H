
#define ERROR (-1)
#define OK 0

/* ----------- dbms error codes for error return ------ */
#define D_NF      (-100)     /* record not found */
#define D_PRIOR   (-101)     /* no prior record for this request  */
#define D_EOF     (-102)     /* end of file                       */
#define D_BOF     (-103)     /* beginning of file                 */
#define D_DUPL    (-104)     /* primary key already exists        */
#define D_OM      (-105)     /* out of memory                     */
#define D_INDXC   (-106)     /* index corrupted                                  */
#define D_IOERR   (-107)     /* i/o error                    */

/* qserver error code for error return*/
#define         SYNTAX_ERROR    (-200)
#define         TABLE_NOT_EXIST (-201)
#define		FIELD_NOT_EXIST	(-202)
#define		DESP_FULL	(-203)
#define		BRACE_MISMATCH	(-204)
#define		BAD_HANDLE	(-205)
#define		VIEW_READ_ERROR	(-206)
#define		VIEW_OPEN_ERROR	(-207)
#define		SEEK_ERROR	(-208)
