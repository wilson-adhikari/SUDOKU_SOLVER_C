#include <stdio.h>

int puzzle[9][9] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9},
};

void printPuzzle(int puzzle[9][9]);
int validpuzzle(int puzzle[9][9], int row, int col, int num);
int solvePuzzle(int puzzle[9][9], int row, int col);

void printPuzzle(int puzzle[9][9])
{
    printf("\n+-------+-------+-------+");
    for (int row = 0; row < 9; row++)
    {
        if (row % 3 == 0 && row != 0)
        {
            printf("\n|-------+-------+-------|");
        }
        printf("\n");
        for (int col = 0; col < 9; col++)
        {
            if (col % 3 == 0)
            {
                printf("| ");
            }
            if (puzzle[row][col] != 0)
            {
                printf("%d ", puzzle[row][col]);
            }
            else
            {
                printf("  ");
            }
        }
        printf("|");
    }

    printf("\n+-------+-------+-------+\n");
}

int validpuzzle(int puzzle[9][9], int row, int col, int num)
{
    for (int i = 0; i < 9; i++)
    {
        if (puzzle[row][i] == num)
        {
            return 0;
        }
    }
    for (int i = 0; i < 9; i++)
    {
        if (puzzle[i][col] == num)
        {
            return 0;
        }
    }

    int r = row - row % 3;
    int c = col - col % 3;
    for (int i = r; i < r + 3; i++)
    {
        for (int j = c; j < c + 3; j++)
        {
            if (puzzle[i][j] == num)
            {
                return 0;
            }
        }
    }
    return 1;
}

int solvePuzzle(int puzzle[9][9], int row, int col)
{
    if(col == 9)
    {  if (row == 8)
    {
        return 1;
    }
    
        col = 0;
        row++;
    }
    if(puzzle[row][col] > 0)
    {
        return solvePuzzle(puzzle, row, col + 1);
    }

    for (int i = 1; i <= 9; i++){
        if (validpuzzle(puzzle, row, col, i))
        {
            puzzle[row][col] = i;
            if (solvePuzzle(puzzle, row, col + 1))
            {
                return 1;
            }
            puzzle[row][col] = 0;
        }
    }
    return 0;
}
int main()
{
    printf("SUDOKU SOLVER\n");
    printPuzzle(puzzle);
    if (solvePuzzle(puzzle, 0, 0))
    {
        printf("\nSUDOKU SOLVED\n");
        printPuzzle(puzzle);
    }
    else
    {
        printf("\nSUDOKU NOT SOLVED\n");
    }
    return 0;
}