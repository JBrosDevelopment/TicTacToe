#include <stdio.h>

#define EMPTY ' '
#define X 'X'
#define O 'O'
#define TIE '-'

void print_cells(char* contents, int size) {
	printf("| - | - | - |\n");
	for (int i = 0; i < size; i++) {
		if ((i) % 3 == 0) {
			printf("|");
		}
		printf(" %c |", contents[i]);
		if ((i+1) % 3 == 0) {
			printf("\n");
		}
	}
	printf("| - | - | - |\n");
}

char check_win_row(char* matrix, int size, int index) {
	int row = (int)(index / 3);
	char base = matrix[index];

	if (row == 0) {
		if (matrix[0] == base && matrix[1] == base && matrix[2] == base) return base;
	} else if (row == 1) {
		if (matrix[3] == base && matrix[4] == base && matrix[5] == base) return base;
	} else {
		if (matrix[6] == base && matrix[7] == base && matrix[8] == base) return base;
	}
	return EMPTY;
}

char check_win_column(char* matrix, int size, int index) {
	int column = index % 3;
	char base = matrix[index];

	if (column == 0) {
		if (matrix[0] == base && matrix[3] == base && matrix[6] == base) return base;
	} else if (column == 1) {
		if (matrix[1] == base && matrix[4] == base && matrix[7] == base) return base;
	} else {
		if (matrix[2] == base && matrix[5] == base && matrix[8] == base) return base;
	}
	return EMPTY;
}

char check_win_diagnal(char* matrix, int size, int index) {
	if (index == 1 || index == 3 || index == 5 || index == 7) return EMPTY;
	char base = matrix[index];

	if (index == 0 || index == 4 || index == 8) {
		if (matrix[0] == base && matrix[4] == base && matrix[8] == base) return base;
	} else {
		if (matrix[2] == base && matrix[4] == base && matrix[6] == base) return base;
	}

	return EMPTY;
}

char check_win(char* matrix, int size) {
	for (int i = 0; i < size; i++) {
		if (matrix[i] == EMPTY) continue;
		if (check_win_row(matrix, size, i) != EMPTY) return matrix[i];
		if (check_win_column(matrix, size, i) != EMPTY) return matrix[i];
		if (check_win_diagnal(matrix, size, i) != EMPTY) return matrix[i];
	}	

	return EMPTY;
}

int main(void) {
	char matrix[] = {EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY};
	char turn = X;
	
	while (check_win(matrix, sizeof(matrix) / sizeof(matrix[0])) == EMPTY) {
		print_cells(matrix, sizeof(matrix) / sizeof(matrix[0]));
		
		int input[1];
		if (turn == X) {
			printf("It is X's turn, type in grid number you want to populate: ");
		} else {
			printf("It is O's turn, type in grid number you want to populate: ");
		}
		scanf("%d", &input);

		if (*input == 0 || *input > 9) {
			printf("Invalid input\n");
			continue;
		}

		printf("\n");

		for (int i = 1; i < 10; i++) {
			if (*input == i) {
			      if (matrix[i-1] != EMPTY) {
					printf("Inputted grid number is already populated\n");
					if (turn == X) turn = O;
					else turn = X;
					continue;
			      } else {
					matrix[i-1] = turn;
			      }
			}
		}

		if (turn == X) turn = O;
		else turn = X;
	}

	print_cells(matrix, sizeof(matrix) / sizeof(matrix[0]));
	char won = check_win(matrix, sizeof(matrix) / sizeof(matrix[0]));

	if (won == X) {
		printf("X won!");
	} else if (won == O) {
		printf("O won");
	} else {
		printf("Tie ):");
	}

	return 0;
}
