// Tries to solve a maze using a recursive solution
// Shows path through the maze if one exists

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
#include <string>
#include <string.h>
using namespace std;

const int FILENAMESIZE = 255;
const int MAXROWS = 22;
const int MAXCOLS = 81;

// ASCII characters to use for display
// https://theasciicode.com.ar/extended-ascii-code/block-graphic-character-ascii-code-219.html
const char WALL = (char)219;
const char WALLINFILE = '0';
const char START = 'S';
const char DEST = 'D';
const char EMPTY = ' ';
const char PATH = '*';
const char DEAD = 'X';

/*
* getFile will get a filename from the user. It then attmpts
* to open the file, read its contents, and store the maze
* structure into the maze array, based on the contents of the file. 
* A WALLINFILE character in the file represents a maze wall, while
* an EMPTY character represents a free pathway. The file should also
* contain a single START character and a single DEST character.
* The function stops reading and exits the program if > MAXCOLS-1
* characters are found on one row, or if > MAXROWS rows are
* found in the file.  If the function is successful, then 
* startX and startY will be set to the row and column number of 
* where the START character is located in the maze.
*/
void getMaze(char maze[][MAXCOLS], int& startX, int& startY);

/*
* display is used to draw the maze on the screen.
*/
void display(const char maze[][MAXCOLS]);

bool solveMaze(char maze[][MAXCOLS],  int x, int y);





int main()
{
	// Variable declarations//
	char maze[MAXROWS][MAXCOLS];
	int startX = 0, startY = 0;
	int  isMazeSolved;
	
	// Get the maze and the files for the display//
	do
	{
		getMaze(maze, startX, startY);                       
														
		display(maze);

		cout << "Press ENTER to solve maze " << endl;

	} 
	// Separates them with line//
	while (cin.get() != '\n');
	cin.ignore();
	
	// Checks to see if the maze is solved//
	isMazeSolved = (solveMaze(maze, startX, startY));
	
	display(maze);

	if (isMazeSolved) {
		return false;

	}
	else {
		// If the maze isn't solved return "No Solution"//
		cout << "No Solution to this maze" << endl;

	}

	cout << "Press ENTER to Exit";

	return 0;
}




void display(const char maze[][MAXCOLS])
{
	// system("cls") clears the screen; only works on Windows machines
	// You will probably need to comment this out if working on
	// a non-Windows machine
	system("cls");
	{
		// Set the ASCII character provided in the display function//
		for (int i = 0; i < MAXROWS; i++)                      
		{
			for (int j = 0; j < MAXCOLS; j++)
			{
				if (maze[i][j] == (WALL))
				{
					cout << WALL;
				}

				if (maze[i][j] == (START))
			     {
					cout << START;
			     }
				if (maze[i][j] ==  (DEST))
				{
					cout << DEST;
				}
				if (maze[i][j] == (EMPTY))
				{
					cout << EMPTY;
				}
				if (maze[i][j] == (PATH))
				{
					cout << PATH;
				}
				if (maze[i][j] == (DEAD))
				{
					cout << EMPTY;
				}
				
			}
			cout << endl;
		}
		cout << endl;
	}
}

// The solve function
bool solveMaze(char maze[][MAXCOLS], int x, int y)

{
	// Checks to see if the soution is within bounds and solves it//
	if (x > (MAXROWS - 1) || y > (MAXCOLS - 1) || x < 0 || y < 0)
	{
		return false;
	}
	if (maze[x][y] == DEST)
	{
		return true;
	}
	if (maze[x][y] == WALL || maze[x][y] ==PATH || maze[x][y] == DEAD)
	{
		return false;
	}
	maze[x][y] = PATH;
	// It goes left for x and checking y// 
	if (solveMaze(maze, x - 1, y))
	{
		return true;
	}
	// It goes right for x and checking y //
	if (solveMaze(maze, x + 1, y))
	{
		return true;
	}
	// It goes for x and checking the left side for y //
	if (solveMaze(maze, x, y - 1))
	{
		return true;
	}
	// It goes for x and checking the right side for y//
	if (solveMaze(maze, x, y + 1))						
	{
		return true;
	}
	maze[x][y] = DEAD;
	return false;
}
		 


// Call the maze function//
void getMaze(char maze[][MAXCOLS], int& startX, int& startY)
{
	// Checking and opening the file function//
	ifstream infile;
	
	char Filename[FILENAMESIZE];
	cout << "Enter the name of a TXT file containing the maze (don't enter 'txt')"; cout <<endl;
	cin >> Filename;
	// This function will make the machine read the file without the customer has to type txt//
	strcat_s(Filename, ".txt");
	
	// If file not exist or not in the files provided//
	infile.open(Filename);
	if (!infile)
	{
		cerr << "Error: Input file cannot be open.";
	}
	
	// Initializes all characters in the maze arrays//
	char Line[MAXCOLS];

	int i = 0;
	for (i; i<= MAXROWS && infile.getline(Line,MAXCOLS); i++)
	{
		for (int j = 0; j < MAXCOLS; j++)
		{
			if (Line[j] == WALLINFILE) {
				maze[i][j] = WALL;
			}
			else if (Line[j] == START) {
				maze[i][j] = START;
				startX = i, startY = j;

			}
			else if (Line[j] == DEST) {
				maze[i][j] = DEST;

			}
			else {
				maze[i][j] = EMPTY;
			}
		}
	}
	// Checks to make sure this is end of file//
	if (!infile.eof()) {
		if (i <= MAXROWS){
			cerr << "ERROR: Line " << i << " in input file contains more than 80 chars " << MAXCOLS << " chars ";
		}
		else 
		{

			cerr << "ERROR: There are more than 22 lines in the file " << MAXROWS << " lines in the file";
		}
		// Exit the program//
		infile.close();
		exit(1);
	}
	infile.close();
}