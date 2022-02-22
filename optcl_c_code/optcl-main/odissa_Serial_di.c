#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include <time.h>
#include<termios.h>
#include<unistd.h>
#include<fcntl.h>
long Baud_Rate,BAUD;
int DATABITS,Data_Bits;
int STOPBITS,Stop_Bits;
int PARITYON,PARITY,Parity; 
int fd;
int i,j,k,l,xy;
FILE *fp1;
float n1,c1,n2,c2,n3,c3,n4,c4,n5,c5,n6,c6;
float numf[30];
int start,end,x,w,len;
unsigned short int z,z1,z2,z3,z4,z5,z6,z7,z8,z9;
unsigned char f1[25],f2[25],f3[25],f4[5],f5[7],f6[40],f7[80],crc[10];
unsigned char buf[100],wbuf[150];
void senddata(int);
union {
        unsigned char c[4];
        float f;	
    } u;

int open_port(void)
{
    fd = open("/dev/ttymxc2", O_RDWR | O_NOCTTY | O_EXCL);
printf("port opened\n\n");
if (fd == -1)     {
    perror("cannot open");
}

else
printf("done.\n");
fcntl(fd, F_SETFL, 0);
struct termios options;
//tcgetattr(fd, &options);
memset(&options, 0, sizeof(struct termios));
cfsetispeed(&options, BAUD);
cfsetospeed(&options, BAUD);
options.c_cflag |= (CLOCAL | CREAD);
options.c_cflag &= ~CSIZE;
options.c_cflag |= CS8;
options.c_cflag &= ~CSTOPB;
options.c_cflag &= ~PARENB;
options.c_iflag &= ~(ICANON | ECHO | ECHOE | ISIG); /* Non Cannonical mode */
options.c_iflag &= ~INPCK;
options.c_iflag &= ~(IXON | IXOFF | IXANY);
options.c_cc[VMIN]  =16;
options.c_cc[VTIME]  =5;  
//options.c_cflag |= BAUD | DATABITS | STOPBITS | PARITYON | PARITY | CLOCAL | CREAD;
options.c_iflag |=IGNBRK ; /* Disable XON/XOFF flow control both i/p and o/p */
if (tcsetattr(fd, TCSANOW, &options) < 0) {
        return -1;
    }

/* Disable XON/XOFF flow control both i/p and o/p */

/*options.c_oflag &= ~OPOST;
options.c_cc[VTIME]  = 5;  
cfmakeraw(&options);
tcflush( fd, TCIFLUSH );
tcsetattr(fd, TCSANOW, &options);*/
return (fd);
}
int ModRTU_CRC(unsigned char *buf, int len)
{
  int crc = 0xFFFF;
 int i, pos;
  for ( pos = 0; pos < len; pos++) {
    crc ^= (int)buf[pos];          // XOR byte into least sig. byte of crc

    for ( i = 8; i != 0; i--) {    // Loop over each bit
      if ((crc & 0x0001) != 0) {      // If the LSB is set
        crc >>= 1;                    // Shift right and XOR 0xA001
        crc ^= 0xA001;
      }
      else                            // Else LSB is not set
        crc >>= 1;                    // Just shift right
    }
  }
  // Note, this number has low and high bytes swapped, so use it accordingly (or swap bytes)
  return crc;
}
int main()
{
 BAUD  = B9600;
 DATABITS = CS8;
 STOPBITS = 0;
 PARITYON = 0;
 PARITY = 0;
open_port();
//system("stty sane 9600 raw  -echo crtscts </dev/ttyACM0");

while(1)
{
read(fd,buf,50);
//printf("buffer=%s\n",buf);
buf[strlen(buf)-2]='\0';
sprintf(wbuf,"echo -n \"%s\" > /home/root/di_data.txt",buf);
printf("wbuf=%s\n",wbuf);
system(wbuf);
usleep(1000);
}
}
