#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


typedef struct Light Light;
struct Light {
    int id;
    Light* connections[4];
    bool placed;
};


typedef struct Queue Queue;
struct Queue {
    Light* el;
    int x;
    int y;
    Queue* next;
    int queueSource;
};

// advances a spiral iterator without changing the state of anything except x and y
void advancePeek(int* x, int* y, int xMin, int xMax, int yMin, int yMax, int d) { // spiral iterator
    if (d == 1) {
        (*x)++;
        if (*x >= xMax) {
            (*y)++;
            (*x)--;
        }
    } else if (d == 2) {
        (*y)++;
        if (*y >= yMax) {
            (*x)--;
            (*y)--;
        }
    } else if (d == 3) {
        (*x)--;
        if (*x < xMin) {
            (*x)++;
            (*y)--;
        }
    } else {
        (*y)--;
        if (*y < yMin) {
            (*x)++;
            (*y)++;
        }
    }
}

int main(void) {
    FILE *f = fopen("input.txt", "r");


    // you might notice your maxmimum light is 2026
    Light* lights[2027] = {NULL};
    int lightCount = 0;

    Light* getOrMakeLight(int lightN) {
        Light* light = lights[lightN];
        if (light == NULL) {
            lights[lightN] = light = malloc(sizeof(Light));
            light->id = lightN;
            light->placed=false;
            for (int i = 0; i < 4; i++)
                light->connections[i] = NULL;
            lightCount++;
        }
        return light;
    }
    void printLight(Light* light) {
        if (light == NULL) printf("NULL");
        else {
            putc(light->placed ? '#' : ' ', stdout);
            printf("%4d(", light->id);
            bool first = true;
            int placements = 0;
            for (int i = 0; i < 4; i++) {
                Light* connection = light->connections[i];
                if (connection != NULL) {
                    if (!first) putc(',', stdout);
                    first = false;
                    if (connection->placed) {
                        placements++;
                        putc('#', stdout);
                    } else {
                        putc(' ', stdout);
                    }
                    printf("%4d", connection->id);
                }
            }
            printf(":%d", placements);
            putc(')', stdout);
        }
    }
    void connectLights(Light* a, Light* b) {
            int i = 0;
            while (a->connections[i++] != NULL) {
                if (i > 4) {
                    printf("Light %d had too many connections!", a->id);
                    exit(-1);
                }
            }
            a->connections[i-1] = b;
    }

    int countOpenConnections(Light* l) {
        int c = 0;
        for (int i = 0; i < 4; i++) {
            if (l->connections[i] != NULL && !l->connections[i]->placed) c++;
        }
        return c;
    }


    char inp[32] = {'\0'};
    while (fgets(inp, 32, f) != NULL) {
        char* rest = inp;
        int lightN = strtol(inp, &rest, 0);
        Light* light = getOrMakeLight(lightN);

        int connN;
        char* input = rest + 1;
        char* output;
        while (true) {
            connN = strtol(input, &output, 0);
            if (input == output) break;
            
            Light* connectedLight = getOrMakeLight(connN);
            connectLights(light, connectedLight);
            connectLights(connectedLight, light);
            
            input = output + 1;
        }
    }
    fclose(f);

    printf("%d lights\n", lightCount);
    int edgeSize = (int) sqrt(lightCount);
    printf("%1$dx%1$d\n", edgeSize);
    
    int strungLights[edgeSize][edgeSize];
    // for pretty printing and error checking
    {for (int i = 0; i < lightCount; i++) strungLights[0][i] = 0;}

    void printStrungLights() {
        for (int y = 0; y < edgeSize; y++) {
            for (int i = 0; i < edgeSize * 5 + 1; i++) putc('-', stdout);
            putc('\n', stdout);
            for (int x = 0; x < edgeSize; x++) {
                printf("|%4d", strungLights[x][y]);
            }
            putc('|', stdout);
            putc('\n', stdout);
        }
        for (int i = 0; i < edgeSize * 5 + 1; i++) putc('-', stdout);
        putc('\n', stdout);
    }
    void disconnectLights(Light* a, Light* b) {
        for (int i = 0; i < 4; i++) {
            if (a->connections[i] == b) {
                a->connections[i] = NULL;
                return;
            }
        }
    }
    void stringLight(int x, int y, Light* light, int dbg) {
        printf("(%d, %d)=%d by %d\n", x, y, light->id, dbg);
        if (x >= edgeSize || y >= edgeSize) {
            printf("%d, %d out of bounds", x, y);
            putc('\n', stdout);
            printStrungLights();
            exit(54);
        } else if (strungLights[x][y] != 0) {
            printf("!%d! Tried to restring light %d: ", dbg, strungLights[x][y]);
            printLight(lights[strungLights[x][y]]);
            printf(" with ");
            printLight(light);
            putc('\n', stdout);
            putc('\n', stdout);
            printStrungLights();
            exit(53);
        }
        strungLights[x][y] = light->id;
        light->placed = true;
    }

    // filles connections with connections that have the fewest connections to other things, then returns the count.
    int connectedWithLeastConnections(Light* primary, Light** foundConnections) {
        int smallestCons = -1;
        int count = 0;
        for (int i = 0; i < 4; i++) {
            Light* option = primary->connections[i];
            printf("Option: ");
            printLight(option);
            if (option != NULL && !option->placed) {
                int connections = countOpenConnections(option);
                printf(" has %d", connections);
                if (smallestCons == -1) {
                    smallestCons = connections;
                    foundConnections[count++] = option;
                } else if (connections == smallestCons) {
                    foundConnections[count++] = option;
                } else if (connections < smallestCons) {
                    smallestCons = connections;
                    foundConnections[0] = option;
                    count = 1;
                }
            }

            putc('\n', stdout);
        }
        return count;
    }



    Light* topLeftCorner;
    {
        int i = 0;
        do {
            topLeftCorner = lights[i++];
            if (topLeftCorner == NULL) continue;
            if (countOpenConnections(topLeftCorner) == 2) break;
            if (i > 2026) exit(-7);
        } while (true);
    }
    
    int xMin = 0;
    int xMax = edgeSize;
    int yMin = 0;
    int yMax = edgeSize;
    int x = 0;
    int y = 0;
    // 1 = right, 2 = down, 3 = left, 4 = up
    int d = 1;
    bool atStartCorner = false;
    Light* cur = topLeftCorner;
    Light* prev = NULL;
    

    void advance() { // spiral iterator
        if (d == 1) {
            x++;
            if (x >= xMax) {
                yMin++;
                y++;
                x--;
                d = 2;
            }
        } else if (d == 2) {
            y++;
            if (y >= yMax) {
                xMax--;
                x--;
                y--;
                d = 3;
            }
        } else if (d == 3) {
            x--;
            if (x < xMin) {
                yMax--;
                x++;
                y--;
                d = 4;
            }
        } else {
            y--;
            if (y < yMin) {
                xMin++;
                x++;
                y++;
                d = 1;
            }
        }
    }


    Light** potentialConnections = calloc(4, sizeof(Light*));
    while (cur != NULL) {
        stringLight(x, y, cur, prev != NULL ? prev->id : -1);
        prev = cur;
        
        int myConnections = countOpenConnections(cur);
        int connCount = connectedWithLeastConnections(cur, potentialConnections);
        if (myConnections == connCount) {
            // if all our connections are open (ie nothing we are connected to has been placed), choose randomly as we are on the edge
            cur = potentialConnections[0];
        } else if (connCount == 0) {
            exit(32);
        } else if (connCount == 1) {
            cur = potentialConnections[0];
        } else {  // we must conciously choose the next one.
            // This logic is broken for some reason.
            printf("here %d\n", cur->id);
            int targetX = x;
            int targetY = y;
            advancePeek(&x, &y, xMin, xMax, yMin, yMax, d);
            int adjacentX = x + (targetY - y);
            int adjacentY = y + (targetX - x);
            int aboveTarget = strungLights[adjacentX][adjacentY];
            printf("above target %d\n", aboveTarget);
            // find the connected light that has a connection to above the target cell.
            outer:
            for (int i = 0;i < connCount;i++) {
                Light* option = potentialConnections[i];
                printf("checking ");
                printLight(option);
                putc('\n', stdout);
                if (option != NULL && !option->placed) {
                    for (int j = 0;j < 4;j++) {
                        Light* optionConnection = option->connections[j];
                        if (optionConnection != NULL && optionConnection->id == aboveTarget) {
                            cur = option;
                            break outer;
                        }
                    }
                }
            }
            printf("chosen %d\n", cur->id);
        }

        
        advance();
    }
    free(potentialConnections);

    printStrungLights();

    // be a good program and clean up our memory after ourselves.
    for (int i = 0; i < 2027; i++) {
        free(lights[i]);
    }
}
