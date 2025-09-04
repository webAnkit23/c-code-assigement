#include <stdio.h>
#include <string.h>

#define MAX 100


void sortStudents(char students[][50], int n) {
    char temp[50];
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(students[i], students[j]) > 0) {

                strcpy(temp, students[i]);
                  strcpy(students[i], students[j]);
                 strcpy(students[j], temp);

            }
        }
    }
}

int binarySearchIteration(char students[][50], int n, char target[]) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        int cmp = strcmp(students[mid], target);


        if (cmp == 0)

            return mid;
        else if (cmp < 0)
            low = mid + 1;

        else
            high = mid - 1;
    }

    return -1;
}

int binarySearchRecursion(char students[][50], int low, int high, char target[]) {
    if (low > high)
        return -1;

    int mid = (low + high) / 2;
    int cmp = strcmp(students[mid], target);

    if (cmp == 0)
        return mid;
    else if (cmp < 0)
        return binarySearchRecursion(students, mid + 1, high, target);
    else
        return binarySearchRecursion(students, low, mid - 1, target);
}

int main() {
    char students[MAX][50];
    int n;
    char target[50];

    printf("Enter number of students: ");
    scanf("%d", &n);

    printf("Enter students of %d students:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%s", students[i]);
    }

    sortStudents(students, n);

    printf("\nSorted list of students:\n");
    for (int i = 0; i < n; i++) {
        printf("%s\n", students[i]);
    }

    printf("\nEnter the name to search: ");
    scanf("%s", target);

    // Iterative search
    int indexIter = binarySearchIteration(students, n, target);
    if (indexIter != -1)
        printf("Iterative: '%s' found at position %d\n", target, indexIter + 1);
    else
        printf("Iterative: '%s' not found\n", target);

    // Recursive search
    int indexRec = binarySearchRecursion(students, 0, n - 1, target);
    if (indexRec != -1)
        printf("Recursive: '%s' found at position %d\n", target, indexRec + 1);
    else
        printf("Recursive: '%s' not found\n", target);

    return 0;
}