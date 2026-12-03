#include "Snake2.h"
#include "raylib.h"
#include <time.h>
#include <stack>
#include <algorithm>
#include <iostream>

void Snake2::Main()
{
	Start();

	int width = COLS * NODE_SIZE;
	int height = ROWS * NODE_SIZE;

	InitWindow(width, height, "Snake Game - DFS");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		Update();
		EndDrawing();
	}

	CloseWindow();
}


Node* findAnUnblockedNode(vector<vector<Node>>& grid)
{
	int ranRow, randCol; // 3, 8

	do
	{
		ranRow = GetRandomValue(0, grid.size() - 1);
		randCol = GetRandomValue(0, grid[0].size() - 1);
	} while (grid[ranRow][randCol].blocked || grid[ranRow][randCol].startEnd);

	return &grid[ranRow][randCol];
}


void Snake2::Start()
{
	SetRandomSeed(time(0)); // seed once, not on every call

	// populate the grid
	for (int row = 0; row < ROWS; row++)
	{
		vector<Node> rowNodes;
		float y = NODE_SIZE * row;
		for (int col = 0; col < COLS; col++)
		{
			float x = NODE_SIZE * col;
			Node node = Node(row, col, { x, y }, NODE_SIZE);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}


	int blockedPercentage = grid.size() * grid[0].size() * 0.3; // 30% grid blocked

	for (int i = 0; i < blockedPercentage; i++)
		findAnUnblockedNode(grid)->blocked = true;



	start = findAnUnblockedNode(grid);
	start->fillColor = BLUE;
	start->startEnd = true;
	start->text = "S";

	end = findAnUnblockedNode(grid);
	end->fillColor = GREEN;
	end->startEnd = true;
	end->text = "E";

	//DFS IS HERE
	DFS(start, end);
}




//-------------------------------------------------------------------------------------------------------------------
void Snake2::Update()
{
	// this animates the traced path. and it shows one more node every 5 fr
	frameCounter++;
	if (frameCounter % 5 == 0 && pathShown < dfsTracedPath.size())
	{
		pathShown++;
	}
		
	//draws first oath of nodes
	for (int i = 0; i < pathShown; i++)
	{
		Node* node = dfsTracedPath[i];
		node->fillColor = dfsColor;
		node->DrawPath();
	}


	// go through the entire grid and draw each node
	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			grid[i][j].Draw();
		}
			
	}
	
}


//replacing BFS
void Snake2::DFS(Node* start, Node* end)
{
	std::stack<Node*> openSet;

	openSet.push(start);

	start->step = 0;// start

	while (!openSet.empty())
	{
		Node* current = openSet.top(); //stack (last in, first out) instead of BFS's queue.

		openSet.pop();

		if (current->visited) continue;// since we may have pushed it more than once
			

		current->visited = true;// mark here when we take it out, not when we push it(BFS did it at push)


		//-----
		// 
		// print the step on each node
		if (current != start)  current->step = current->parent->step + 1;

		//show the step number on node
		if (!current->startEnd)  current->text = std::to_string(current->step);



		if (current->row == end->row && current->col == end->col)
		{
			while (current != start)
			{
				dfsTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(dfsTracedPath.begin(), dfsTracedPath.end());

			return;
		}




		//-----

		for (Node* neighbor : GetNeighbors(current))
		{
			if (!neighbor->visited && !neighbor->blocked)
			{
				neighbor->parent = current;
				openSet.push(neighbor);
			}
		}
	}

	std::cout << "NO PATH FOUND" << std::endl;
}


//----------------------------------------------------------------------------------------------------------------
std::vector<Node*> Snake2::GetNeighbors(Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < ROWS &&
				col < COLS;
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}