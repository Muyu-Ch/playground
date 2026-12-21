#include<stdio.h>
#include<math.h>
//printf("\033[38;2;%d;%d;%dm<input>\033[0m",r,g,b);

int n = 10;
int r1=255,g1=0,b1=0;
int r2=0,g2=255,b2=0;
int r3=0,g3=0,b3=255;

void colorblock(){
  for(int j = 0;j<3;j++){
    for(int i = 0;i<=n;i++){
      double t = (double)i/n;
      int r = r1*(1-t)+r2*t;
      int g = g1*(1-t)+g2*t;
      int b = b1*(1-t)+b2*t;
      printf("\033[38;2;%d;%d;%dm█\033[0m",r,g,b);
    }
  printf("\n");
  }
}

int width = 25;
int height = 22;
//point(x,y)
//
//rx,ry=width/2,height
//bx,by=0,0
//gx,gy=width,0
//
//double get_length
//
//l1,l2,l3
//
//r:g:b=l1:l2:l3

double get_length(double x1,double y1,double x2,double y2){
  return sqrt((y2-y1)*(y2-y1) + (x2-x1)*(x2-x1));
}

void point(int x,int y){
  double rx = width/2;
  double ry=height-0.5;
  double bx=0.5;
  double by=0.5;
  double gx=width;
  double gy=0.5;

  double lr = width-get_length(rx,ry,x,y)>0 ? width-get_length(rx,ry,x,y) : 0;
  double lb = width-get_length(bx,by,x,y)>0 ? width-get_length(bx,by,x,y) : 0;
  double lg = width-get_length(gx,gy,x,y)>0 ? width-get_length(gx,gy,x,y) : 0;
  
  int r = 255*lr/(lr+lb+lg);
  int b = 255*lb/(lr+lb+lg);
  int g = 255*lg/(lr+lb+lg);
  
  printf("\033[38;2;%d;%d;%dm██\033[0m",r,g,b);
}

void triangle(int scale){
  width*=scale;
  height*=scale;

  for(int i=height;i>0;i--){
    //y=f(x)=-(height/(width/2))*x+height
    //w=x when y=i
    //w=x=(y-height)/(-height/(width/2))=-((width/2)/height)*y+width/2
    int w=-0.58*i+width/2;
    for(int j=1;j<=width;j++){
      if(j<width/2-w || j>width/2+w){
        printf("  ");
      }
      else{
        point(j,i);
      }
    }
    printf("\n");
  }
  width/=scale;
  height/=scale;
}

int main(){
  triangle(1);
  return 0;
}
