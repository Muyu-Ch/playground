#include<stdio.h>
#include<math.h>
//printf("\033[38;2;%d;%d;%dm<input>\033[0m",r,g,b);

const int width = 10;
const int height =10;

//p1p2p3(x,y)
//u1+u2+u3=1
//p(x,y)=u1p1+u2p2+u3p3
//
//get u1u2u3 ->get rgb
//
//x=u1x1+u2x2+u3x3
//y=u1y1+u2y2+u3y3
//
//x=u1x1+u2x2+(1-u1-u2)x3
//y=u1y1+u2y2+(1-u1-u2)y3
//
//x=x1u1-x3u1+x2u2-x3u2+x3
//y=y1u1-y3u3+y2u2-y3u2+y3
//
//(x1-x3)u1+(x2-x3)u2=x-x3
//(y1-y3)u1+(y2-y3)u2=y-y3
//
//(x1-x3)(y2-y3)u1+(x2-x3)(y2-y3)u2=(y2-y3)(x-x3)
//(x2-x3)(y1-y3)u1+(x2-x3)(y2-y3)u2=(x2-x3)(y-y3)
//
//(x1-x3)(y1-y3)u1+(x2-x3)(y1-y3)u2=(x-x3)(y1-y3)
//(x1-x3)(y1-y3)u1+(x1-x3)(y2-y3)u2=(x1-x3)(y-y3)
//
//[(x1-x3)(y2-y3)-(x2-x3)(y1-y3)]u1=(y2-y3)(x-x3)-(x2-x3)(y-y3)
//[(x1-x3)(y2-y3)-(x2-x3)(y1-y3)]u2=(x1-x3)(y-y3)-(x-x3)(y1-y3)
//
//det=(x1-x3)(y2-y3)-(x2-x3)(y1-y3)
//u1=(y2-y3)(x-x3)-(x2-x3)(y-y3)/det
//u2=(x1-x3)(y-y3)-(x-x3)(y1-y3)/det
//u3=1-u1-u2

double xr = width/2;
double yr=height-0.5;
double xg=0.5;
double yg=0.5;
double xb=width;
double yb=0.5;

void gravity_point(int x,int y){   
  double det=(xr-xb)*(yg-yb)-(xg-xb)*(yr-yb);
  double u1=((yg-yb)*(x-xb)-(xg-xb)*(y-yb))/det;
  double u2=((xr-xb)*(y-yb)-(x-xb)*(yr-yb))/det;
  double u3=1-u1-u2;
  
  if(0<u1 && u1<1 && 0<u2 && u2<1 && 0<u3 && u3<1){
    
    int r=255*u1;
    int g=255*u2;
    int b=255*u3;

    printf("\033[38;2;%d;%d;%dm██\033[0m",r,g,b);
  }
  else{
    printf("  ");
  }
}

void gravity_triangle(int scale){
  xr*=scale;
  yr*=scale;
  xg*=scale;
  yg*=scale;
  xb*=scale;
  yb*=scale;
  for(int y=height*scale;y>0;y--){
    for(int x=1;x<width*scale;x++){
      gravity_point(x,y);
    }
    printf("\n");
  }
}
  
int main(){
  gravity_triangle(1);
  return 0;
}
