#ifndef MAP_H
#define MAP_H

#include "raylib.h"
#include "player.h"


void DrawSimpleMap(void);
int IsWall(int x,int y);
void DrawEditMap();
void HandleMapEditing();
void SaveMapBinary(const char *filename);
void LoadMapBinary(const char *filename);
void DrawMinimap(Player *player);

#endif