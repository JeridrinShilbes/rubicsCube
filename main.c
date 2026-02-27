#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include "raylib.h"


// #define HEIGHT 101
// #define WIDTH 101
#define HEIGHT 770
#define WIDTH 1090
#define TILE_SIZE 1
#define SCREEN_WIDTH  (WIDTH * TILE_SIZE)
#define SCREEN_HEIGHT (HEIGHT * TILE_SIZE)

char* CLR_SCRN_ANSI="\e[1;1H\e[2J";

#define TILE "   "
#define FRAME_RATE 60
#define CAM_X 0
#define CAM_Y 0
#define CAM_Z -500
#define FOV 400.0f
#define SQUARESIZE 200
#define Z_VELOCITY 10.0f


typedef struct{
    float x;
    float y;
    float z;
}Vec3;

Vec3 CustomModel[] = {
    (Vec3){200.00,200.00,-200.00},
    (Vec3){200.00,-200.00,-200.00},
    (Vec3){-200.00,-200.00,-200.00},
    (Vec3){-200.00,200.00,-200.00},
    (Vec3){200.00,200.00,200.00},
    (Vec3){200.00,-200.00,200.00},
    (Vec3){-200.00,-200.00,200.00},
    (Vec3){-200.00,200.00,200.00}
};
int modelEdges[][2] = {
    {0,1},
    {1,2},
    {2,3},
    {3,0},
    {4,5},
    {5,6},
    {6,7},
    {7,4},
    {0,4},
    {1,5},
    {2,6},
    {3,7}
};
const int VertexCount = 8;
const int EdgeCount   = 12;

bool RotateX=false;
bool RotateY=false;
bool RotateZ=false;
bool MoveBack=false;
bool axisVisible=false;


bool* init();
void renderFrame(bool* state);
void plot(bool* state,int x,int y);
void drawAxis();
void drawPoint(int x,int y);
void chckState(bool* state);
void drawShape(bool* state,Vec3 square[],int vertices);
void connectEdges(bool* state,Vec3 square[],int edges[][2],int edgnum);
void drawDot(bool* state,int x,int y);
void moveSquareBack(Vec3 square[],int vertices);
void clearScreen();
void clearState(bool* state);
void drawLine(bool* state,int x0,int y0,int x1,int y1);
void transRotateX(float deg,Vec3 square[],int vertices);
void transRotateY(float deg,Vec3 square[],int vertices);
void transRotateZ(float deg,Vec3 square[],int vertices);
void connctDots(bool* state,Vec3 square[],int vertices);
void handleKeyPresses();

int absSub(int a,int b){return (a>b)?a-b:b-a;}
int pixl(int x,int y){return (((HEIGHT/2)+(-1*y))*WIDTH)+((WIDTH/2)+x);}


int main()
{
    bool* state=init();
    //     usleep(1000000/FRAME_RATE);

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Grid Renderer");
    SetTargetFPS(FRAME_RATE);
    while (!WindowShouldClose())
    {
        handleKeyPresses();
        BeginDrawing();
        ClearBackground(BLACK);
        drawShape(state,CustomModel,VertexCount);
        connectEdges(state,CustomModel,modelEdges,EdgeCount);
        renderFrame(state);
        if(axisVisible)drawAxis();
        if(MoveBack)moveSquareBack(CustomModel,VertexCount);
        if(RotateX)transRotateX(40.0f,CustomModel,VertexCount);
        if(RotateY)transRotateY(40.0f,CustomModel,VertexCount);
        if(RotateZ)transRotateZ(40.0f,CustomModel,VertexCount);
        EndDrawing();
    }
    CloseWindow();
}

//func to rendere screen
void renderFrame(bool* state)
{
    for(int i=0;i<HEIGHT;i++)
    {
        for(int j=0;j<WIDTH;j++)
        {
            Color color=(state[(i*WIDTH) +j])?GREEN:BLACK;
            DrawRectangle(j*TILE_SIZE,i*TILE_SIZE,TILE_SIZE,TILE_SIZE,color);
        }
    }
    clearState(state);
    return;
}

//function to initialise the array
bool* init()
{
    bool* output=(bool*) malloc((HEIGHT * WIDTH)*sizeof(bool));
    for(int i=0;i<HEIGHT*WIDTH;i++)output[i]=false;
    return output;
}

//function to drawpoint on screen
void drawPoint(int x,int y)
{
    if(x >= WIDTH/2 || x < -WIDTH/2 || y >= HEIGHT/2 || y < -HEIGHT/2) return;
    int Y=HEIGHT/2 -y;
    int X=WIDTH/2 +x;
    DrawRectangle(X*TILE_SIZE,Y*TILE_SIZE,TILE_SIZE,TILE_SIZE,WHITE);
}
//function to draw the coordinate axis (just fr debugging)
void drawAxis( )
{
    int maxX=(WIDTH/2);
    int maxY=(HEIGHT/2);
    int minX=maxX*-1;
    int minY=maxY*-1;
    for(int i=minX;i<maxX;i++)drawPoint(i,0);
    for(int i=minY;i<maxY;i++)drawPoint(0,i);
    // printf("%d\n",maxX + (minX*-1) +1);
    // printf("%d\n",maxY + (minY*-1) +1);
    return;
}


//function to check array for (***debugging only***)
void chckState(bool* state)
{
    for(int i=0;i<HEIGHT;i++)
    {
        for(int j=0;j<WIDTH;j++)
        {
            if(state[(i*HEIGHT)+j])
            {
                printf("%d \n",(i*WIDTH)+j);
            }
        }
    }
}

//function to plot a point on graph
void plot(bool* state,int x,int y)
{
    if(x >= WIDTH/2 || x < -WIDTH/2 || y >= HEIGHT/2 || y < -HEIGHT/2) return;
    state[pixl(x,y)]=true;
}

//function to draw square
void drawShape(bool* state,Vec3 square[],int vertices)
{

    for(int i=0;i<vertices;i++)
    {
        Vec3 point=square[i];
        float x= point.x-CAM_X;
        float y= point.y-CAM_Y;
        float z= point.z-CAM_Z;
        if(z<1.0f)z=1.0f;
        int X=(int) (x*FOV)/z;
        int Y=(int) (y*FOV)/z;
        printf("#Point: %d %d\n",X,Y);
        drawDot(state,X,Y);
        // plot(state,X,Y);
    }
}

//function to draw dot
void drawDot(bool* state,int x,int y)
{
    for(int i=-10;i<=10;i++)
    {
        for(int j=-10;j<=10;j++)
        {
            if(y<-1*(HEIGHT/2) || y>(HEIGHT/2))continue;
            if(x<-1*(WIDTH/2) || x>(WIDTH/2))continue;
            plot(state,x+j,y+i);
        }
    }
}


//function that move square by one
void moveSquareBack(Vec3 square[],int vertices)
{
    for(int i=0;i<vertices;i++)
    {
        float dz= Z_VELOCITY / FRAME_RATE;
        square[i].z+=dz;
    }
}

//funciton to clear screen
void clearScreen()
{
	write(STDOUT_FILENO,CLR_SCRN_ANSI,12);
}

//function to reset state
void clearState(bool* state)
{
    for(int i=0;i<HEIGHT*WIDTH;i++)
    {
        state[i]=false;
    }
}

//function to plot line

void drawLine(bool* state,int x0,int y0,int x1,int y1)
{
    plot(state,x0,y0);
    //edge case for vertical lines
    if(x0==x1)
    {
        if(y0==y1)return;
        int dy=absSub(y0,y1);
        int diry=(y0>y1)?-1:1;
        int y=y0;
        for(int i =0;i<dy;i++)
        {
            plot(state,x0,y);
            y+=diry;
        }
        return;
    }
    int dx=absSub(x0,x1);
    int dy=absSub(y0,y1);
    int dirx=(x0>x1)?-1:1;
    int diry=(y0>y1)?-1:1;
    //steep case
    bool steep=dy> dx;
    if(steep)
    {
        int temp;
        temp=y0;
        y0=x0;
        x0=temp;
        temp=y1;
        y1=x1;
        x1=temp;
        temp=dy;
        dy=dx;
        dx=temp;
        temp=diry;
        diry=dirx;
        dirx=temp;
    }
    int d = 2*dy - dx;
    int incrE = 2*dy; //east pixl
    int incrNE = 2*(dy - dx);//northeast pixl
    int x=x0;
    int y=y0;
    for(int i=0;i<dx;i++)
    {
        x+=dirx;
        if(d<0)
        {
            d+=incrE;
        }
        else{
            d+=incrNE;
            y+=diry;
        }
        if(steep){plot(state,y,x);}
        else plot(state,x,y);
  }


}


void connctDots(bool* state,Vec3 square[],int vertices)
{
    for(int i=0;i<vertices;i++)
    {
        for(int j=0;j<vertices;j++)
        {
            if(j==i)continue;
            Vec3 point0=square[i];
            Vec3 point1=square[j];
            int x0=point0.x-CAM_X;
            int y0=point0.y-CAM_Y;
            int z0=point0.z-CAM_Z;
            int X0=(int) (x0*FOV)/z0;
            int Y0=(int) (y0*FOV)/z0;
            int x1=point1.x-CAM_X;
            int y1=point1.y-CAM_Y;
            int z1=point1.z-CAM_Z;
            int X1=(int) (x1*FOV)/z1;
            int Y1=(int) (y1*FOV)/z1;
            drawLine(state,X0,Y0,X1,Y1);
        }
    }
}

void connectEdges(bool* state,Vec3 square[],int edges[][2],int edgnum)
{
    for(int edg=0;edg<edgnum;edg++)
    {
        int i=edges[edg][0];
        int j=edges[edg][1];
        Vec3 point1=square[i];
        Vec3 point2=square[j];
        int x0=point1.x-CAM_X;
        int y0=point1.y-CAM_Y;
        int z0=point1.z-CAM_Z;
        int X0=(int) (x0*FOV)/z0;
        int Y0=(int) (y0*FOV)/z0;
        int x1=point2.x-CAM_X;
        int y1=point2.y-CAM_Y;
        int z1=point2.z-CAM_Z;
        int X1=(int) (x1*FOV)/z1;
        int Y1=(int) (y1*FOV)/z1;
        printf("%d %d %d %d \n",X0,Y0,X1,Y1);
        drawLine(state,X0,Y0,X1,Y1);
    }
}


void transRotateX(float deg,Vec3 square[],int vertices)
{
    float dθ=deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x;
        float y=square[i].y;
        float z=square[i].z;
        float Y = y* cos(radian) - z * sin(radian);
        float Z = z* cos(radian) + y * sin(radian);
        square[i].y=Y;
        square[i].z=Z;
    }
}
void transRotateY(float deg,Vec3 square[],int vertices)
{
    float dθ=deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x;
        float y=square[i].y;
        float z=square[i].z;
        float X = x* cos(radian) - z * sin(radian);
        float Z = z* cos(radian) + x * sin(radian);
        square[i].x=X;
        square[i].z=Z;
    }
}
void transRotateZ(float deg,Vec3 square[],int vertices)
{
    float dθ=deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x;
        float y=square[i].y;
        float z=square[i].z;
        float X = x* cos(radian) - y * sin(radian);
        float Y = y* cos(radian) + x * sin(radian);
        square[i].x=X;
        square[i].y=Y;
    }
}
//function to handle keypresses
void handleKeyPresses()
{
    if(IsKeyPressed(KEY_X))RotateX=!RotateX;
    if(IsKeyPressed(KEY_Y))RotateY=!RotateY;
    if(IsKeyPressed(KEY_Z))RotateZ=!RotateZ;
    if(IsKeyPressed(KEY_T))axisVisible=!axisVisible;
    if(IsKeyPressed(KEY_A))
    {
        RotateX=true;
        RotateY=true;
        RotateZ=true;
    }
    if(IsKeyPressed(KEY_S))
    {
        RotateX=false;
        RotateY=false;
        RotateZ=false;
    }
}