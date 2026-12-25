//a rotating donet
//1.build the donet
//2.rotating
//3.build the light tracing
//4.show the donet on the screen 
#include<stdio.h>
#include<math.h>
#include <stdlib.h>

//1.build the donet
//the way to bulid the donet
//is to give a function
//this function can calculate
//if the given point is in the donet

struct Point{
  double x;
  double y;
  double z;
};
//1.build the donet
//the way to bulid the donet
//is to give the edge of the donet
int step=5;
double R1=10.0;
double R2=5.0;
struct Point* donet(){ 
  int size = 360/step*360/step;
  struct Point* points = malloc(sizeof(struct Point)*size);
  int i=0;
  for(double r1=0;r1<3.14*2;r1+=step){
    for(double r2=0;r2<3.14*2;r2+=step){
      points[i].x=(R1+R2*cos(r2))*cos(r1);
      points[i].y=R2*sin(r2);
      points[i].z=(R1+R2*cos(r2))*sin(r1);
      i++;
    }
  }
  return points;
}

int main(){
  struct Point* points=donet();
  return 0;
}
