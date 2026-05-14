#include <stdio.h>
#include <stdlib.h>
#include "cgi.h"

#define LF 10
#define CR 13

unsigned char hex2char( hex_upper, hex_lower )
    char	hex_upper;
    char	hex_lower;
{
    register unsigned char result_char;

    result_char = ( hex_upper >= 'A' ? ( ( hex_upper & 0xdf ) - 'A' ) + 10 :
		    ( hex_upper - '0' ) );
    result_char *= 16;
    result_char += ( hex_lower >= 'A' ? ( ( hex_lower & 0xdf ) - 'A' ) + 10 :
		     ( hex_lower - '0' ) );
    return result_char;
}

char get_character( str )
    Entity_value	*str;
{
    char	temp;
    
    if ( *str == (Entity_value)NULL ) return '\0';
    
    switch ( **str ) {
      case '+':
	temp = ' ';
	break;
      case '%':
	temp = hex2char( (*str)[1], (*str)[2] );
	(*str) += 2;
	break;
      default:
	temp = **str;
    }

    return temp;
}
	

Entity_value get_name_from_string( str, name, str_size )
    Entity_value	str;
    Entity_value	*name;
    int			*str_size;
{
    int		i;
    char	temp;

    for (i=0; *str && *str != '&' && *str != '='; str++,i++) {
	temp = get_character( &str );
	if ( temp == '\0' ) return (Entity_value)NULL;
	(*name)[i] = temp;
	
	if ( i+1 >= *str_size ) {
	    *name = (Entity_value)realloc( *name, ( *str_size *= 2 ) );
	    if ( *name == (Entity_value)NULL ) return (Entity_value)NULL;
	}
    }
    (*name)[i] = '\0';
    return str;
}

Entity_value get_value_from_string( str, value, str_size )
    Entity_value	str;
    Entity_value	*value;
    int			*str_size;
{
    int		i;
    char	temp;

    for (i=0; *str && *str != '&'; str++,i++) {
	temp = get_character( &str );
	(*value)[i] = temp;
	
	if ( i+1 >= *str_size ) {
	    *value = (Entity_value)realloc( *value, ( *str_size *= 2 ) );
	    if ( *value == (Entity_value)NULL ) return (Entity_value)NULL;
	}
    }
    (*value)[i] = '\0';
    return str;
}


Pform_entry get_entities_from_string( str )
    Entity_value	str;
{
    Pform_entry 	fe;
    int 		str_size = 200;
    Entity_value	temp_name, temp_value;

    if ( str == (Entity_value)NULL ) return (Pform_entry)NULL;
    if ( *str == '\0' ) return (Pform_entry)NULL;
    while ( isspace( *str ) || *str == '&' ) str++;
    fe = (Pform_entry)malloc( sizeof( Form_entry ) );
    if ( fe == (Pform_entry)NULL ) return (Pform_entry)NULL;

    temp_name = (char*)malloc( str_size * sizeof( char ) );
    temp_value = (char*)malloc( str_size * sizeof( char ) );

    if ( ! temp_name || ! temp_value ) return (Pform_entry)NULL;

    str = get_name_from_string( str, &temp_name, &str_size );
    if ( str == (Entity_value)NULL ) {
	free( temp_name ); free( temp_value );
	return (Pform_entry)NULL;
    }
    while ( isspace( *str ) || *str == '=' ) str++;
    str = get_value_from_string( str, &temp_value, &str_size );
    if ( str == (Entity_value)NULL ) {
	free( temp_name ); free( temp_value );
	return (Pform_entry)NULL;
    }

    fe->name = (Entity_value)malloc( ( strlen( temp_name ) + 1 ) *
				     sizeof( char ) );
    strcpy( fe->name, temp_name );
    fe->value = (Entity_value)malloc( ( strlen( temp_value ) + 1 ) *
				      sizeof( char ) );
    strcpy( fe->value, temp_value );

    switch ( *str ) {
      case '&':
	fe->next = get_entities_from_string( str );
	break;
      case '\0':
      default:
	fe->next = (Pform_entry)NULL;
    }

    free( temp_name ); free( temp_value );
    return fe;
}

Pform_entry get_entities_from_stdio( length, stream )
    int		length;
    FILE	*stream;
{
    Entity_value	str;
    int			i;

    str = (Entity_value)malloc( (length+1) * sizeof( char ) );
    if ( str == (Entity_value)NULL ) return (Pform_entry)NULL;

    for ( i = 0;
	  str[i] != EOF && length;
	  str[i] = getc( stream ), i++, length-- );
    
    return get_entities_from_string( str );
}

/*
 * Usable Function Implementation
 */

Pform_entry Get_form_entities( cgi_info )
    Pcgi_info cgi_info;
{
    if ( cgi_info && cgi_info->request_method ) {
	switch ( cgi_info->request_method ) {
	  case CGI_METHOD_POST :
	    if ( cgi_info->content_type &&
		 ! strncasecmp( cgi_info->content_type,
				"application/x-www-form-urlencoded", 33 ) )
		    return get_entities_from_stdio( cgi_info->content_length,
						  stdin );
	    break;
	  case CGI_METHOD_GET :
	    return get_entities_from_string( cgi_info->query_string );
	    break;
	}
    }

    return (Pform_entry)NULL;
}

int Get_cgi_info( cgi_info )
     Pcgi_info cgi_info;
 {
  char 	*s;
  FILE	*f;
  int	idx;
  Entity_value	temp;

  cgi_info->content_length = (s = getenv("CONTENT_LENGTH")) ? atoi(s) : 0;
  cgi_info->content_type = getenv("CONTENT_TYPE");
  cgi_info->server_software = getenv("SERVER_SOFTWARE");
  cgi_info->gateway_interface = getenv("GATEWAY_INTERFACE");
  cgi_info->server_protocol = getenv("SERVER_PROTOCOL");
  cgi_info->server_port = getenv("SERVER_PORT");

  temp = getenv( "REQUEST_METHOD" );
  if ( !strcmp( temp, "POST" ) )
	  cgi_info->request_method = CGI_METHOD_POST;
  else if ( !strcmp( temp, "GET" ) )
	  cgi_info->request_method = CGI_METHOD_GET;
  else if ( !strcmp( temp, "HEAD" ) )
	  cgi_info->request_method = CGI_METHOD_HEAD;
  else if ( !strcmp( temp, "PUT" ) )
	  cgi_info->request_method = CGI_METHOD_PUT;
  else cgi_info->request_method = CGI_METHOD_NOT_SET;
  
  cgi_info->http_accept = getenv("HTTP_ACCEPT");
  cgi_info->path_info = getenv("PATH_INFO");
  cgi_info->path_translated = getenv("PATH_TRANSLATED");
  cgi_info->script_name = getenv("SCRIPT_NAME");
  cgi_info->query_string = getenv("QUERY_STRING");
  cgi_info->remote_host = getenv("REMOTE_HOST");
  cgi_info->remote_addr = getenv("REMOTE_ADDR");
  cgi_info->remote_user = getenv("REMOTE_USER");
  cgi_info->auth_type = getenv("AUTH_TYPE");
  cgi_info->remote_user = getenv("REMOTE_USER");
  cgi_info->remote_ident = getenv("REMOTE_IDENT") ;

  return ( cgi_info->server_name = getenv( "SERVER_NAME" ) ) != NULL;
}

int Print_mimeheader(ct)
     Entity_value ct;
{
  return ( ct && ( printf( "Content-Type: %s\n\n", ct ) != EOF ) );
}

int Print_url(cgi_info)
     Pcgi_info cgi_info;
{
  return ( cgi_info &&
          ( printf( "http://%s:%s%s", cgi_info->server_name,
		    cgi_info->server_port,
		    cgi_info->script_name) != EOF ) );
}


main()
{

  Cgi_info cgi_info;

  Get_cgi_info(&cgi_info);
  Cgi_main_process(&cgi_info);
}
