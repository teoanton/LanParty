#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Player {
    char* firstName;
    char* secondName;
    int points;
};
typedef struct Player Player;

struct Team {
    char* teamName;
    int playerNumb;
    Player* players;
    float teamPoints;
    struct Team* next;
};
typedef struct Team Team;

struct Node {
    Team* val;
    struct Node* next;
};
typedef struct Node Node;

struct Queue {
    Node *front, *rear;
};
typedef struct Queue Queue;

struct BSTNode {
    Team* val;
    struct BSTNode *left, *right;
};
typedef struct BSTNode BSTNode;

void adauga_in_lista(Team** cap, Team* t);

BSTNode* nod_nou_bst(Team* t);

BSTNode* insert_bst(BSTNode* nod, Team* t);

void afis(BSTNode* root, FILE* f);

void sterge_bsn(char *s);

float medie_pct(Team* e);

void inserare_echipa(Team** cap, FILE* f);

int calc_putere(int n);

void punctbonus(Team* t);

void push(Node** top, Team* v);

Team* pop(Node** top);

int isStackEmpty(Node* top);

Queue* createQueue();

void enQueue(Queue* q, Team* v);

Team* deQueue(Queue* q);

int isQueueEmpty(Queue* q);
