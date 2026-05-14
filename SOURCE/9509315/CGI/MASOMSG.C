#include <stdio.h>

#include "cgi.h"

Cgi_main_process( cgi_info ) 
    Pcgi_info	cgi_info;
{
    Pform_entry		params;

    Print_mimeheader( "text/html" );
    printf( "<html><head><title>Your Input values are ...</title></head>" );
    printf( "<body bgcolor=#ffffff text=#0000ff link=#00ffff vlink=#ffff00>" );
    printf( "<h1>Your Input Values are ...</h1><hr size=4>" );

    params = Get_form_entities( cgi_info );

    while ( params ) {
	if ( ! strcasecmp( params->name, "name" ) )
	    printf( "Name : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "jobs" ) )
	    printf( "Job : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "program" ) )
	    printf( "Program that you have : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "computer" ) )
	    printf( "Computer : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "peripheral" ) )
	    printf( "Peripheral Device : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "subject" ) )
	    printf( "Message Subject : <b>%s</b><p>\n", params->value );
	else if ( ! strcasecmp( params->name, "contents" ) )
	    printf( "Contents : <p><b>%s</b>\n", params->value );
	params = params->next;
    }

    printf( "</body></html>" );
}
		

