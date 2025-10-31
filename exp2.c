#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int files[MAX], n;

void initialize() {
    for (int i = 0; i < MAX; i++)
        files[i] = 0;
}

void sequential() {
    int start, length, flag = 0;
    printf("\n--- Sequential File Allocation ---\n");
    printf("Enter starting block and length of file: ");
    scanf("%d %d", &start, &length);

    for (int i = start; i < start + length; i++) {
        if (files[i] == 1) {
            flag = 1;
            break;
        }
    }

    if (flag == 0) {
        for (int i = start; i < start + length; i++)
            files[i] = 1;
        printf("File allocated from block %d to %d.\n", start, start + length - 1);
    } else
        printf("Error: Some blocks are already allocated.\n");

    printf("Block status:\n");
    for (int i = 0; i < MAX; i++)
        printf("%d ", files[i]);
    printf("\n");
}

void indexed() {
    int indexBlock, n, blocks[MAX];
    printf("\n--- Indexed File Allocation ---\n");
    printf("Enter index block: ");
    scanf("%d", &indexBlock);

    if (files[indexBlock] == 1) {
        printf("Error: Index block already allocated.\n");
        return;
    }

    files[indexBlock] = 1;
    printf("Enter number of blocks: ");
    scanf("%d", &n);
    printf("Enter block numbers: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &blocks[i]);

    for (int i = 0; i < n; i++) {
        if (files[blocks[i]] == 1) {
            printf("Error: Block %d already allocated.\n", blocks[i]);
            return;
        }
    }

    for (int i = 0; i < n; i++)
        files[blocks[i]] = 1;

    printf("File allocated.\nIndex block %d -> ", indexBlock);
    for (int i = 0; i < n; i++)
        printf("%d ", blocks[i]);
    printf("\n");

    printf("Block status:\n");
    for (int i = 0; i < MAX; i++)
        printf("%d ", files[i]);
    printf("\n");
}

void linked() {
    int start, n, next, block;
    printf("\n--- Linked File Allocation ---\n");
    printf("Enter starting block and number of blocks: ");
    scanf("%d %d", &start, &n);

    if (files[start] == 1) {
        printf("Error: Starting block already allocated.\n");
        return;
    }

    block = start;
    for (int i = 0; i < n; i++) {
        if (files[block] == 1) {
            printf("Error: Block %d already allocated.\n", block);
            return;
        }
        files[block] = 1;
        printf("Block %d allocated.\n", block);
        if (i < n - 1) {
            printf("Enter next block linked to %d: ", block);
            scanf("%d", &next);
            block = next;
        }
    }

    printf("File allocation completed.\n");

    printf("Block status:\n");
    for (int i = 0; i < MAX; i++)
        printf("%d ", files[i]);
    printf("\n");
}

int main() {
    int choice;
    initialize();

    while (1) {
        printf("\n---- File Allocation Strategies ----\n");
        printf("1. Sequential\n2. Indexed\n3. Linked\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: sequential(); break;
            case 2: indexed(); break;
            case 3: linked(); break;
            case 4: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}
