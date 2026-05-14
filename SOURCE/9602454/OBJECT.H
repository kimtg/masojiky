#ifndef _LSK_OBJECT_H
#define _LSK_OBJECT_H

#include "socket.h"
#include "memory.h"
#include "string.h"
#include "iostream.h"


class Object : public Socket   // 소켓으로 부터 계승 하는 Object를 정의
{
public:
	char *filename;
	char *buffer;  //Object 에서 사용하는 내용을 담을 버퍼 
	CFile *file;   //Object 에서 사용할 화일 버퍼 
	UINT buffer_size;  //Object 의 버퍼 사이즈 
public:
	CString  re_status;   // response의 상태를 나타냄 
	CString  re_content; // response의 내용을 나타냄 html인지 gif인지 기타등등 
	CString  re_consize;  // 받으려는 내용의 크기 아마 메모리를 잡기가 쉽겠지요 

public:
	Object();		 // Object 의 컨스트락터 
	Object(const Object& objSrc); // Object 의 카피컨스트락터 
	void Setfilename(CString name);
	void Writefile(char *content,long size);
	void Closefile();
	char *Getfilename(void);
	const Object& operator = (const Object& objSrc); // Object '=' 연산자 
	char * GetBuffer();
	~Object();     // Object 의 디스트락터 

	int ResPars(void ); // response 만 파싱한다. 

};

#endif


	
