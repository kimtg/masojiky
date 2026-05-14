#ifndef _LSK_DEFINE_H
#define _LSK_DEFINE_H
//////////////////////////////////////////////////////////////
//    ELEMENT
/////////////////////////////////////////////////////////////
#define E_A               1
#define E_ADDRESS         2
#define E_B               3
#define E_BASE            4
#define E_BR              5
#define E_BLOCKQUOTE      6  
#define E_BODY            7
#define E_CITE            8
#define E_CODE            9
#define E_DEN             10 
#define E_DD              11
#define E_DIR             12 
#define E_DL              13
#define E_DT              14
#define E_EM              15
#define E_FORM            16
#define E_HEAD            17
#define E_H1              18
#define E_H2              19
#define E_H3              20
#define E_H4              21
#define E_H5              22
#define E_H6              23
#define E_HR              24
#define E_HTML            25
#define E_I               26
#define E_IMG             27
#define E_INPUT           28
#define E_ISINDEX         29
#define E_KBD             30
#define E_LI              31
#define E_LINK            32
#define E_META            33
#define E_MENU            34 
#define E_NEXTID          35
#define E_OL              36 
#define E_OPTION          37
#define E_P               38
#define E_PRE             39 
#define E_SAMP            40
#define E_SELECT          41
#define E_STRIKE          42
#define E_STRONG          43
#define E_TEXTAREA        44
#define E_TITLE           45 
#define E_TT              46
#define E_U               47
#define E_UL              48
#define E_VAR             49
#define E_TOTAL			  50	 

//////////////////////////////////////////////////////////////////////////////////
//     ATTRIBUTE                                                                //
//////////////////////////////////////////////////////////////////////////////////
#define A_ACTION          1
#define A_ALIGN           2
#define A_ALL             3
#define A_ALT             4
#define A_BACKGROUND      5
#define A_BASELINE        6
#define A_BOLD            7
#define A_BOTTOM          8
#define A_BLEEDLEFT       9
#define A_BLEEDRIGHT      10 
#define A_CENTER          11 
#define A_CHECKED         12
#define A_COLS            13
#define A_COMPACT         14
#define A_CONTENT         15 
#define A_ENCTYPE         16 
#define A_GET             17   // METHOD VALUE
#define A_HORIZ           18
#define A_HREF            19
#define A_ID              20
#define A_ISMAP           21
#define A_ITALIC          22   // FONT STYLE
#define A_JUSTIFY         23
#define A_MAXLENGTH       24
#define A_METHOD          25
#define A_MIDDLE          26                 
#define A_MULTIPLE        27
#define A_N               28 
#define A_NAME            29
#define A_LEFT            30
#define A_POST            31
#define A_RIGHT           32
#define A_ROWS            33
#define A_SELECTED        34
#define A_SIZE            35
#define A_SRC             36
#define A_TEXT            37
#define A_TOP             38
#define A_TYPE            39
#define A_UNDERLINE       40
#define A_VALUE           41
#define A_VERT            42   //  UL ALIGN VALUE
#define A_WIDTH           43
#define A_TOTAL           44

struct ELEMENT{
    char element[12];
    char token;
};

extern ELEMENT EleTable[];


struct ATTRIBUTE{
    char Attr[12];
    char token;
};

extern ATTRIBUTE AttrTable[];

#endif

