#include "stdafx.h"
#include "object.h"


Object::Object()  //어브젝트의 컨스트락터 
{
	buffer = NULL ;	 // 변수의 초기화 
	file = NULL ;
	buffer_size = 0 ;
	filename = NULL ;
}
Object::~Object()
{
	if ( buffer != NULL )	   // 버퍼의 내용이 아직 남아있을 경우 
	{
		delete[] buffer;	   // 내용을 지움 
	}

	if (file != NULL )		  // 화일 보인터가 내용이 있을 경우 
	{
		file->Close();
	} 
	if ( filename != NULL )
	{
		delete[] filename;
	}
}

Object::Object(const Object& objSrc)  // 카피 컨스트락터 
{

	buffer_size = objSrc.buffer_size;  // 버퍼 사이즈를 잡는다. 
	buffer = new char[buffer_size];	   // 버퍼 사이즈만큼 메모리 할당 
	memcpy(buffer,objSrc.buffer,buffer_size); // 메모리 카피 
	file = objSrc.file;                // 화일 포인터도 카피 

}

const Object& Object::operator= (const Object& objSrc)  // '=' 연산자를 정의 
{


	buffer_size = objSrc.buffer_size;

	buffer = new char[buffer_size];
	memcpy(buffer,objSrc.buffer,buffer_size);
	file = objSrc.file;

	return *this;		   // this 를 사용하여 값을 돌려줌 
}	

char * Object::GetBuffer()
{
	return 	buffer;
}


int Object::ResPars(void)  
{
	int i = 0 , j = 0 ;
	int now = 0 ;
	CString temp;

	while(TRUE)  // 무한루프 
	{
		temp.Empty(); // 한줄씩 기억함 
		while( buffer[i] != '\n' ) // 한줄이 끝날때 까지 계속 
		{
			if ( buffer[i] == '\r' ) i ++ ;
			else
			{
				temp += buffer[i];
				i++;
			}
		}
		while ( buffer[i] == '\n' )
		{
			i++;
			j++;
		}
			
		temp += "\n" ;			// 저장한 곳에 끝을 표시 
		temp.MakeUpper();

		now = temp.Find("HTTP/1.0") ; // 프로토콜을 확인 
   	
		if ( -1 != now )   // 찾았을 경우 
		{
			now += 8 ;	// 찾은 자리 처음 에다 비교한 갑의 길이 만큼 증가 
			while( temp[now] == ' ' ) now ++ ; // 빈칸의 처리 
			while( temp[now] != ' ' && temp[now] != '\n') // 스페이스나 끝을 만날때 까지 
			{
				re_status += temp[now]; // 값을 저장 
				now ++;
			}
				if ( j>= 2)  return i;
				else j = 0 ;
		}

		temp.MakeUpper();
		now = temp.Find("CONTENT-TYPE:"); // 내용을 확인 

		if ( -1 != now )
		{
			now += 13 ;
			while ( temp[now] == ' ' ) now ++ ;
			while ( temp[now] != ' ' && temp[now] != '\n')
			{
				re_content += temp[now];
				now ++;
			}
				if ( j>= 2)  return i;
				else j = 0 ;
		}
		temp.MakeUpper();
		now = temp.Find("CONTENT-LENGTH:");	// 내용의 길이를 얻어냄 

		if ( -1 != now )
		{
			now += 15 ;
			while ( temp[now] == ' ' ) now ++ ;
			while ( temp[now] !=' ' && temp[now] != '\n' )
			{
				re_consize += temp[now];
				now ++ ;
			}
			if ( j>= 2)  return i;
			else j = 0 ;
		}

		if ( j>= 2 ) return i ;// 헤더는 두번이상의 /n 이 와야 끝이 나므로 
		else j = 0 ;
	}

}

void Object::Setfilename(CString name)
{
	filename = new char[name.GetLength()];
	wsprintf(filename,name);
	file = new CFile(filename,CFile::modeCreate|CFile::modeReadWrite);
}

char* Object::Getfilename(void )
{
	return filename;
}

void Object::Writefile(char *content,long size)
{
	if ( file != NULL )
		file->WriteHuge(content,size);
}

void Object::Closefile()
{
	if ( file != NULL )
	{
		file->Close();
		delete file;
		file = NULL ;
	}

}

