#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include "raylib.h"

typedef struct{
    float x;
    float y;
    float z;
}Vec3;

//alt replace 32 -to do
Vec3 CustomModel[216] = {
    // --- FRONT  ---
    (Vec3){-300,300,-300}, (Vec3){-100,300,-300}, (Vec3){-100,100,-300}, (Vec3){-300,100,-300},
    (Vec3){-100,300,-300}, (Vec3){100,300,-300}, (Vec3){100,100,-300}, (Vec3){-100,100,-300},
    (Vec3){100,300,-300}, (Vec3){300,300,-300}, (Vec3){300,100,-300}, (Vec3){100,100,-300},
    (Vec3){-300,100,-300}, (Vec3){-100,100,-300}, (Vec3){-100,-100,-300}, (Vec3){-300,-100,-300},
    (Vec3){-100,100,-300}, (Vec3){100,100,-300}, (Vec3){100,-100,-300}, (Vec3){-100,-100,-300},
    (Vec3){100,100,-300}, (Vec3){300,100,-300}, (Vec3){300,-100,-300}, (Vec3){100,-100,-300},
    (Vec3){-300,-100,-300}, (Vec3){-100,-100,-300}, (Vec3){-100,-300,-300}, (Vec3){-300,-300,-300},
    (Vec3){-100,-100,-300}, (Vec3){100,-100,-300}, (Vec3){100,-300,-300}, (Vec3){-100,-300,-300},
    (Vec3){100,-100,-300}, (Vec3){300,-100,-300}, (Vec3){300,-300,-300}, (Vec3){100,-300,-300},

    // --- BACK (Z = 300) ---
    (Vec3){300,300,300}, (Vec3){100,300,300}, (Vec3){100,100,300}, (Vec3){300,100,300},
    (Vec3){100,300,300}, (Vec3){-100,300,300}, (Vec3){-100,100,300}, (Vec3){100,100,300},
    (Vec3){-100,300,300}, (Vec3){-300,300,300}, (Vec3){-300,100,300}, (Vec3){-100,100,300},
    (Vec3){300,100,300}, (Vec3){100,100,300}, (Vec3){100,-100,300}, (Vec3){300,-100,300},
    (Vec3){100,100,300}, (Vec3){-100,100,300}, (Vec3){-100,-100,300}, (Vec3){100,-100,300},
    (Vec3){-100,100,300}, (Vec3){-300,100,300}, (Vec3){-300,-100,300}, (Vec3){-100,-100,300},
    (Vec3){300,-100,300}, (Vec3){100,-100,300}, (Vec3){100,-300,300}, (Vec3){300,-300,300},
    (Vec3){100,-100,300}, (Vec3){-100,-100,300}, (Vec3){-100,-300,300}, (Vec3){100,-300,300},
    (Vec3){-100,-100,300}, (Vec3){-300,-100,300}, (Vec3){-300,-300,300}, (Vec3){-100,-300,300},

    // --- TOP (Y = 300) ---
    (Vec3){300,300,300}, (Vec3){100,300,300}, (Vec3){100,300,100}, (Vec3){300,300,100},
    (Vec3){100,300,300}, (Vec3){-100,300,300}, (Vec3){-100,300,100}, (Vec3){100,300,100},
    (Vec3){-100,300,300}, (Vec3){-300,300,300}, (Vec3){-300,300,100}, (Vec3){-100,300,100},
    (Vec3){300,300,100}, (Vec3){100,300,100}, (Vec3){100,300,-100}, (Vec3){300,300,-100},
    (Vec3){100,300,100}, (Vec3){-100,300,100}, (Vec3) {-100,300,-100}, (Vec3){100,300,-100},
    (Vec3){-100,300,100}, (Vec3){-300,300,100}, (Vec3){-300,300,-100}, (Vec3){-100,300,-100},
    (Vec3){300,300,-100}, (Vec3){100,300,-100}, (Vec3){100,300,-300}, (Vec3){300,300,-300},
    (Vec3){100,300,-100}, (Vec3){-100,300,-100}, (Vec3){-100,300,-300}, (Vec3){100,300,-300},
    (Vec3){-100,300,-100}, (Vec3){-300,300,-100}, (Vec3){-300,300,-300}, (Vec3){-100,300,-300},

    // --- BOTTOM (Y = -300) ---
    (Vec3){300,-300,-300}, (Vec3){100,-300,-300}, (Vec3){100,-300,-100}, (Vec3){300,-300,-100},
    (Vec3){100,-300,-300}, (Vec3){-100,-300,-300}, (Vec3){-100,-300,-100}, (Vec3){100,-300,-100},
    (Vec3){-100,-300,-300}, (Vec3){-300,-300,-300}, (Vec3){-300,-300,-100}, (Vec3){-100,-300,-100},
    (Vec3){300,-300,-100}, (Vec3){100,-300,-100}, (Vec3){100,-300,100}, (Vec3){300,-300,100},
    (Vec3){100,-300,-100}, (Vec3){-100,-300,-100}, (Vec3){-100,-300,100}, (Vec3){100,-300,100},
    (Vec3){-100,-300,-100}, (Vec3){-300,-300,-100}, (Vec3){-300,-300,100}, (Vec3){-100,-300,100},
    (Vec3){300,-300,100}, (Vec3){100,-300,100}, (Vec3){100,-300,300}, (Vec3){300,-300,300},
    (Vec3){100,-300,100}, (Vec3){-100,-300,100}, (Vec3){-100,-300,300}, (Vec3){100,-300,300},
    (Vec3){-100,-300,100}, (Vec3){-300,-300,100}, (Vec3){-300,-300,300}, (Vec3){-100,-300,300},

    // --- RIGHT ( X = 300) ---
    (Vec3){300,300,300}, (Vec3){300,300,100}, (Vec3){300,100,100}, (Vec3){300,100,300},
    (Vec3){300,300,100}, (Vec3){300,300,-100}, (Vec3){300,100,-100}, (Vec3){300,100,100},
    (Vec3){300,300,-100}, (Vec3){300,300,-300}, (Vec3){300,100,-300}, (Vec3){300,100,-100},
    (Vec3){300,100,300}, (Vec3){300,100,100}, (Vec3){300,-100,100}, (Vec3){300,-100,300},
    (Vec3){300,100,100}, (Vec3){300,100,-100}, (Vec3){300,-100,-100}, (Vec3){300,-100,100},
    (Vec3){300,100,-100}, (Vec3){300,100,-300}, (Vec3){300,-100,-300}, (Vec3){300,-100,-100},
    (Vec3){300,-100,300}, (Vec3){300,-100,100}, (Vec3){300,-300,100}, (Vec3){300,-300,300},
    (Vec3){300,-100,100}, (Vec3){300,-100,-100}, (Vec3){300,-300,-100}, (Vec3){300,-300,100},
    (Vec3){300,-100,-100}, (Vec3){300,-100,-300}, (Vec3){300,-300,-300}, (Vec3){300,-300,-100},

    // --- LEFT (X = -300) ---
    (Vec3){-300,300,-300}, (Vec3){-300,300,-100}, (Vec3){-300,100,-100}, (Vec3){-300,100,-300},
    (Vec3){-300,300,-100}, (Vec3){-300,300,100}, (Vec3){-300,100,100}, (Vec3){-300,100,-100},
    (Vec3){-300,300,100}, (Vec3){-300,300,300}, (Vec3){-300,100,300}, (Vec3){-300,100,100},
    (Vec3){-300,100,-300}, (Vec3){-300,100,-100}, (Vec3){-300,-100,-100}, (Vec3){-300,-100,-300},
    (Vec3){-300,100,-100}, (Vec3){-300,100,100}, (Vec3){-300,-100,100}, (Vec3){-300,-100,-100},
    (Vec3){-300,100,100}, (Vec3){-300,100,300}, (Vec3){-300,-100,300}, (Vec3){-300,-100,100},
    (Vec3){-300,-100,-300}, (Vec3){-300,-100,-100}, (Vec3){-300,-300,-100}, (Vec3){-300,-300,-300},
    (Vec3){-300,-100,-100}, (Vec3){-300,-100,100}, (Vec3){-300,-300,100}, (Vec3){-300,-300,-100},
    (Vec3){-300,-100,100}, (Vec3){-300,-100,300}, (Vec3){-300,-300,300}, (Vec3){-300,-300,100}
};

typedef struct {
    int v[4]; 
    Color color;
    bool visible;
} Face;
typedef enum{RED_FACE,ORANGE_FACE,YELLOW_FACE,WHITE_FACE,BLUE_FACE,DARKGREEN_FACE}FACE_NUM;
// Total squares: 54 (9 per face * 6 faces)
Face cubeFaces[6][9] = {
    {
    // --- FRONT (Indices 0-35) : RED ---
        {{0, 1, 2, 3}, RED, false}, {{4, 5, 6, 7}, RED, false}, {{8, 9, 10, 11}, RED, false},
        {{12, 13, 14, 15}, RED, false}, {{16, 17, 18, 19}, RED, false}, {{20, 21, 22, 23}, RED, false},
        {{24, 25, 26, 27}, RED, false}, {{28, 29, 30, 31}, RED, false}, {{32, 33, 34, 35}, RED, false}
    },

    // --- BACK (Indx 36-71) : ORANGE ---
    {
        {{36, 37, 38, 39}, ORANGE, false}, {{40, 41, 42, 43}, ORANGE, false}, {{44, 45, 46, 47}, ORANGE, false},
        {{48, 49, 50, 51}, ORANGE, false}, {{52, 53, 54, 55}, ORANGE, false}, {{56, 57, 58, 59}, ORANGE, false},
        {{60, 61, 62, 63}, ORANGE, false}, {{64, 65, 66, 67}, ORANGE, false}, {{68, 69, 70, 71}, ORANGE, false}
    },

    // --- TOP (Indx 72-107) : YELOOW ---
    {
    {{72, 73, 74, 75}, YELLOW, false}, {{76, 77, 78, 79}, YELLOW, false}, {{80, 81, 82, 83}, YELLOW, false},
    {{84, 85, 86, 87}, YELLOW, false}, {{88, 89, 90, 91}, YELLOW, false}, {{92, 93, 94, 95}, YELLOW, false},
    {{96, 97, 98, 99}, YELLOW, false}, {{100, 101, 102, 103}, YELLOW, false}, {{104, 105, 106, 107}, YELLOW, false}
    },

    // --- BOTTOM (Indices 108-143) : WHITE ---
    {
        {{108, 109, 110, 111}, WHITE, false}, {{112, 113, 114, 115}, WHITE, false}, {{116, 117, 118, 119}, WHITE, false},
        {{120, 121, 122, 123}, WHITE, false}, {{124, 125, 126, 127}, WHITE, false}, {{128, 129, 130, 131}, WHITE, false},
        {{132, 133, 134, 135}, WHITE, false}, {{136, 137, 138, 139}, WHITE, false}, {{140, 141, 142, 143}, WHITE, false}
    },   

    // --- RIGHT (Indices 144-179) : BLUE ---
    {
        {{144, 145, 146, 147}, DARKGREEN, false}, {{148, 149, 150, 151}, DARKGREEN, false}, {{152, 153, 154, 155}, DARKGREEN, false},
        {{156, 157, 158, 159}, DARKGREEN, false}, {{160, 161, 162, 163}, DARKGREEN, false}, {{164, 165, 166, 167}, DARKGREEN, false},
        {{168, 169, 170, 171}, DARKGREEN, false}, {{172, 173, 174, 175}, DARKGREEN, false}, {{176, 177, 178, 179}, DARKGREEN, false},
    },
    // --- LEFT (Indices 180-215) : DARKGREEN ---
    {
        {{180, 181, 182, 183}, BLUE, false}, {{184, 185, 186, 187}, BLUE, false}, {{188, 189, 190, 191}, BLUE, false},
        {{192, 193, 194, 195}, BLUE, false}, {{196, 197, 198, 199}, BLUE, false}, {{200, 201, 202, 203}, BLUE, false},
        {{204, 205, 206, 207}, BLUE, false}, {{208, 209, 210, 211}, BLUE, false}, {{212, 213, 214, 215}, BLUE, false}
    }
};
const int FACECOUNT=54;
const int VertexCount = 216;

#define HEIGHT 770
#define WIDTH 1090
#define TILE_SIZE 1
#define SCREEN_WIDTH  (WIDTH * TILE_SIZE)
#define SCREEN_HEIGHT (HEIGHT * TILE_SIZE)


#define TILE "   "
#define FRAME_RATE 60
#define CAM_X 0
#define CAM_Y 0
#define CAM_Z -1000
#define FOV 400.0f
#define Z_VELOCITY 100.0f

const Color BACKGROUND=(Color){221, 228, 240,255};





bool RotateX; 
bool RotateY; 
bool RotateZ;
bool MoveBack; 
bool axisVisible; 
bool debugMode;
bool MOVEMENT_TURNED_ON;
int display=-1;//display one for debug mode (point/vettex)
char currentMoving='n';

bool* init();
void renderFrame(bool* state);
void plot(bool* state,int x,int y);
void drawAxis();
void drawPoint(int x,int y);
void chckState(bool* state);
void drawShape(bool* state,Vec3 square[],int vertices);
void drawDot(bool* state,int x,int y);
void moveSquareBack(Vec3 square[],int vertices);
void clearState(bool* state);
void drawLine(bool* state,int x0,int y0,int x1,int y1);
void transRotateX(float deg,Vec3 square[],int vertices,bool setup);
void transRotateY(float deg,Vec3 square[],int vertices,bool setup);
void transRotateZ(float deg,Vec3 square[],int vertices,bool setup);
void connctDots(bool* state,Vec3 square[],int vertices);
void handleKeyPresses();
void resetCube();
void updateFaceVisibility(Vec3* square);
void drawFaces(Vec3 square[]);
void performTrans();
void rotateFace(int face);
void performF(int clockwise);



int absSub(int a,int b){return (a>b)?a-b:b-a;}
int pixl(int x,int y){return (((HEIGHT/2)+(-1*y))*WIDTH)+((WIDTH/2)+x);}
void swapVec3(Vec3* a,Vec3* b)
{
    Vec3 temp=*a;
    *a=*b;
    *b=temp;
}
void swapFace(Face* a,Face* b);

int main()
{
    bool* state=init();
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Grid Renderer");
    SetTargetFPS(FRAME_RATE);
    resetCube();
    while (!WindowShouldClose())
    {
        handleKeyPresses();
        updateFaceVisibility(CustomModel); 
        BeginDrawing();
        ClearBackground(BACKGROUND);
        drawFaces(CustomModel); 
        drawShape(state,CustomModel,VertexCount);
        renderFrame(state); 
        performTrans();
        EndDrawing();
    }
    CloseWindow();
}

void resetCube()
{
    Vec3 temp[] = {
    // --- FRONT  ---
    (Vec3){-300,300,-300}, (Vec3){-100,300,-300}, (Vec3){-100,100,-300}, (Vec3){-300,100,-300},
    (Vec3){-100,300,-300}, (Vec3){100,300,-300}, (Vec3){100,100,-300}, (Vec3){-100,100,-300},
    (Vec3){100,300,-300}, (Vec3){300,300,-300}, (Vec3){300,100,-300}, (Vec3){100,100,-300},
    (Vec3){-300,100,-300}, (Vec3){-100,100,-300}, (Vec3){-100,-100,-300}, (Vec3){-300,-100,-300},
    (Vec3){-100,100,-300}, (Vec3){100,100,-300}, (Vec3){100,-100,-300}, (Vec3){-100,-100,-300},
    (Vec3){100,100,-300}, (Vec3){300,100,-300}, (Vec3){300,-100,-300}, (Vec3){100,-100,-300},
    (Vec3){-300,-100,-300}, (Vec3){-100,-100,-300}, (Vec3){-100,-300,-300}, (Vec3){-300,-300,-300},
    (Vec3){-100,-100,-300}, (Vec3){100,-100,-300}, (Vec3){100,-300,-300}, (Vec3){-100,-300,-300},
    (Vec3){100,-100,-300}, (Vec3){300,-100,-300}, (Vec3){300,-300,-300}, (Vec3){100,-300,-300},

    // --- BACK (Z = 300) ---
    (Vec3){300,300,300}, (Vec3){100,300,300}, (Vec3){100,100,300}, (Vec3){300,100,300},
    (Vec3){100,300,300}, (Vec3){-100,300,300}, (Vec3){-100,100,300}, (Vec3){100,100,300},
    (Vec3){-100,300,300}, (Vec3){-300,300,300}, (Vec3){-300,100,300}, (Vec3){-100,100,300},
    (Vec3){300,100,300}, (Vec3){100,100,300}, (Vec3){100,-100,300}, (Vec3){300,-100,300},
    (Vec3){100,100,300}, (Vec3){-100,100,300}, (Vec3){-100,-100,300}, (Vec3){100,-100,300},
    (Vec3){-100,100,300}, (Vec3){-300,100,300}, (Vec3){-300,-100,300}, (Vec3){-100,-100,300},
    (Vec3){300,-100,300}, (Vec3){100,-100,300}, (Vec3){100,-300,300}, (Vec3){300,-300,300},
    (Vec3){100,-100,300}, (Vec3){-100,-100,300}, (Vec3){-100,-300,300}, (Vec3){100,-300,300},
    (Vec3){-100,-100,300}, (Vec3){-300,-100,300}, (Vec3){-300,-300,300}, (Vec3){-100,-300,300},

    // --- TOP (Y = 300) ---
    (Vec3){300,300,300}, (Vec3){100,300,300}, (Vec3){100,300,100}, (Vec3){300,300,100},
    (Vec3){100,300,300}, (Vec3){-100,300,300}, (Vec3){-100,300,100}, (Vec3){100,300,100},
    (Vec3){-100,300,300}, (Vec3){-300,300,300}, (Vec3){-300,300,100}, (Vec3){-100,300,100},
    (Vec3){300,300,100}, (Vec3){100,300,100}, (Vec3){100,300,-100}, (Vec3){300,300,-100},
    (Vec3){100,300,100}, (Vec3){-100,300,100}, (Vec3) {-100,300,-100}, (Vec3){100,300,-100},
    (Vec3){-100,300,100}, (Vec3){-300,300,100}, (Vec3){-300,300,-100}, (Vec3){-100,300,-100},
    (Vec3){300,300,-100}, (Vec3){100,300,-100}, (Vec3){100,300,-300}, (Vec3){300,300,-300},
    (Vec3){100,300,-100}, (Vec3){-100,300,-100}, (Vec3){-100,300,-300}, (Vec3){100,300,-300},
    (Vec3){-100,300,-100}, (Vec3){-300,300,-100}, (Vec3){-300,300,-300}, (Vec3){-100,300,-300},

    // --- BOTTOM (Y = -300) ---
    (Vec3){300,-300,-300}, (Vec3){100,-300,-300}, (Vec3){100,-300,-100}, (Vec3){300,-300,-100},
    (Vec3){100,-300,-300}, (Vec3){-100,-300,-300}, (Vec3){-100,-300,-100}, (Vec3){100,-300,-100},
    (Vec3){-100,-300,-300}, (Vec3){-300,-300,-300}, (Vec3){-300,-300,-100}, (Vec3){-100,-300,-100},
    (Vec3){300,-300,-100}, (Vec3){100,-300,-100}, (Vec3){100,-300,100}, (Vec3){300,-300,100},
    (Vec3){100,-300,-100}, (Vec3){-100,-300,-100}, (Vec3){-100,-300,100}, (Vec3){100,-300,100},
    (Vec3){-100,-300,-100}, (Vec3){-300,-300,-100}, (Vec3){-300,-300,100}, (Vec3){-100,-300,100},
    (Vec3){300,-300,100}, (Vec3){100,-300,100}, (Vec3){100,-300,300}, (Vec3){300,-300,300},
    (Vec3){100,-300,100}, (Vec3){-100,-300,100}, (Vec3){-100,-300,300}, (Vec3){100,-300,300},
    (Vec3){-100,-300,100}, (Vec3){-300,-300,100}, (Vec3){-300,-300,300}, (Vec3){-100,-300,300},

    // --- RIGHT ( X = 300) ---
    (Vec3){300,300,300}, (Vec3){300,300,100}, (Vec3){300,100,100}, (Vec3){300,100,300},
    (Vec3){300,300,100}, (Vec3){300,300,-100}, (Vec3){300,100,-100}, (Vec3){300,100,100},
    (Vec3){300,300,-100}, (Vec3){300,300,-300}, (Vec3){300,100,-300}, (Vec3){300,100,-100},
    (Vec3){300,100,300}, (Vec3){300,100,100}, (Vec3){300,-100,100}, (Vec3){300,-100,300},
    (Vec3){300,100,100}, (Vec3){300,100,-100}, (Vec3){300,-100,-100}, (Vec3){300,-100,100},
    (Vec3){300,100,-100}, (Vec3){300,100,-300}, (Vec3){300,-100,-300}, (Vec3){300,-100,-100},
    (Vec3){300,-100,300}, (Vec3){300,-100,100}, (Vec3){300,-300,100}, (Vec3){300,-300,300},
    (Vec3){300,-100,100}, (Vec3){300,-100,-100}, (Vec3){300,-300,-100}, (Vec3){300,-300,100},
    (Vec3){300,-100,-100}, (Vec3){300,-100,-300}, (Vec3){300,-300,-300}, (Vec3){300,-300,-100},

    // --- LEFT (X = -300) ---
    (Vec3){-300,300,-300}, (Vec3){-300,300,-100}, (Vec3){-300,100,-100}, (Vec3){-300,100,-300},
    (Vec3){-300,300,-100}, (Vec3){-300,300,100}, (Vec3){-300,100,100}, (Vec3){-300,100,-100},
    (Vec3){-300,300,100}, (Vec3){-300,300,300}, (Vec3){-300,100,300}, (Vec3){-300,100,100},
    (Vec3){-300,100,-300}, (Vec3){-300,100,-100}, (Vec3){-300,-100,-100}, (Vec3){-300,-100,-300},
    (Vec3){-300,100,-100}, (Vec3){-300,100,100}, (Vec3){-300,-100,100}, (Vec3){-300,-100,-100},
    (Vec3){-300,100,100}, (Vec3){-300,100,300}, (Vec3){-300,-100,300}, (Vec3){-300,-100,100},
    (Vec3){-300,-100,-300}, (Vec3){-300,-100,-100}, (Vec3){-300,-300,-100}, (Vec3){-300,-300,-300},
    (Vec3){-300,-100,-100}, (Vec3){-300,-100,100}, (Vec3){-300,-300,100}, (Vec3){-300,-300,-100},
    (Vec3){-300,-100,100}, (Vec3){-300,-100,300}, (Vec3){-300,-300,300}, (Vec3){-300,-300,100}
    };
    for(int i=0;i<216;i++)
    {
        CustomModel[i]=temp[i];
    }


    // transRotateX(90.0f,CustomModel,VertexCount,true);
    // transRotateY(-45.0f,CustomModel,VertexCount,true);
    // transRotateZ(90.0f,CustomModel,VertexCount,true);


    MoveBack=false;
    RotateX=false;
    RotateY=false;
    RotateZ=false;
    axisVisible=false;
    MOVEMENT_TURNED_ON=false;
}



void updateFaceVisibility(Vec3* square) {
    for (int f = 0; f < FACECOUNT; f++) {
        Vec3 p0 = square[cubeFaces[f/9][f%9].v[0]];
        Vec3 p1 = square[cubeFaces[f/9][f%9].v[1]];
        Vec3 p2 = square[cubeFaces[f/9][f%9].v[2]];


        Vec3 v1 = {p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};
        Vec3 v2 = {p2.x - p1.x, p2.y - p1.y, p2.z - p1.z};
        Vec3 normal = {
            v1.y * v2.z - v1.z * v2.y,
            v1.z * v2.x - v1.x * v2.z,
            v1.x * v2.y - v1.y * v2.x
        };


        Vec3 center = {0, 0, 0};
        for (int i = 0; i < 8; i++) { 
            center.x += square[i*27].x; center.y += square[i*27].y; center.z += square[i*27].z;
        }
        center.x /= 8.0f; center.y /= 8.0f; center.z /= 8.0f;


        Vec3 outward = {p0.x - center.x, p0.y - center.y, p0.z - center.z};
        if ((normal.x * outward.x + normal.y * outward.y + normal.z * outward.z) < 0) {
            normal.x = -normal.x; normal.y = -normal.y; normal.z = -normal.z;
        }


        Vec3 view = {CAM_X - p0.x, CAM_Y - p0.y, CAM_Z - p0.z};
        float dot = normal.x * view.x + normal.y * view.y + normal.z * view.z;
        
        cubeFaces[f/9][f%9].visible = (dot > 0);
    }
}


void drawFaces(Vec3 square[]) {
    for (int f = 0; f < FACECOUNT; f++) {
        if (cubeFaces[f/9][f%9].visible) {
            Vector2 v[4];
            for (int i = 0; i < 4; i++) {
                Vec3 p = square[cubeFaces[f/9][f%9].v[i]];
                float x = p.x - CAM_X; float y = p.y - CAM_Y; float z = p.z - CAM_Z;
                if(z < 1.0f) z = 1.0f;
                int X = (int)((x * FOV) / z);
                int Y = (int)((y * FOV) / z);
                

                v[i].x = (float)((WIDTH / 2) + X) * TILE_SIZE;
                v[i].y = (float)((HEIGHT / 2) - Y) * TILE_SIZE;
            }
            DrawTriangle(v[0], v[1], v[2], cubeFaces[f/9][f%9].color);
            DrawTriangle(v[0], v[2], v[1], cubeFaces[f/9][f%9].color);
            DrawTriangle(v[0], v[2], v[3], cubeFaces[f/9][f%9].color);
            DrawTriangle(v[0], v[3], v[2], cubeFaces[f/9][f%9].color);
            DrawLineV(v[0],v[1],BLACK);
            DrawLineV(v[1],v[2],BLACK);
            DrawLineV(v[2],v[3],BLACK);
            DrawLineV(v[3],v[0],BLACK);
        }
    }
}



void renderFrame(bool* state)
{
    for(int i=0;i<HEIGHT;i++)
    {
        for(int j=0;j<WIDTH;j++)
        {
            if (state[(i*WIDTH) + j]) {
                DrawRectangle(j*TILE_SIZE,i*TILE_SIZE,TILE_SIZE,TILE_SIZE,BLACK);
            }
        }
    }
    clearState(state);
    return;
}

bool* init()
{
    bool* output=(bool*) malloc((HEIGHT * WIDTH)*sizeof(bool));
    for(int i=0;i<HEIGHT*WIDTH;i++)output[i]=false;
    return output;
}

void drawPoint(int x,int y)
{
    if(x >= WIDTH/2 || x < -WIDTH/2 || y >= HEIGHT/2 || y < -HEIGHT/2) return;
    int Y=HEIGHT/2 -y ;
    int X=WIDTH/2 +x;
    DrawRectangle(X*TILE_SIZE,Y*TILE_SIZE,TILE_SIZE,TILE_SIZE,(Color){57, 255, 20,255});
}

void drawAxis( )
{
    int maxX=(WIDTH/2); int maxY=(HEIGHT/2);
    int minX=maxX*-1; int minY=maxY*-1;
    for(int i=minX;i<maxX;i++)drawPoint(i,0);
    for(int i=minY;i<maxY;i++)drawPoint(0,i);
    return;
}

void chckState(bool* state)
{
    for(int i=0;i<HEIGHT;i++)
    {
        for(int j=0;j<WIDTH;j++)
        {
            if(state[(i*HEIGHT)+j]) printf("%d \n",(i*WIDTH)+j);
        }
    }
}

void plot(bool* state,int x,int y)
{
    if(x >= WIDTH/2 || x < -WIDTH/2 || y >= HEIGHT/2 || y < -HEIGHT/2) return;
    state[pixl(x,y)]=true;
}

void drawShape(bool* state,Vec3 square[],int vertices)
{
    for(int i=0;i<vertices;i++)
    {
        Vec3 point=square[i];
        float x= point.x-CAM_X; float y= point.y-CAM_Y; float z= point.z-CAM_Z;
        if(z<1.0f)z=1.0f;
        int X=(int) (x*FOV)/z;
        int Y=(int) (y*FOV)/z;
        if(debugMode)
        {
            if(i==display || display==-1)
            {
                drawDot(state,X,Y);
                printf("Current: %d\n",i);
            }
        }
    }
}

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

void moveSquareBack(Vec3 square[],int vertices)
{
    for(int i=0;i<vertices;i++)
    {
        float dz= Z_VELOCITY / FRAME_RATE;
        square[i].z+=dz;
    }
}

void clearState(bool* state)
{
    for(int i=0;i<HEIGHT*WIDTH;i++)
    {
        state[i]=false;
    }
}

void drawLine(bool* state,int x0,int y0,int x1,int y1)
{
    plot(state,x0,y0);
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
    bool steep=dy> dx;
    if(steep)
    {
        int temp;
        temp=y0; y0=x0; x0=temp;
        temp=y1; y1=x1; x1=temp;
        temp=dy; dy=dx; dx=temp;
        temp=diry; diry=dirx; dirx=temp;
    }
    int d = 2*dy - dx;
    int incrE = 2*dy; 
    int incrNE = 2*(dy - dx);
    int x=x0;
    int y=y0;
    for(int i=0;i<dx;i++)
    {
        x+=dirx;
        if(d<0) d+=incrE;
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
            int x0=point0.x-CAM_X; int y0=point0.y-CAM_Y; int z0=point0.z-CAM_Z;
            int X0=(int) (x0*FOV)/z0; int Y0=(int) (y0*FOV)/z0;
            int x1=point1.x-CAM_X; int y1=point1.y-CAM_Y; int z1=point1.z-CAM_Z;
            int X1=(int) (x1*FOV)/z1; int Y1=(int) (y1*FOV)/z1;
            drawLine(state,X0,Y0,X1,Y1);
        }
    }
}

void transRotateX(float deg,Vec3 square[],int vertices,bool setup)
{
    float dθ=(setup)?deg:deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x; float y=square[i].y; float z=square[i].z;
        float Y = y* cos(radian) - z * sin(radian);
        float Z = z* cos(radian) + y * sin(radian);
        square[i].y=Y; square[i].z=Z;
    }
}

void transRotateY(float deg,Vec3 square[],int vertices,bool setup)
{
    float dθ=(setup)?deg:deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x; float y=square[i].y; float z=square[i].z;
        float X = x* cos(radian) - z * sin(radian);
        float Z = z* cos(radian) + x * sin(radian);
        square[i].x=X; square[i].z=Z;
    }
}

void transRotateZ(float deg,Vec3 square[],int vertices,bool setup)
{
    float dθ=(setup)?deg:deg/FRAME_RATE;
    float radian=  dθ * (M_PI/180.0f);
    for(int i=0;i<vertices;i++)
    {
        float x=square[i].x; float y=square[i].y; float z=square[i].z;
        float X = x* cos(radian) - y * sin(radian);
        float Y = y* cos(radian) + x * sin(radian);
        square[i].x=X; square[i].y=Y;
    }
}

void handleKeyPresses()
{
    if(IsKeyPressed(KEY_ENTER))MOVEMENT_TURNED_ON=!MOVEMENT_TURNED_ON;;
    if(MOVEMENT_TURNED_ON)
    {
        if(IsKeyPressed(KEY_R))currentMoving='r';
        if(IsKeyPressed(KEY_D))currentMoving='d';
        if(IsKeyPressed(KEY_SPACE))
        {
            switch(currentMoving)
            {
                case 'f':
                    performF(true);
                    break;
                case 'd':
                    rotateFace(3);
            }
        }
    }
    else{
        if(IsKeyPressed(KEY_X))RotateX=!RotateX;
        if(IsKeyPressed(KEY_Y))RotateY=!RotateY;
        if(IsKeyPressed(KEY_Z))RotateZ=!RotateZ;
        if(IsKeyPressed(KEY_T))axisVisible=!axisVisible;
        if(IsKeyPressed(KEY_M))MoveBack=!MoveBack;
        if(IsKeyPressed(KEY_D))
        {
            debugMode=!debugMode;
            display=-1;
        }
        if(IsKeyPressed(KEY_R))resetCube();
        if(IsKeyPressed(KEY_A))
        {
            bool r=!(RotateX || RotateY || RotateZ);
            RotateX=r; RotateY=r; RotateZ=r;
        }
        if(IsKeyPressed(KEY_UP))display=(display+1)%VertexCount;
        if(IsKeyPressed(KEY_DOWN))if(display)display--;
    }
}

void performTrans()
{
    if(axisVisible)drawAxis();
    if(MoveBack)moveSquareBack(CustomModel,VertexCount);
    if(RotateX)transRotateX(40.0f,CustomModel,VertexCount,false);
    if(RotateY)transRotateY(40.0f,CustomModel,VertexCount,false);
    if(RotateZ)transRotateZ(40.0f,CustomModel,VertexCount,false);
}

void rotateFace(int face)
{
    Face* currentface=cubeFaces[face];
    for(int i=0;i<3;i++)
    {
        for(int j=i+1;j<3;j++)
        {
            swapFace(&currentface[i*3 +j],&currentface[j*3 +i]);
        }
    }
    for(int i=0;i<3;i++)
    {
        swapFace(&currentface[i],&currentface[2*3 +i]);
    }
}
void performF(int clockwise)
{
    rotateFace(0);
    // swapFace(cubeFaces[])
}
void swapFace(Face* a,Face* b)
{
    swapVec3(&CustomModel[a->v[0]],&CustomModel[b->v[0]]);
    swapVec3(&CustomModel[a->v[1]],&CustomModel[b->v[1]]);
    swapVec3(&CustomModel[a->v[2]],&CustomModel[b->v[2]]);
    swapVec3(&CustomModel[a->v[3]],&CustomModel[b->v[3]]);
}