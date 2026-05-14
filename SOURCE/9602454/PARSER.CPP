#include "stdafx.h"
#include "parser.h"

CParser::CParser()
{
	indicator = 0 ;
	Endtag     = 0 ;
	for ( int i = 0 ; i < 10 ; i ++ )
		token_kind[i] = FALSE ;
	for ( i = 0 ; i < 1000 ; i++ )
		Objlist.index[i] = 0 ;
	Objlist.count = 0;
}

CParser::~CParser()
{
}		

int CParser::PassSpace(Object &par)
{
	int i;
	i = FALSE ;
	while ( (( par.buffer[indicator] == ' ') || ( par.buffer[indicator] == '\t' )) && ( par.buffer_size > indicator + 1 )) 
	{
		indicator++ ;	
		i = TRUE;
	}
	return i;
}


void CParser::GetToken(Object &par)
{
	
	
	token.Empty();
	Eletext.Empty();
	PassSpace(par);


	while( par.buffer[indicator] && ( par.buffer_size > indicator +1 )) //문서의 끝까지 읽는다 
	{
		switch( par.buffer[indicator] ) // 같부분의 분석
		{
			case '<':					 // 태그의 시작일 경우
				token_kind[START] = TRUE  ;
				token_kind[END] = FALSE ;
				indicator ++ ;
				break;
			case '>':					 // 태그의 끝일 경우
				token_kind[END] = TRUE;
				token_kind[START] = FALSE ;
				token_kind[ATTRIBUTE] = FALSE ;
				token_kind[SVALUE] = FALSE ;
				token_kind[VALUE] = FALSE ;
				indicator ++ ;
				return ;
			default:					 // 태그 이외의 모든것 
				if (token_kind[START] == TRUE )
				{
					if ( par.buffer[indicator] == '/' )	// end 태그일 경우
					{
						indicator ++ ;
						while ( (par.buffer[indicator] != ' ' ) && (par.buffer[indicator] != '>' ) && ( par.buffer_size > indicator +1 ) )
						{
							if ( par.buffer[indicator] == '\r' )
							{
								indicator ++ ;
								while ( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
									indicator ++ ;
							}
							else if ( par.buffer[indicator] == '\t' )
							{
								indicator ++;
							}
							else
							{
								token += par.buffer[indicator] ;
								indicator ++ ;
							}
						}
						token_kind[UELEMENT] = TRUE ;
						token_kind[ELEMENT] = FALSE ;
						return;
					}
					else // 태그 안에 있는 것  즉 특성 
					{
						if ( token_kind[ATTRIBUTE] == TRUE ) // 속성을 가지고 있는 엘리먼트 
						{
							PassSpace(par);

							token_kind[ELEMENT] = FALSE ;

							while ( (par.buffer[indicator] != ' ' ) && (par.buffer[indicator] != '>' ) && ( par.buffer_size > indicator +1 )  )
							{
								if ( (par.buffer[indicator] == '=' ) ) // 속성중 에 데이타를 가지고 있는것 
								{
											indicator ++ ;
											PassSpace(par) ;
											if ( par.buffer[indicator] == '"') // 스트링 데이타를 가지고 있음 
											{
												indicator ++ ;
												while( par.buffer[indicator] != '"' && ( par.buffer_size > indicator +1 ) &&
												 	(par.buffer[indicator] != '>') && (par.buffer[indicator] != '<' ))
												{
													if ( par.buffer[indicator] == '\r' )
													{
														token += " ";
														indicator ++ ;
														while ( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
															indicator ++ ;
													}
													else if ( par.buffer[indicator] == '\t' )
													{
														indicator ++ ;
													}
													else
													{
														token += par.buffer[indicator] ;
														indicator ++ ;
													}
												}	
													indicator ++ ; // 마지막에 남은 따움표를 없앰 
												token_kind[SVALUE]= TRUE ;
												return ;
											}
											else // 숫자 데이타를 가지고 있음 
											{
												while( (par.buffer[indicator] != ' ') && (par.buffer[indicator] != '>') && 
													( par.buffer_size > indicator +1 ) && (par.buffer[indicator] != '<'))
												{
													if ( par.buffer[indicator] == '\r' )
													{
														token += " ";
														indicator ++ ;
														while ( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
															indicator ++ ;
													}
													else if ( par.buffer[indicator] == '\t' )
													{
														indicator ++ ;
													}
													else
													{
														token += par.buffer[indicator] ;
														indicator ++ ;
													}
												}
												token_kind[VALUE] = TRUE ;
												return ;
											}
								}
								else// 속성중 데이타가 없는 것 
								{
									while( (par.buffer[indicator] != ' ') && ( par.buffer[indicator] != '"' ) &&
										 ( par.buffer[indicator] != '>' ) && (par.buffer[indicator] != '=' ) &&
										  ( par.buffer_size > indicator +1 ) && (par.buffer[indicator] != '<'))
									{
										if ( par.buffer[indicator] == '\r' )
										{
											token += " ";
											indicator ++ ;
											while ( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
												indicator ++ ;
										}
										else if ( par.buffer[indicator] == '\t' )
										{
											indicator ++ ;
										}
										else
										{
											token += par.buffer[indicator] ;
											indicator ++ ;
										}
									}	
									token_kind[ATTRIBUTE] = TRUE  ;
									return ;
								}
							}
							return ;
						}
						else
						{
							while ( (par.buffer[indicator] != ' ' ) && (par.buffer[indicator] != '>' )	&& 
									( par.buffer_size > indicator +1 ) && (par.buffer[indicator] != '<') )
							{
								if ( par.buffer[indicator] == '\r' )
								{
									indicator ++ ;
									while ( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
									indicator ++ ;
								}
								else if ( par.buffer[indicator] == '\t' )
								{
									indicator ++ ;
								}
								else
								{
									token += par.buffer[indicator];
									indicator ++ ;
								}
							}
							token_kind[ELEMENT] = TRUE ;
							token_kind[UELEMENT] = FALSE ;
							return;
						}

	
					}
				}
				if ( token_kind[END] == TRUE )
				{
					while (( par.buffer[indicator] != '<') &&( par.buffer_size > indicator +1 ) &&
							(par.buffer[indicator] != '>') )
					{
						if ( par.buffer[indicator] == '\r' )
						{
							indicator ++ ;
							while( par.buffer[indicator] == '\n' || par.buffer[indicator] == '\r')
								indicator ++ ;
						}
						else if ( par.buffer[indicator] == '\t' )
						{
							indicator ++ ;
						}
						else
						{
							Eletext += par.buffer[indicator] ;
							indicator ++ ;
						}
					}
					token_kind[STRING] = TRUE  ;
					return ;
				}
			return;

			}
		}
}


void CParser::Parsing(Object &par,CNetmagicDoc *pDoc)
{
	
	CElement *root = new CElement ;
	indicator = 0 ;

	for ( int i = 0 ; i < 1000 ; i ++)
		Objlist.index[i] = 0 ;
	Objlist.count = 0 ;


	while( par.buffer[indicator] && (par.buffer_size > indicator +1))
	{

		GetToken(par);

		if (token_kind[STRING] == TRUE  )
		{
			CElement *temp = new CElement;

			temp->ele.parser = root->ele.parser	;

			temp->SetPath(Eletext);
			root->SetPath(Eletext);
			temp->SetPathflag(1);
			temp->SetAttriflag(0);

			pDoc->display->AddTail(temp);
			token_kind[STRING] = FALSE ;

			root->ele.parser = temp->ele.parser ;
			root->SetPathflag(0);

		}

		if ( token_kind[SVALUE] == TRUE )
		{
			CElement *temp = new CElement ;
			temp->ele.parser = root->ele.parser;

			temp->SetPath(token);
			root->SetPath(token);
			temp->SetAttriflag(1);
			temp->SetPathflag(1);
			pDoc->display->AddTail(temp);
			token_kind[SVALUE] = FALSE ;
			root->ele.parser = temp->ele.parser;
			root->SetPathflag(0);
			token_kind[SVALUE] = FALSE;
		}
		
		
		if ( token_kind[END] == TRUE )
		{
			root->SetPathflag(0);
			root->SetAttriflag(0);
			root->SetTagflag(0);
		}

		if ( token_kind[VALUE] == TRUE )
		{
			CElement *temp = new CElement;
			temp->ele.parser = root->ele.parser ;

			temp->SetPath(token);
			root->SetPath(token);
			temp->SetAttriflag(1);
			temp->SetPathflag(1);
			pDoc->display->AddTail(temp);
			token_kind[VALUE] = FALSE ;
			root->ele.parser = temp->ele.parser;
			root->SetPathflag(0);
		}
		else if ( token_kind[ATTRIBUTE] == TRUE )
		{
			for ( int i = 0 ; i< A_TOTAL ; i++)
			{
				if ( !token.CompareNoCase(AttrTable[i].Attr) )
				{
					Attrtoken = AttrTable[i].token;
					break;
				}
			}

			if ( i <= A_TOTAL )
			{
				CElement *temp = new CElement ;
		
				temp->ele.parser = root->ele.parser ;
				temp->SetAttriflag(1);

				switch( Attrtoken )
				{
					case A_ACTION:
						temp->SetAttri(A_ACTION);
						break;
					case A_ALIGN :
						temp->SetAttri(A_ALIGN);
						break;
					case A_ALL :
						temp->SetAttri(A_ALL);
						break;
					case A_ALT :
						temp->SetAttri(A_ALT);
						break;
					case A_BACKGROUND :
						temp->SetAttri(A_BACKGROUND);
						break;
					case A_BASELINE :
						temp->SetAttri(A_BASELINE);
						break;
					case A_BOLD :
						temp->SetAttri(A_BOLD);
						break;
					case A_BOTTOM :
						temp->SetAttri(A_BOTTOM);
						break;
					case A_BLEEDLEFT :
						temp->SetAttri(A_BLEEDLEFT);
						break;
					case A_BLEEDRIGHT :
						temp->SetAttri(A_BLEEDRIGHT);
						break;
					case A_CENTER :
						temp->SetAttri(A_CENTER);
						break;
					case A_CHECKED :
						temp->SetAttri(A_CHECKED);
						break;
					case A_COLS :
						temp->SetAttri(A_COLS);
						break;
					case A_COMPACT:
						temp->SetAttri(A_COMPACT);
						break;
					case A_CONTENT :
						temp->SetAttri(A_CONTENT);
						break;
					case A_ENCTYPE :
						temp->SetAttri(A_ENCTYPE);
						break;
					case A_GET :
						temp->SetAttri(A_GET);
						break;
					case A_HORIZ :
						temp->SetAttri(A_HORIZ);
						break;
					case A_HREF :
						temp->SetAttri(A_HREF);
						break;
					case A_ID :
						temp->SetAttri(A_ID);
						break;
					case A_ISMAP :
						temp->SetAttri(A_ISMAP);
						break;
					case A_ITALIC :
						temp->SetAttri(A_ITALIC);
						break;
					case A_JUSTIFY :
						temp->SetAttri(A_JUSTIFY);
						break;
					case A_MAXLENGTH:
						temp->SetAttri(A_MAXLENGTH);
						break;
					case A_METHOD:
						temp->SetAttri(A_METHOD);
						break;
					case A_MIDDLE :
						temp->SetAttri(A_MIDDLE);
						break;
					case A_MULTIPLE :
						temp->SetAttri(A_MULTIPLE);
						break;
					case A_N :
						temp->SetAttri(A_N);
						break;
					case A_NAME :
						temp->SetAttri(A_NAME);
						break;
					case A_LEFT :
						temp->SetAttri(A_LEFT);
						break;
					case A_POST :
						temp->SetAttri(A_POST);
						break;
					case A_RIGHT :
						temp->SetAttri(A_RIGHT);
						break;
					case A_ROWS :
						temp->SetAttri(A_ROWS);
						break;
					case A_SELECTED :
						temp->SetAttri(A_SELECTED);
						break;
					case A_SIZE :
						temp->SetAttri(A_SIZE);
						break;
					case A_SRC :
						temp->SetAttri(A_SRC);
						break;
					case A_TEXT:
						temp->SetAttri(A_TEXT);
						break;
					case A_TOP :
						temp->SetAttri(A_TOP);
						break;
					case A_TYPE:
						temp->SetAttri(A_TYPE);
						break;
					case A_UNDERLINE :
						temp->SetAttri(A_UNDERLINE);
						break;
					case A_VALUE :
						temp->SetAttri(A_VALUE);
						break;
					case A_VERT :
						temp->SetAttri(A_VERT);
						break;
					case A_WIDTH:
						temp->SetAttri(A_WIDTH);
						break;
					default:
						break;
				}

				pDoc->display->AddTail(temp);
				root->ele.parser = temp->ele.parser ;
			}
		}

		if (token_kind[UELEMENT] == TRUE )
		{
			for ( int i = 0 ; i< E_TOTAL ; i++)
			{
				if ( !token.CompareNoCase(EleTable[i].element) )
				{
					Eletoken = EleTable[i].token;
					break;
				}
			}

			if ( i <= E_TOTAL )
			{
			CElement *temp = new CElement ;
			temp->ele.parser = root->ele.parser ;

			token_kind[UELEMENT] = FALSE ;

			temp->SetFontSize(0);
			temp->SetAttriflag(0);
			temp->SetTagflag(0);
			temp->SetPathflag(0);

			switch(Eletoken)
			{
				case E_A:
					temp->SetElement(E_A);
					break;
				case E_ADDRESS:
					temp->SetElement(E_ADDRESS);
					break;
				case E_B:
					temp->SetElement(E_B);
					break;
				case E_BASE:
					temp->SetElement(E_BASE);
					break;
				case E_BR:
					temp->SetElement(E_BR);
					break;
				case E_BLOCKQUOTE:
					temp->SetElement(E_BLOCKQUOTE);
					break;
				case E_BODY:
					temp->SetElement(E_BODY);
					break;
				case E_CITE:
					temp->SetElement(E_CITE);
					break;
				case E_CODE:
					temp->SetElement(E_CODE);
					break;
				case E_DEN:
					temp->SetElement(E_DEN);
					break;
				case E_DD:
					temp->SetElement(E_DD);
					break;
				case E_DIR:
					temp->SetElement(E_DIR);
					break;
				case E_DL:
					temp->SetElement(E_DL);
					break;
				case E_DT:
					temp->SetElement(E_DT);
					break;
				case E_EM:
					temp->SetElement(E_EM);
					break;
				case E_FORM:
					temp->SetElement(E_FORM);
					break;
				case  E_H1 :
					temp->SetElement(E_H1);
					break ;
				case  E_H2 :
					temp->SetElement(E_H2);
					break ;
				case  E_H3 :
					temp->SetElement(E_H3);
					break ;
				case  E_H4 :
					temp->SetElement(E_H4);
					break ;
				case  E_H5 :
					temp->SetElement(E_H5);
					break ;
				case  E_H6 :
					temp->SetElement(E_H6);
					break ;
				case  E_HR:
					temp->SetElement(E_HR);
					break;
				case E_HEAD:
					temp->SetElement(E_HEAD);
					temp->SetAttriflag(0);
					break;
				case E_HTML:
					temp->SetElement(E_HTML);
					temp->SetAttriflag(0);
					break;
				case E_I:
					temp->SetElement(E_I);
					break;
				case E_IMG:
					temp->SetElement(E_IMG);
					break;
				case E_INPUT:
					temp->SetElement(E_INPUT);
					break;
				case E_ISINDEX:
					temp->SetElement(E_ISINDEX);
					break;
				case E_KBD:
					temp->SetElement(E_KBD);
					break;
				case E_LI:
					temp->SetElement(E_LI);
					break;
				case E_LINK:
					temp->SetElement(E_LINK);
					break;
				case E_META:
					temp->SetElement(E_META);
					break;
				case E_MENU:
					temp->SetElement(E_MENU);
					break;
				case E_NEXTID:
					temp->SetElement(E_NEXTID);
					break;
				case E_OL:
					temp->SetElement(E_OL);
					break;
				case E_OPTION :
					temp->SetElement(E_OPTION);
					break;
				case E_P:
					temp->SetElement(E_P);
					break;
				case E_PRE:
					temp->SetAttriflag(0);
					break;
				case E_SAMP:
					temp->SetElement(E_SAMP);
					break;
				case E_SELECT:
					temp->SetElement(E_SELECT);
					break;
				case E_STRIKE:
					temp->SetElement(E_STRIKE);
					break;
				case E_STRONG:
					temp->SetElement(E_STRONG);
					break;
				case E_TEXTAREA:
					temp->SetElement(E_TEXTAREA);
					break;
				case  E_TITLE :
					temp->SetElement(E_TITLE);
					break;
				case E_TT:
					temp->SetElement(E_TT);
					break;
				case E_U:
					temp->SetElement(E_U);
					break;
				case E_UL:
					temp->SetElement(E_UL);
					break;
				case E_VAR:
					temp->SetElement(E_VAR);
					break;
				default:
					break;
			}
			pDoc->display->AddTail(temp);
			root->ele.parser = temp->ele.parser ;
			root->ele.Element.element = 0;
			}
		}

		if (token_kind[ELEMENT] == TRUE )
		{
			for ( int i = 0 ; i < E_TOTAL ; i ++ )
			{
				if ( !token.CompareNoCase(EleTable[i].element) )
				{
					Eletoken = EleTable[i].token;
					break;
				}
			}
			if ( i <= E_TOTAL )
			{

			CElement *temp = new CElement ;
			temp->ele.parser = root->ele.parser;

			temp->SetAttriflag(0);
			temp->SetTagflag(1);

			token_kind[ELEMENT] = FALSE ;

			switch( Eletoken )
			{
				case E_A:
					temp->SetElement(E_A);
					temp->SetAttriflag(1);
					break;
				case E_ADDRESS:
					temp->SetElement(E_ADDRESS);
					break;
				case E_B:
					temp->SetElement(E_B);
					break;
				case E_BASE:
					temp->SetElement(E_BASE);
					temp->SetAttriflag(1);
					break;
				case E_BR:
					temp->SetElement(E_BR);
					break;
				case E_BLOCKQUOTE:
					temp->SetElement(E_BLOCKQUOTE);
					break;
				case E_BODY:
					temp->SetElement(E_BODY);
					break;
				case E_CITE:
					temp->SetElement(E_CITE);
					break;
				case E_CODE:
					temp->SetElement(E_CODE);
					break;
				case E_DEN:
					temp->SetElement(E_DEN);
					break;
				case E_DD:
					temp->SetElement(E_DD);
					break;
				case E_DIR:
					temp->SetElement(E_DIR);
					break;
				case E_DL:
					temp->SetElement(E_DL);
					temp->SetAttriflag(1);
					break;
				case E_DT:
					temp->SetElement(E_DT);
					break;
				case E_EM:
					temp->SetElement(E_EM);
					break;
				case E_FORM:
					temp->SetElement(E_FORM);
					temp->SetAttriflag(1);
					break;
				case  E_H1 :
					temp->SetElement(E_H1);
					temp->SetFontSize(1);
					break ;
				case  E_H2 :
					temp->SetElement(E_H2);
					temp->SetFontSize(2);
					break ;
				case  E_H3 :
					temp->SetElement(E_H3);
					temp->SetFontSize(3);
					break ;
				case  E_H4 :
					temp->SetElement(E_H4);
					temp->SetFontSize(4);
					break ;
				case  E_H5 :
					temp->SetElement(E_H5);
					temp->SetFontSize(5);
					break ;
				case  E_H6 :
					temp->SetElement(E_H6);
					temp->SetFontSize(6);
					break ;
				case E_HEAD:
					temp->SetElement(E_HEAD);
					break;
				case E_HR:
					temp->SetElement(E_HR);
					break;
				case E_HTML:
					temp->SetElement(E_HTML);
					break;
				case E_I:
					temp->SetElement(E_I);
					break;
				case E_IMG:
					Objlist.count ++ ;
					Objlist.index[Objlist.count] = pDoc->display->GetCount();
					temp->SetElement(E_IMG);
					temp->SetAttriflag(1);
					break;
				case E_INPUT:
					temp->SetElement(E_INPUT);
					temp->SetAttriflag(1);
					break;
				case E_ISINDEX:
					temp->SetElement(E_ISINDEX);
					temp->SetAttriflag(1);
					break;
				case E_KBD:
					temp->SetElement(E_KBD);
					break;
				case E_LI:
					temp->SetElement(E_LI);
					break;
				case E_LINK:
					temp->SetElement(E_LINK);
					temp->SetAttriflag(1);
					break;
				case E_META:
					temp->SetElement(E_META);
					temp->SetAttriflag(1);
					break;
				case E_MENU:
					temp->SetElement(E_MENU);
					break;
				case E_NEXTID:
					temp->SetElement(E_NEXTID);
					temp->SetAttriflag(1);
					break;
				case E_OL:
					temp->SetElement(E_OL);
					break;
				case E_OPTION :
					temp->SetElement(E_OPTION);
					temp->SetAttriflag(1);
					break;
				case E_P:
					temp->SetElement(E_P);
					break;
				case E_PRE:
					temp->SetElement(E_PRE);
					break;
				case E_SAMP:
					temp->SetElement(E_SAMP);
					break;
				case E_SELECT:
					temp->SetElement(E_SELECT);
					temp->SetAttriflag(1);
					break;
				case E_STRIKE:
					temp->SetElement(E_STRIKE);
					break;
				case E_STRONG:
					temp->SetElement(E_STRONG);
					break;
				case E_TEXTAREA:
					temp->SetElement(E_TEXTAREA);
					temp->SetAttriflag(1);
					break;
				case  E_TITLE :
					temp->SetElement(E_TITLE);
					break;
				case E_TT:
					temp->SetElement(E_TT);
					break;
				case E_U:
					temp->SetElement(E_U);
					break;
				case E_UL:
					temp->SetElement(E_UL);
					break;
				case E_VAR:
					temp->SetElement(E_VAR);
					break;
				default:
					break;
			}

			pDoc->display->AddTail(temp);
			if( temp->GetAttriflag() )	token_kind[ATTRIBUTE] = TRUE;
			root->ele.parser = temp->ele.parser;
			
			}
		
		}
	}

	delete root;
}







					


