#ifndef __CGI_H__
#define __CGI_H__

typedef char 			*Entity_value;

typedef enum {
    CGI_METHOD_NOT_SET,
    CGI_METHOD_GET,
    CGI_METHOD_POST,
    CGI_METHOD_PUT,
    CGI_METHOD_HEAD
} Request_method;

typedef struct {
  Entity_value	server_software;
  Entity_value	server_name;
  Entity_value	gateway_interface;
  Entity_value	server_protocol;
  Entity_value	server_port;
  Entity_value	http_accept;
  Entity_value	path_info;
  Entity_value	path_translated;
  Entity_value	script_name;
  Entity_value	query_string;
  Entity_value	remote_host;
  Entity_value	remote_addr;
  Entity_value	remote_user;
  Entity_value	auth_type;
  Entity_value	remote_ident;
  Entity_value	content_type;

  int  content_length;
  Request_method request_method;
  
} Cgi_info;

typedef Cgi_info	*Pcgi_info;

typedef struct _Form_entry	Form_entry;

struct _Form_entry {
  char 		*name;
  char 		*value;
  Form_entry	*next;
};

typedef Form_entry	*Pform_entry;

/*
 *  Usable Function Prototype List
 */

Pform_entry Get_form_entities( Pcgi_info );
int Get_cgi_info( Pcgi_info );
int Print_mimeheader( Entity_value );
int Print_url( Pcgi_info );

#endif
