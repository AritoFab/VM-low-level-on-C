#include <stdio.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
int ram[4096],stack[4096],SP=0,A,X,Y,B,Carry,Zero,Negative;
#define updateInput() {struct timeval tv={0,0};fd_set fds;FD_ZERO(&fds);FD_SET(0,&fds);select(1,&fds,NULL,NULL,&tv);ram[4095]=(FD_ISSET(0,&fds)?getchar():0);}
#define loadA(v) A=(v)&0xFFF,Zero=(A==0),Negative=(A>=2048)
#define loadX(v) X=(v)&0xFFF,Zero=(X==0),Negative=(X>=2048)
#define loadY(v) Y=(v)&0xFFF,Zero=(Y==0),Negative=(Y>=2048)
#define loadB(v) B=(v)&0xFFF,Zero=(B==0),Negative=(B>=2048)
#define addA(v) A=(A+(v))&0xFFF,Zero=(A==0),Negative=(A>=2048),Carry=(A+(v)>0xFFF)
#define subA(v) Carry=(A>=(v)),A=(A-(v))&0xFFF,Zero=(A==0),Negative=(A>=2048)
#define mulA(v) A=(A*(v))&0xFFF,Zero=(A==0),Negative=(A>=2048)
#define divA(v) A=((v)==0?0:(A/(v))),Zero=(A==0),Negative=(A>=2048)
#define addX(v) X=(X+(v))&0xFFF,Zero=(X==0),Negative=(X>=2048),Carry=(X+(v)>0xFFF)
#define subX(v) Carry=(X>=(v)),X=(X-(v))&0xFFF,Zero=(X==0),Negative=(X>=2048)
#define mulX(v) X=(X*(v))&0xFFF,Zero=(X==0),Negative=(X>=2048)
#define divX(v) X=((v)==0?0:(X/(v))),Zero=(X==0),Negative=(X>=2048)
#define addY(v) Y=(Y+(v))&0xFFF,Zero=(Y==0),Negative=(Y>=2048),Carry=(Y+(v)>0xFFF)
#define subY(v) Carry=(Y>=(v)),Y=(Y-(v))&0xFFF,Zero=(Y==0),Negative=(Y>=2048)
#define mulY(v) Y=(Y*(v))&0xFFF,Zero=(Y==0),Negative=(Y>=2048)
#define divY(v) Y=((v)==0?0:(Y/(v))),Zero=(Y==0),Negative=(Y>=2048)
#define addB(v) B=(B+(v))&0xFFF,Zero=(B==0),Negative=(B>=2048),Carry=(B+(v)>0xFFF)
#define subB(v) Carry=(B>=(v)),B=(B-(v))&0xFFF,Zero=(B==0),Negative=(B>=2048)
#define mulB(v) B=(B*(v))&0xFFF,Zero=(B==0),Negative=(B>=2048)
#define divB(v) B=((v)==0?0:(B/(v))),Zero=(B==0),Negative=(B>=2048)
#define push(val) (stack[SP++]=(val)&0xFFF)
#define pop() (stack[--SP]&0xFFF)
#define peek() (stack[SP-1]&0xFFF)
#define store(v,d) ram[d]=(v)
#define jmp goto
#define aem(label) if(Zero==1) jmp label
#define anm(label) if(Zero==0) jmp label
#define agm(label) if(Carry==1) jmp label
#define amm(label) if(Carry==0) jmp label
#define jn(label) if(Negative==1) jmp label
#define jp(label) if(Negative==0) jmp label 
#define cpa(M) (Carry=(A>=(M)),Zero=(A==(M)),Negative=((A-(M))<0))
#define cpx(M) (Carry=(X>=(M)),Zero=(X==(M)),Negative=((X-(M))<0))
#define cpy(M) (Carry=(Y>=(M)),Zero=(Y==(M)),Negative=((Y-(M))<0))
#define cpb(M) (Carry=(B>=(M)),Zero=(B==(M)),Negative=((B-(M))<0))
void init(){struct termios t;tcgetattr(0,&t);t.c_lflag&=~ICANON;t.c_lflag&=~ECHO;tcsetattr(0,TCSANOW,&t);}

int main() {
  printf("¡VM on!");
}
