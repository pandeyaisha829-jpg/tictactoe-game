#include <stdio.h>

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

void print_board() {
    printf("\n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("---|---|---\n");
    printf(" %c | %c | %c \n", board[2][0], board[2][1], board[2][2]);
    printf("\n");
}

int check_win() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return 1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return 1;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return 1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return 1;
    return 0;
}

int check_draw() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O') return 0;
        }
    }
    return 1;
}

int make_move(int choice, char mark) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;
    if (choice < 1 || choice > 9 || board[row][col] == 'X' || board[row][col] == 'O') {
        return 0;
    }
    board[row][col] = mark;
    return 1;
}

int main() {
    int turn = 0;
    int choice;
    char current_mark;

    while (1) {
        print_board();
        current_mark = (turn % 2 == 0) ? 'X' : 'O';
        printf("Player %c, enter slot (1-9): ", current_mark);
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Try again.\n");
            continue;
        }

        if (!make_move(choice, current_mark)) {
            printf("Slot occupied or invalid! Try again.\n");
            continue;
        }

        if (check_win()) {
            print_board();
            printf("Player %c wins!\n", current_mark);
            break;
        }

        if (check_draw()) {
            print_board();
            printf("It's a draw!\n");
            break;
        }

        turn++;
    }
    return 0;
}
