#include <vector>
#include "Node.h"


/*
	Print the step on each node
	Then expand to DFS
	Animate the tracd path
*/


using namespace std;

class Snake2
{
public:

#define ROWS 20 
#define COLS 40 
#define NODE_SIZE 40

	vector<vector<Node>> grid; // 2D vector of Nodes

	void Main(); 
	void Start(); 
	void Update();


	std::vector<Node*> GetNeighbors(Node* node);

	Node* start;
	Node* end;

	void DFS(Node* start, Node* end); // Depth First Search
	std::vector<Node*> dfsTracedPath; // the path that DFS found
	Color dfsColor = Color{ 220, 0, 0, 255 };

	int pathShown = 0; // how many nodes of the path are drawn so far(animation)
	int frameCounter = 0;

};
