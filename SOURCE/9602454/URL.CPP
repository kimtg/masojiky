#include "stdafx.h"
#include "url.h"

URL::URL()
{
}
URL::~URL()
{
}
	
CString URL::Getprotocol()
{
	if ( protocol.GetLength()!= 0 )
	return protocol;
	else  
	{
		protocol = "HTTP";
		return protocol;
	}
}

CString URL::Getdomain()
{
	if ( domain.GetLength() != 0 )
	return domain;
	else
	{
		 domain = "yun";
		 return domain;
	}
}		

CString URL::Getport()
{
	if ( port.GetLength() != 0)
	return port;
	else
	{
		port = "80";
		return port;
	}
}

CString URL::Getdirectory()
{
	if ( directory.GetLength() != 0 )
	return directory;
	else 
	{
		directory = "/";
		return directory ;
	}
}

CString URL::Getfilename()
{
	if ( directory.GetLength() != 0 )
	{
		int i = 0 ;
		CString temp;
		if(( i = directory.Find("/")) != -1  )
		{
			temp= directory.Right(directory.GetLength() - (i + 1));
			while(( i = temp.Find("/") ) != -1 )
			{
				temp = directory.Right(temp.GetLength() - (i + 1 ));
			}
			return temp;
		}
		else
		{
			return directory;
		}
	}
	else
	{
		directory = "nettest.gif";
	}
	return directory;
}


CString URL::Geturl()
{
	if ( url.GetLength() == 0 )
	{
		url =  Getprotocol();
		url += ":" ;
		url += "//";
		url += Getdomain();
		url += ":" ;
		url += Getport();
		url += Getdirectory();

		return url ;
	}
	else
	{
		return url ;
	}
}

CString URL::Getmethod()
{
	if ( method.GetLength() != 0 )
	return method;
	else 
	{
		method = "GET";
		return method ;
	}
}

CString URL::Getsend()
{
	send.Empty();

	if ( method.GetLength() == 0 )
	{
		Setmethod("GET ");
		send = Getmethod();
	}
	else
	{
		send = Getmethod();
	}

	if ( directory.GetLength() == 0 )
	{
		Setdirectory("/");
		send += Getdirectory();
	}
	else
	{
		send += Getdirectory();
	}
	
	if ( protocol.GetLength() != 0 )
	{
		int i = 0 ;
		protocol.MakeUpper();
		i = protocol.Find("HTTP");

		if ( i == -1 ) 
		{
			protocol.Empty();
			Setprotocol("HTTP");
		}
	}
	else
	{
		Setprotocol("HTTP");
	}

	send +=" ";
	send += Getprotocol() ;
	send += "/1.0 \r\n";

	send += "Accept: text/plain\r\n";
	send += "Accept: application/html\r\n";
	send += "Accept: text/html\r\n";
	send += "Accept: audio/*\r\n";
	send += "Accept: */*\r\n";
	send += "Accept: image/x-xbitmap\r\n";
	send += "Accept: image/jpeg\r\n";
	send += "Accept: image/gif\r\n";
	send += "\r\n";

	return send;
}


void URL::Setprotocol(CString proto)
{
	if ( proto.GetLength() != 0 )
	 protocol=proto;
	else 
		protocol="HTTP";
}

void URL::Setdomain(CString doma)
{
	if ( doma.GetLength() != 0 )
	domain=doma;
	else
		domain="yun";
}

void URL::Setport(CString po)
{
	if ( po.GetLength() != 0 )
	port=po ;
	else
		port="80";
}
void URL::Setdirectory(CString dir)
{
	if ( dir.GetLength() != 0 )
	{
		if ( -1 == dir.Find("/") )
		{
			CString im;
			im = "/";
			im += dir;
			dir = im ;
		}
		directory=dir ;
	}
	else 
		directory="/";
}

void URL::Setmethod(CString meth)
{
	if ( meth.GetLength() != 0 )
	method=meth;
	else
		method="GET";
}

void URL::Seturl(CString ur)
{

	int i ,j ,k ,l  ;
	i = j = k = l = 0;

	protocol.Empty();
	domain.Empty();
	port.Empty();
	directory.Empty();
	url.Empty();
	method.Empty();


	CString temp;
	temp = ur;

	if (temp.GetLength() != 0)
	{
		
		i = temp.Find(":");

		if ( i != -1 ) // 프로토콜 부분 
		{
			Setprotocol(temp.Left(i));
			if ( ur.GetLength() - 1 > 0 ) 
			temp = ur.Mid(1 + i,ur.GetLength()-( i ));
		}
		else
		{
			return ;
		}

		j = temp.Find(":");

		if ( j == -1) // 도메인과 포트 중 포트입력이 없는 경우 
		{
			temp = ur.Right(ur.GetLength() - ( i + 3));
			j = temp.Find("/");
			if ( j == -1 ) 
			{
				Setport("80");
				Setdomain(temp);
			}
			else
			{
				Setport("80");
				Setdomain(temp.Mid(0,j));
				temp = ur.Right(ur.GetLength() -( i + j + 3));
			}
		}
		else		  
		{
			
			Setdomain(temp.Mid(2,j-2));
			temp = ur.Right(ur.GetLength() -( i + j + 1 ));// 포트와 디렉토리만 남음 
			k = temp.Find("/");
			if ( k == -1 ) 
			{
				Setport(temp.Mid(1,temp.GetLength() - 1));
				temp.Empty();
				temp= "/";
			}
			else
			{
				Setport(temp.Mid(1,k-1));// 포트를 구별해냄 
				temp = ur.Right(ur.GetLength() -( k + 1 + j + i));
			}
		}

		Setdirectory(temp);
	}
}


			 

	 
		

	 



	




