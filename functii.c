#include "header.h"

//curat lista de spatii/newline
void sterge_bsn(char *s)
{
    int i = strlen(s) - 1;
    while(i >= 0 && (s[i] == ' ' || s[i] == '\n')) {
        s[i] = '\0';
        i--;
    }
}

//media punctelor jucatorilor
float medie_pct(Team* e)
{
    float s = 0;
    for (int i = 0; i < e->playerNumb; i++)
    {
        s += e->players[i].points;
    }
    return (float)s / e->playerNumb;
}

//citire din fisier si inserare in lista la cap
void inserare_echipa(Team** cap, FILE* f)
{
    Team* nou = (Team*)malloc(sizeof(Team));
    char aux[100];
    //citesc cati jucatori are echipa
    if (fscanf(f, "%d ", &nou->playerNumb) != 1)
        return;
    //numele echipei
    fgets(aux, 100, f);
    sterge_bsn(aux);
    nou->teamName = (char*)malloc((strlen(aux) + 1) * sizeof(char));
    strcpy(nou->teamName, aux);

    //alocare spatiu pt jucatori
    nou->players = (Player*)malloc(nou->playerNumb * sizeof(Player));
    for (int i = 0; i < nou->playerNumb; i++)
    {
        char fn[50], sn[50];
        fscanf(f, "%s %s %d", fn, sn, &nou->players[i].points);
        nou->players[i].firstName = (char*)malloc((strlen(fn) + 1) * sizeof(char));
        strcpy(nou->players[i].firstName, fn);

        nou->players[i].secondName = (char*)malloc((strlen(sn) + 1) * sizeof(char));
        strcpy(nou->players[i].secondName, sn);
    }
    //calculez media echipei
    nou->teamPoints = medie_pct(nou);
    //inserez la inceput
    nou->next = *cap;
    *cap = nou;
}

int calc_putere(int n)
{
    int p = 1;
    while (p * 2 <= n)
        p *= 2;
    return p;
}

//fct pt stiva
void push(Node** top, Team* v)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->val = v;
    newNode->next = *top;
    *top = newNode;
}

Team* pop(Node** top)
{
    if (*top == NULL)return NULL;
    Node* temp = *top;
    Team* aux = temp->val;
    *top = (*top)->next;
    free(temp);
    return aux;
}

int isStackEmpty(Node* top)
{
    return top == NULL;
}

//fct pt coada
Queue* createQueue()
{
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->rear = NULL;
    return q;
}


void enQueue(Queue* q, Team* v)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->val = v;
    newNode->next = NULL;
    if (q->rear == NULL)
        q->rear = newNode;
    else
    {
        (q->rear)->next = newNode;
        q->rear = newNode;
    }
    if (q->front == NULL)
        q->front = q->rear;
}

Team* deQueue(Queue* q)
{
    if (q->front == NULL)
        return NULL;
    Node* aux = q->front;
    Team* d = aux->val;
    q->front = (q->front)->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(aux);
    return d;
}

int isQueueEmpty(Queue* q)
{
    return q->front == NULL;
}

//punct bonus daca echipa castiga
void punctbonus(Team* t)
{
    for (int i = 0; i < t->playerNumb; i++)
        t->players[i].points++;
    t->teamPoints = medie_pct(t);
}

//adaug o copie a echipei in o lista
void adauga_in_lista(Team** cap, Team* t)
{
    Team* nou = (Team*)malloc(sizeof(Team));
    nou->teamName = (char*)malloc((strlen(t->teamName) + 1)* sizeof(char));
    strcpy(nou->teamName, t->teamName);
    nou->teamPoints = t->teamPoints;
    nou->playerNumb = t->playerNumb;
    nou->players = NULL;
    nou->next = *cap;
    *cap = nou;
}

BSTNode* nod_nou_bst(Team* t)
{
    BSTNode* nou = (BSTNode*)malloc(sizeof(BSTNode));
    nou->val = t;
    nou->left = nou->right = NULL;
    return nou;
}

BSTNode* insert_bst(BSTNode* nod, Team* t) {
    if (nod == NULL)
        return nod_nou_bst(t);

    //ordonez dupa pct
    if (t->teamPoints < nod->val->teamPoints)
    {
        nod->left = insert_bst(nod->left, t);
    }
    else if (t->teamPoints > nod->val->teamPoints)
    {
        nod->right = insert_bst(nod->right, t);
    }
    else {
        //ordonare daca pct sunt egale
        if (strcmp(t->teamName, nod->val->teamName) < 0)
        {
            nod->left = insert_bst(nod->left, t);
        } else
        {
            nod->right = insert_bst(nod->right, t);
        }
    }
    return nod;
}

void afis(BSTNode* root, FILE* f)
{
    if (root == NULL)
        return;
    afis(root->right, f);
    fprintf(f, "%-34s-  %.2f\n", root->val->teamName, root->val->teamPoints);
    afis(root->left, f);
}
