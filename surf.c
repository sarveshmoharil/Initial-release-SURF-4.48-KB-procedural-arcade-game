/* surf.c - tiny infinite top-down surf game (terminal, 24-bit color, day/night, saves state)
 * Build (safe):  gcc surf.c -Os -s -o surf.exe
 * Build (tiny, 32-bit mingw, PowerShell):
 *   gcc surf.c -Os -s -nostartfiles "-Wl,-e,_start" "-Wl,--gc-sections" -o surf.exe
 * (64-bit mingw: entry is "-Wl,-e,start" with no underscore)
 * Run in Windows Terminal (window at least 62 cols x 23 rows).
 */
#include <stdio.h>
#include <windows.h>
typedef unsigned U;
/* x,y world pos | t ticks | d distance | n buoys | b best | l lives | w stun | p ring idx | r collected buoys */
struct{U x,y,t,d,n,b,l,w,p,r[16];}G={1<<30,1<<30,0,0,0,0,3};
U F,B,S,I,L;           /* fg color, bg color, solid?, collectible?, daylight */
char b[99999];
#define SC (G.d/4+G.n*10)
#define K(c) !!(GetAsyncKeyState(c)&32768)

U H(U a,U c){U h=a*374761393u^c*668265263u;h=(h^h>>13)*1274126177u;return h^h>>16;}
/* apply daylight: dim everything, night shifts toward blue */
U Q(U c){return(c>>16&255)*L>>8<<16|(c>>8&255)*L>>8<<8|(c&255)*(L>205?256:L+50)>>8;}

/* one world cell. world = 32x16 regions, each region hashed into one thing */
char f(U x,U y){
  U h=H(x>>5,y>>4),a=x&31,c=y&15,k=h%11,n=H(x>>1,y>>1),w=8+(h>>8)%16,r=4+(h>>9)%5,s;
  int i=a-16,j=c-8;
  S=I=0;
  B=0x2090e0-(n&3)*0xa00;F=0x8fe0ff;                       /* water */
  if(k<2){                                                  /* dock + pillars */
    if(c>4&&c<7&&a>2&&a<3+w)return B=0x6b4a2a,F=0xc89b5a,S=1,'=';
    if(c==7&&a>2&&a<3+w&&a%4==3)return F=0x403020,S=1,'|';
  }
  if(k>1&&k<4&&i*i+4*j*j<(int)(r*r))return B=0x606068,F=0xa0a0a8,S=1,'#';   /* rock */
  if(k>3&&k<6&&a==16&&c==8){                                /* buoy (collectible) */
    for(s=0;s<16;s+=2)if(G.r[s]==x&&G.r[s+1]==y)break;
    if(s>15)return F=0xff3040,I=1,'O';
  }
  if(k==6&&c==8&&((a-(G.t/5+(h>>5)))&31)<2)                 /* shark, swims sideways */
    return F=0xc0c0d0,S=1,"^w"[(a-(G.t/5+(h>>5)))&31];
  if(k==7&&c==8&&a>6&&a<6+w)return F=0x8b5a2b,S=1,'%';      /* log */
  if((x+y*3+G.t/6)%9==0)return '~';                         /* waves */
  return 32;
}

void V(void){FILE*o=fopen("surf.sav","wb");if(o)fwrite(&G,sizeof G,1,o),fclose(o);}

__attribute__((force_align_arg_pointer))
void start(void){
  char*p,c;U i,j,a,d,k,pf,pb,fg,bg;
  FILE*o=fopen("surf.sav","rb");
  if(o)fread(&G,sizeof G,1,o),fclose(o);
  for(;f(G.x,G.y),S;G.y--);
  system("");printf("\33[2J\33[?25l");
  for(;;){
    G.t++;k=(G.t+750)%3000;L=70+(k<1500?k:3000-k)*186/1500;     /* day/night, 3000 ticks */
    p=b;pf=0;pb=~0u;
    for(j=0;j<21;j++){
      for(i=0;i<61;i++){
        c=f(G.x+i-30,G.y+j-10);fg=Q(F);bg=Q(B);
        if(!(G.w&2)){                                           /* surfer (blinks when stunned) */
          if(i==30&&j==9)c='@',fg=0xffa030;
          if(j==10&&i>28&&i<32)c="/#\\"[i-29],fg=0xffffff;
        }
        if(c==32)fg=pf;
        if(fg!=pf||bg!=pb)
          p+=sprintf(p,"\33[38;2;%u;%u;%u;48;2;%u;%u;%um",fg>>16,fg>>8&255,fg&255,bg>>16,bg>>8&255,bg&255),pf=fg,pb=bg;
        *p++=c;
      }
      p+=sprintf(p,"\33[m\n");pf=0;pb=~0u;
    }
    printf("\33[H");fwrite(b,1,p-b,stdout);
    printf("score %u  best %u  lives %u   A/D steer  S boost  W brake  Q save+quit\33[K",SC,G.b,G.l);
    fflush(stdout);
    if(K('Q'))break;
    if(G.w)G.w--;
    a=G.x+K('D')-K('A');                                        /* steer */
    d=G.y;if(!G.w&&(K('S')||(!K('W')&&G.t%2==0)))d++;           /* auto forward drift */
    if(a!=G.x&&(f(a,G.y),!S))G.x=a;
    if(d!=G.y)G.y=d,G.d++;
    if(f(G.x,G.y),S){                                           /* crash */
      if(!--G.l){if(SC>G.b)G.b=SC;G.d=G.n=0;G.l=3;}
      G.w=20;for(G.y-=3;f(G.x,G.y),S;G.y--);
    }
    for(i=0;i<9;i++){                                           /* grab buoys in 3x3 */
      U X=G.x+i%3-1,Y=G.y+i/3-1;
      f(X,Y);if(I){G.n++;k=G.p++%8*2;G.r[k]=X;G.r[k+1]=Y;}
    }
    if(G.t%300==0)V();
    Sleep(60);
  }
  if(SC>G.b)G.b=SC;
  V();
  printf("\33[m\33[?25h\n");
  ExitProcess(0);
}
int main(void){start();return 0;}   /* dropped by --gc-sections in the tiny build */