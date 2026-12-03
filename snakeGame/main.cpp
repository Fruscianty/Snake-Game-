#include <iostream>
#include <raylib.h>
#include <vector>
using namespace std;

// colors
Color background{155, 188, 15, 255};
Color snake{48, 98, 48, 255};
Color redFood{255, 0, 0, 255};

// cell sizes
const int cellSize{30};
const int cellCount{25};

// snake stats
class Snake
{
public:
  // Vector2 position{5, 6};
  vector<Vector2> body = {
      Vector2{5, 6},
      Vector2{4, 6},
      Vector2{3, 6}};
  Texture2D texture;
  string direction{};

  void Draw()
  {
    for (int i = 0; i < body.size(); i++)
    {
      DrawRectangle(body[i].x * cellSize, body[i].y * cellSize, cellSize, cellSize, snake);
    }
  }

  void CheckInput()
  {
    if (IsKeyPressed(KEY_D) && direction != "LEFT")
    {
      direction = "RIGHT";
    }
    else if (IsKeyPressed(KEY_A) && direction != "RIGHT")
    {
      direction = "LEFT";
    }
    else if (IsKeyPressed(KEY_W) && direction != "DOWN")
    {
      direction = "UP";
    }
    else if (IsKeyPressed(KEY_S) && direction != "UP")
    {
      direction = "DOWN";
    }
  };

  void Move()
  {
    if (direction == "RIGHT")
    {
      for (int i = body.size() - 1; i > 0; i--)
      {
        body[i] = body[i - 1];
      }
      body[0].x++;
    }
    else if (direction == "LEFT")
    {
      for (int i = body.size() - 1; i > 0; i--)
      {
        body[i] = body[i - 1];
      }
      body[0].x--;
    }
    else if (direction == "UP")
    {
      for (int i = body.size() - 1; i > 0; i--)
      {
        body[i] = body[i - 1];
      }
      body[0].y--;
    }
    else if (direction == "DOWN")
    {
      for (int i = body.size() - 1; i > 0; i--)
      {
        body[i] = body[i - 1];
      }
      body[0].y++;
    }
  }

  void CheckWallCollision()
  {
    if (body[0].x > 24)
    {
      body[0].x = 0;
    }
    else if (body[0].x < 0)
    {
      body[0].x = 24;
    }
    else if (body[0].y > 24)
    {
      body[0].y = 0;
    }
    else if (body[0].y < 0)
    {
      body[0].y = 24;
    }
  }

  bool BodyCollisionCheck()
  {
    for (int i = 1; i < body.size(); i++)
    {
      if (body[0].x == body[i].x && body[0].y == body[i].y)
      {
        return true;
      }
    }
    return false;
  }
};

class Food
{
public:
  Vector2 food{};
  Texture2D fTexture;

  void SpawnFood()
  {
    food.x = rand() % 25;
    food.y = rand() % 25;
  }

  void Draw()
  {
    DrawRectangle(food.x * cellSize, food.y * cellSize, cellSize, cellSize, redFood);
  }
};

int main()
{

  InitWindow(cellSize * cellCount, cellSize * cellCount, "Snake Game!");
  SetTargetFPS(60);

  double lastMoveTime{};

  Snake snake;
  Food food;
  food.SpawnFood();

  bool valid = true;
  bool gameOver = false;

  int score{};
  string scoreText = to_string(score);

  while (!WindowShouldClose())
  {
    BeginDrawing();
    ClearBackground(background);

    if (gameOver)
    {
      DrawText("You Lose!", 300, 500, 20, RED);
      DrawText("Press R to restart", 275, 530, 15, RED);
    }
    else
    {
      snake.CheckInput();

      if (GetTime() - lastMoveTime >= 0.2)
      {
        snake.Move();
        snake.CheckWallCollision();

        if (snake.BodyCollisionCheck())
        {
          gameOver = true;
        }
        lastMoveTime = GetTime();
      }
    }

    if (snake.body[0].x == food.food.x && snake.body[0].y == food.food.y)
    {
      food.SpawnFood();
      snake.body.push_back(snake.body[snake.body.size() - 1]);
      score++;
    }

    for (int i = 0; i < snake.body.size(); i++)
    {
      if (food.food.x == snake.body[i].x && food.food.y == snake.body[i].y)
      {
        valid = false;
        break;
      }
    }

    if (!valid)
    {
      food.SpawnFood();
    }

    snake.Draw();
    food.Draw();

    DrawText(("Score: " + to_string(score)).c_str(), 10, 10, 20, GRAY);

    if (gameOver && IsKeyPressed(KEY_R))
    {
      snake.body = {
          Vector2{5, 6},
          Vector2{4, 6},
          Vector2{3, 6}};
      score = 0;
      gameOver = false;
      food.SpawnFood();
    };

    EndDrawing();
  }

  CloseWindow();

  return 0;
}