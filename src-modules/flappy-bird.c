#include <raylib.h>
#include <stdio.h>

#define D_SC_W 900
#define D_SC_H 600

typedef struct {
  int x, y;
} Bird;

#define BIRD_SIZE 64
const Color B_BLUE = {112, 165, 255, 255};

Bird bird = {.x = D_SC_W/2, .y = D_SC_H/2};

static int DrawBird(Bird b)
{
  int x = b.x;
  int y = b.y;
  DrawRectangle(x, y, BIRD_SIZE, BIRD_SIZE, B_BLUE);

  return 0;
}

int update()
{
  printf("update\n");
  
  return 0;
}

int draw()
{
  ClearBackground(WHITE);
  DrawBird(bird);

  return 0;
}

int main(void)
{
  SetTargetFPS(60);
  InitWindow(D_SC_W, D_SC_H, "Flappy Bird --DXCZero");
  while(!WindowShouldClose()){
    update();
    BeginDrawing();
      draw();
    EndDrawing();
  }

  CloseWindow();

  return 0;
}

