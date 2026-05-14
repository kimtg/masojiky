
/* 
$Log: qscqcomm.c,v $
 * Revision 1.1  1995/11/06  06:20:31  satan
 * Initial revision
 *
*/

#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include <errno.h>

static struct termios save_termios;

void	cqcomm_init()
{
#ifndef	UNIXCLIENT
	if (tty_raw(STDIN_FILENO) != 0 )
		exit();
#endif
}

void	QtoC_send( char *buf, int size )
{
	int	cnt;	

	while(1) {
		cnt = write(STDOUT_FILENO, buf, size); 
		if ( cnt < size ) {
			buf += cnt;
			size -= cnt;
		} else 	break;
	}
}

void	QfromC_receive( char *buf, int size )
{
	int	cnt;

	while(1) {
		cnt = read(STDIN_FILENO, buf, size);
		if ( cnt < size ) {
			buf += cnt;
			size -= cnt;
		} else 	break;
	}
}

int	tty_raw(int fd)
{
	struct termios buf;

	if ( tcgetattr( fd, &save_termios ) < 0 )
		return(-1);

	buf = save_termios;

	buf.c_lflag &= ~( ECHO | ICANON | IEXTEN | ISIG );
	buf.c_iflag &= ~( BRKINT | ICRNL | INPCK | ISTRIP | IXON );
	buf.c_cflag &= ~( CSIZE | PARENB );
	buf.c_cflag |= CS8;
	buf.c_oflag &= ~(OPOST);
	buf.c_cc[VMIN] = 1;
	buf.c_cc[VTIME] = 0;

	if ( tcsetattr( fd, TCSAFLUSH, &buf ) < 0 )
		return(-1);
	
	return(0);
} 
