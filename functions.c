#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#define BUSY '+'
#define FREE '_'
#define BUSYSIZE -1
#define FREESIZE 0

struct space {
    char *memory;
    int *sizes;
    int len;
};

void printMemory(struct space *mem) {
    int i = 0;
    while (i < mem->len) {
        printf("%c", *(mem->memory + i));
        i = i + 1;
    }
    printf("\n");
}

void printSizes(struct space *mem) {
    int i = 0;
    int c;
    while (i < mem->len) {
        int n = *(mem->sizes + i);
        int t = 10000;
        while (n > 9) {
            c = n / t;
            n = n - c * t;
            t = t / 10;
            if (c) {
                c = c % 10 + '0';
                printf("%c", c);
                i = i + 1;
            }
        }
        c = n % 10 + '0';
        printf("%c", c);
        i = i + 1;
    }
    printf("\n");
}

void copyString(char *sIn, char *sOut, int len) {
    int t = 0;
    while (t < len) {
        *(sOut + t) = *(sIn + t);
        t = t + 1;
    }
}

int stringLen(char *s) {
    int t = 0;
    while (*(s + t) != '\0')
        t++;
    return t;
}

// Function to initialize memory
void initializeMemory(int memSize, struct space *mem) {
    // Allocate arrays for memory and size
    mem->memory = (char *)malloc(memSize * sizeof(char));
    mem->sizes = (int *)malloc(memSize * sizeof(int));

    // Set len to memSize
    mem->len = memSize;

    // Initialize arrays for memory and size
    for (int i = 0; i < mem->len; i++) {
        mem->memory[i] = FREE;
        mem->sizes[i] = FREESIZE;
    }

    // Print memory and size
    printMemory(mem);
    printSizes(mem);
}

// Function to clean memory
void cleanMemory(struct space *mem) {
    // Re-intialize arrays for memory and size
    for (int i = 0; i < mem->len; i++) {
        mem->memory[i] = FREE;
        mem->sizes[i] = FREESIZE;
    }

    // Print memory and sizes
    printMemory(mem);
    printSizes(mem);

    // Free allocated memory
    free(mem->memory);
    free(mem->sizes);
}

// Function for a stack-like memory allocator
int stackAllocator(int nbytes, struct space *mem) {
    int i = 0;

    // Find the first FREE entry in the sizes array
    while (i + nbytes <= mem->len && mem->sizes[i] != FREESIZE) {
        i++;
    }
    
    // If there is not enough space, return mem->len
    if (i + nbytes > mem->len) {
        return mem->len;
    }

    int j = 0;

    // Set memory to BUSY and set sizes to BUSYSIZE
    while (j < nbytes && i + j < mem->len) {
        mem->memory[i + j] = BUSY;
        mem->sizes[i + j] = BUSYSIZE;
        j++;
    }

    // Set the first entry in sizes to nbytes
    mem->sizes[i] = nbytes;
    return i; 
}

void deallocator(int i, struct space *mem) {
    // If i is out of bounds, return
    if (i == mem->len || i < 0) {
        return;
    }

    // Get the block length from sizes array
    int nbytes = mem->sizes[i];
    int j = 0;

    //Set memory to FREE and sizes to FREESIZE
    while (j < nbytes && i + j < mem->len) {
        mem->memory[i + j] = FREE;
        mem->sizes[i + j] = FREESIZE;
        j++;
    }
}

// Function to scan memory for a specific size
int spaceScanner(int nbytes, struct space *mem) {
    int i = 0;
    int x = 0;

    // Scan for a block of memory with a specified size
    while (x == 0 && i < mem->len) {
        int j = 0;

        // Nested while loop to iterate through sizes array
        while (i + j < mem->len && mem->sizes[i + j] == FREESIZE) {
            j++;
        }
        if (j >= nbytes) {
            x = 1;
        } else {
            i++;
        }
    }
    return i; 
}

// Function for a heap-like memory allocator
int heapAllocatorQ3(int nbytes, struct space *mem) {
    int i = spaceScanner(nbytes, mem); // Find suitable memory block
    if (i == mem->len) {
        return i;
    }
    int j = 0;

    // Set memory and sizes to BUSY and BUSYSIZE
    while (j < nbytes) {
        mem->memory[i + j] = BUSY;
        mem->sizes[i + j] = BUSYSIZE;
        j++;
    } 

    mem->sizes[i] = nbytes;
    return i;
}

// Function to copy array of integers
void copyArray(int *old, int *new, int len) {
    int i = 0;
    while (i < len) {
        *(new + i) = *(old + i);
        i++;
    }
}
// Function to increase memory size
void increaseMemory(int nbytes, struct space *mem) {
    int i = mem->len;

    // While loop to calculate the length of new memory
    while (i - mem->len < nbytes) {
        i = 2 * (i + 1);
    }

    // Temporary variable for memory, sizes and len
    char *tMem = mem->memory;
    int *tSizes = mem->sizes;
    int tLen = mem->len;

    // Initialise memory to copy temporary variable into
    initializeMemory(i, mem);
    copyString(tMem, mem->memory, tLen);
    copyArray(tSizes, mem->sizes, tLen);

    // Free memory
    free(tMem);
    free(tSizes);
}

// Function for a heap-like memory allocator
int heapAllocator(int nbytes, struct space * mem) {
    int i = spaceScanner(nbytes, mem);

    // While loop to find a suitable block of memory
    while (i == mem->len) {
        increaseMemory(nbytes, mem);
        i = spaceScanner(nbytes,mem);
    }

    int j = 0;

    // Set memory and sizes to BUSY and BUSYSIZE (From heapAllocatorQ3)
    while (j < nbytes) {
        mem->memory[i + j] = BUSY;
        mem->sizes[i + j] = BUSYSIZE;
        j++;
    } 

    mem->sizes[i] = nbytes;
    return i;
}

// Function to read a string from the terminal
int readString(char **s) {
    int i = 0;
    int j = getchar();

    // Allocate 1 byte in the heap to a temporary variable using malloc
    *s = (char *)malloc(1);
    **s = '\0';

    // While loop to read characters
    while (j != '\n' && j != EOF) {
        char *p = *s;
        i++;
        *s = (char *)malloc(i + 1);
        copyString(p, *s, i - 1);
        free(p);
        (*s)[i - 1] = j;
        (*s)[i] = '\0';
        j = getchar();
    }
    // if j is end of file return 0
    if (j == EOF) {
        return 0;
    }
    return 1;
}

