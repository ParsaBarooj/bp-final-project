#include "raylib.h"
#include "map.h"
#include <stdio.h>

int map[20][20] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}};
int tileSize = 30;
int startY = 200;
int recWidth = 20;
int recHeight = 20;
void DrawSimpleMap(void)
{

    for (int y = 0; y < recWidth; y++)
    {
        for (int x = 0; x < recHeight; x++)
        {
            int screenX = (x * tileSize);
            int screenY = (y * tileSize);

            if (map[y][x] == 1)
            {
                DrawRectangle(screenX, screenY, tileSize, tileSize, BLACK);
                DrawRectangleLines(screenX, screenY, tileSize, tileSize, BLACK);
            }
            else
            {
                DrawRectangle(screenX, screenY, tileSize, tileSize, DARKGRAY);
                DrawRectangleLines(screenX, screenY, tileSize, tileSize, BLACK);
            }
        }
    }
}
void DrawEditMap()
{
    for (int y = 0; y < recWidth; y++)
    {
        for (int x = 0; x < recHeight; x++)
        {
            int screenX = (x * tileSize);
            int screenY = (y * tileSize);

            if (map[y][x] == 1)
            {
                DrawRectangle(screenX, screenY, tileSize, tileSize, WHITE);
                DrawRectangleLines(screenX, screenY, tileSize, tileSize, BLACK);
            }
            else
            {
                DrawRectangle(screenX, screenY, tileSize, tileSize, DARKGRAY);
                DrawRectangleLines(screenX, screenY, tileSize, tileSize, GRAY);
            }
        }
    }
}
void DrawMinimap(Player *player)
{
    // تنظیمات مینی‌مپ
    int minimapSize = 150;  // اندازه کل مینی‌مپ (میتونی تغییرش بدی)
    int screenWidth = GetScreenWidth();
    int posX = screenWidth - minimapSize - 10;  // گوشه راست با فاصله
    int posY = 10;  // گوشه بالا
    
    // محاسبه مقیاس کوچک‌کننده
    // نقشه اصلی: 20×20 تایل، هر تایل tileSize=30 پیکسل
    // پس کل نقشه: 20 * 30 = 600 پیکسل
    // می‌خوایم در minimapSize=150 پیکسل جا بشه
    float scale = (float)minimapSize / (20 * tileSize);  // تقریباً 0.25
    
    // اندازه تایل در مینی‌مپ
    int minimapTileSize = (int)(tileSize * scale);
    if (minimapTileSize < 2) minimapTileSize = 2;  // حداقل 2 پیکسل
    
    // محدود کردن رسم به ناحیه مینی‌مپ (اختیاری)
    // BeginScissorMode(posX, posY, minimapSize, minimapSize);
    
    // پس‌زمینه نیمه شفاف
    DrawRectangle(posX, posY, minimapSize, minimapSize, Fade(BLACK, 0.7f));
    
    // رسم نقشه با مقیاس کوچک
    for (int y = 0; y < 20; y++)  // 20 = MAP_HEIGHT
    {
        for (int x = 0; x < 20; x++)  // 20 = MAP_WIDTH
        {
            int screenX = posX + (int)(x * tileSize * scale);
            int screenY = posY + (int)(y * tileSize * scale);
            
            if (map[y][x] == 1)
            {
                // دیوار - سیاه با حاشیه تیره‌تر
                DrawRectangle(screenX, screenY, minimapTileSize, minimapTileSize, BLACK);
                DrawRectangleLines(screenX, screenY, minimapTileSize, minimapTileSize, DARKGRAY);
            }
            else
            {
                // فضای خالی - خاکستری تیره
                DrawRectangle(screenX, screenY, minimapTileSize, minimapTileSize, DARKGRAY);
                DrawRectangleLines(screenX, screenY, minimapTileSize, minimapTileSize, ColorAlpha(BLACK, 0.3f));
            }
        }
    }
    
    // رسم بازیکن روی مینی‌مپ
    int playerX = posX + (int)(player->position.x * scale);
    int playerY = posY + (int)(player->position.y * scale);
    int playerRadius = (int)(player->radius * scale);
    
    if (playerRadius < 3) playerRadius = 3;  // حداقل اندازه
    
    DrawCircle(playerX, playerY, playerRadius, RED);
    
    // خط جهت نگاه
    Vector2 lineEnd = {
        playerX + player->direction.x * 15,
        playerY + player->direction.y * 15};
    DrawLine(playerX, playerY, lineEnd.x, lineEnd.y, YELLOW);
    
    // نقطه مرکزی
    DrawCircle(playerX, playerY, 2, WHITE);
    
    // EndScissorMode();
    
    // حاشیه مینی‌مپ
    DrawRectangleLines(posX, posY, minimapSize, minimapSize, WHITE);
    
    // عنوان
    DrawText("MINIMAP", posX + 5, posY + 5, 10, WHITE);
}
void HandleMapEditing()
{
    Vector2 mousePos = GetMousePosition();
    char mouseText[50];
    int mouseX = (mousePos.x) / 30;
    int mouseY = (mousePos.y) / 30;
    sprintf(mouseText, "Mouse: (%d, %d)", mouseX, mouseY);
    DrawText(mouseText, 10, 10, 20, RED);
    if (mouseX >= 0 && mouseX < 30 && mouseY >= 0 && mouseY < 30) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            map[mouseY][mouseX] = 1;
        }
        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            map[mouseY][mouseX] = 0;
        }
    }
}
int IsWall(int mapX, int mapY)
{
    if (mapX < 0 || mapX >= 600 || mapY < 0 || mapY >= 600)
    {
        return 0;
    }
    return !(map[mapY][mapX] == 0);
}
void SaveMapBinary(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        TraceLog(LOG_WARNING, "Cannot open file for writing");
        return;
    }
    
    int width = 600;
    int height = 600;
    fwrite(&width, sizeof(int), 1, file);  
    fwrite(&height, sizeof(int), 1, file);     

    fwrite(map, sizeof(int), 600 * 600, file);
    
    fclose(file);
}

void LoadMapBinary(const char *filename) {
    FILE *file = fopen(filename, "rb"); 
    if (!file) {
        return;
    }
    
    int loadedWidth, loadedHeight;
    fread(&loadedWidth, sizeof(int), 1, file);
    fread(&loadedHeight, sizeof(int), 1, file);
    
    fread(map, sizeof(int), 600 * 600, file);
    
    fclose(file);
}