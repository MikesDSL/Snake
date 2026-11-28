#include "Snake.h"
#include "raylib.h"
#include <iostream>

void Snake::Main()
{
	InitWindow(screenWidth, screenHeight, "Snake Game");
	Start();
	SetTargetFPS(60);

	Texture2D background = LoadTexture("Background.png");
	Rectangle source = Rectangle{ 0,0,28,16 };
	Rectangle destination = Rectangle{ 0,0,screenWidth,screenHeight };

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground({ 25,16,28,255 });
		DrawTexturePro(background, source, destination, Vector2{ 0,0 }, 0, WHITE);

		FindPath();
		Update();

		EndDrawing();
	}

	CloseWindow();
}
void Snake::Restart()
{
	player.clear();
	Piece head;

	Vector2 randomPosition = indexToScreen(true);

	head.position = randomPosition;
	player.push_back(head);

	fruit.position = indexToScreen(true); // it shouldn't be where the head or any pieces of the tale are
}
void Snake::DeathCollider()
{
	for (int i = 0; i < player.size(); i++)
	{
		if (i != 0)
		{
			if (player[0].position == player[i].position)
			{
				freeze = 100;
			}
		}
	}

	if (player[0].position.x > maxRow * TILE_SIZE || player[0].position.x < 0)
		freeze = 100;
	if (player[0].position.y > maxCol * TILE_SIZE || player[0].position.y < 0)
		freeze = 100;
}
void Snake::Start() 
{
	rot = 270;
	fruit.snakeBody = LoadTexture("Snake.png");
	fruit.type = 3;
	// Player
	Piece head;
	
	Vector2 randomPosition = indexToScreen(true);

	head.position = randomPosition;
	player.push_back(head);


	fruit.position = indexToScreen(true); // it shouldn't be where the head or any pieces of the tale are
}
void Snake::Update() 
{ 
	frameCount ++;

	if (freeze > 0)
	{
		freeze--;
		for (Piece p : player)
		{
			p.color = RED;
			p.Draw();
		}

		fruit.Draw();

		if (freeze <= 0)
		{
			Restart();
		}
		return;
	}

	if (inputEnabled)
	{
		if (IsKeyPressed((KEY_DOWN)) && speed.y == 0)
		{
			speed = Vector2{ 0, TILE_SIZE };
			rot = 270;
			inputEnabled = false;
		}
		else if (IsKeyPressed((KEY_UP)) && speed.y == 0)
		{
			speed = Vector2{ 0, -TILE_SIZE };
			rot = 90;
			inputEnabled = false;
		}
		else if (IsKeyPressed((KEY_RIGHT)) && speed.x == 0)
		{
			speed = Vector2{ TILE_SIZE, 0 };
			rot = 180;
			inputEnabled = false;
		}
		else if (IsKeyPressed((KEY_LEFT)) && speed.x == 0)
		{
			speed = Vector2{ -TILE_SIZE, 0 };
			rot = 0;
			inputEnabled = false;
		}
	}
	
	if (frameCount % 20 == 0)
	{
		inputEnabled = true;
		for (int i = player.size() -1; i > 0; i--)
		{
			player[i].position = player[i - 1].position;
			player[i].rotation = player[i - 1].rotation;
		}
		// moved the head
		player[0].position += speed;

		DeathCollider();

		if (player[0].position == fruit.position) // ran into a fruit
		{
			Piece tail;
			tail.type = 1;
			tail.position = player[player.size() - 1].position;
			if (player.size() > 1) player[player.size() - 1].type = 1;
			player.push_back(tail);

			bool occupied = true;

			while (occupied)
			{
				fruit.position = indexToScreen(true);
				occupied = false;
				for (int i = 0; i < player.size(); i++)
				{
					if (fruit.position == player[i].position)
					{
						occupied = true;
					}
				}
			}
		}
	}
	

	for (int i = player.size() - 1; i >= 0; i--)
	{
		if (i == 0)
		{
			player[i].rotation = rot;
		}
		if (player.size() > 1 && i == player.size() - 1)
		{ 
			player[i].type = 2;
		}
		player[i].Draw();
	}

	fruit.Draw();

}
void Snake::FindPath()
{
	bool reachedHead = false;
	vector<Piece> path;
	Piece startingPos;
	startingPos.position = player[0].position;
	Piece* lastPiece = &startingPos;

	int tries = 0;

	while (!reachedHead && tries < 59)
	{
		tries++;

		int xDirection = Clamp((lastPiece->position.x - fruit.position.x) / TILE_SIZE, -1, 1);
		int yDirection = Clamp((lastPiece->position.y - fruit.position.y) / TILE_SIZE, -1, 1);

		bool alreadyMoved = false;

		Piece pathTile;
		pathTile.type = 4;

		if (xDirection != 0)
		{
			xDirection = xDirection > 0 ? 1 : -1;

			pathTile.position = Vector2{ lastPiece->position.x - xDirection * TILE_SIZE, lastPiece->position.y };

			alreadyMoved = true;

			for (int i = 0; i < player.size(); i++)
			{
				if (player[i].position == pathTile.position)
				{
					alreadyMoved = false;
					pathTile.position = Vector2{ lastPiece->position.x + xDirection * TILE_SIZE, lastPiece->position.y };
				}
			}
			
		}
		
		if (pathTile.position == fruit.position)
		{
			reachedHead = true;
			break;
		}

		if (!alreadyMoved)
		{
			yDirection = yDirection > 0 ? 1 : -1;
			pathTile.position = Vector2{ lastPiece->position.x, lastPiece->position.y - yDirection * TILE_SIZE };
			for (int i = 0; i < player.size(); i++)
			{
				if (player[i].position == pathTile.position)
				{
					pathTile.position = Vector2{ lastPiece->position.x, lastPiece->position.y + (2 * xDirection) * TILE_SIZE };
				}
			}
		}
		if (pathTile.position == fruit.position)
		{
			reachedHead = true;
			break;
		}

		path.push_back(pathTile);
		lastPiece = &pathTile;
	}
		
	for (int i = 0; i < path.size(); i++)
	{
		path[i].Draw();
	}
}