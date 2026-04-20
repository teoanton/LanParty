#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Player {
    char* firstName;
    char* secondName;
    int points;
};
typedef struct Player Player;

struct Team
{
    char* teamName;
    int playerNumb;
    Player* players;
    float teamPoints;
    struct Team* next;
};
typedef struct Team Team;

void sterge_bsn(char *s)
{
    int i = strlen(s) - 1;
    while(i >= 0 && (s[i] == ' ' || s[i] == '\n')) {
        s[i] = '\0';
        i--;
    }
}

float medie_pct(Team* e)
{
    float s = 0;
    int i;
    for (i = 0; i < e->playerNumb; i++)
    {
        s += e->players[i].points;
    }
    return (float)s / e->playerNumb;
}

void inserare_echipa(Team** cap, FILE* f)
{
    Team* nou = (Team*)malloc(sizeof(Team));
    char aux[100];
    int i;

    if (fscanf(f, "%d ", &nou->playerNumb) != 1)
        return;
    fgets(aux, 100, f);
    sterge_bsn(aux);

    nou->teamName = (char*)malloc((strlen(aux) + 1) * sizeof(char));
    strcpy(nou->teamName, aux);

    nou->players = (Player*)malloc(nou->playerNumb * sizeof(Player));

    for (i = 0; i < nou->playerNumb; i++)
    {
        char fn[50], sn[50];
        fscanf(f, "%s %s %d", fn, sn, &nou->players[i].points);

        nou->players[i].firstName = (char*)malloc((strlen(fn) + 1) * sizeof(char));
        strcpy(nou->players[i].firstName, fn);

        nou->players[i].secondName = (char*)malloc((strlen(sn) + 1) * sizeof(char));
        strcpy(nou->players[i].secondName, sn);
    }

    nou->teamPoints = medie_pct(nou);
    nou->next = *cap;
    *cap = nou;
}

int calc_putere(int n)
{
    int p = 1;
    while (p * 2 <= n) p *= 2;
    return p;
}

int main(int argc, char* argv[])
{
    if (argc < 4) return 1;

    FILE *f1 = fopen(argv[1], "r");
    FILE *f2 = fopen(argv[2], "r");
    FILE *f3 = fopen(argv[3], "w");

    int v[5], i, n_echipe;
    for (i = 0; i < 5; i++) fscanf(f1, "%d", &v[i]);

    Team* lista = NULL;
    fscanf(f2, "%d", &n_echipe);

    for (i = 0; i < n_echipe; i++)
    {
        inserare_echipa(&lista, f2);
    }

    if (v[0] == 1)
    {
        int target = calc_putere(n_echipe);
        while (n_echipe > target)
        {
            float min = lista->teamPoints;
            Team* t = lista;
            while (t)
            {
                if (t->teamPoints < min)
                    min = t->teamPoints;
                t = t->next;
            }

            Team *curr = lista, *prev = NULL;
            while (curr)
            {
                if (curr->teamPoints == min)
                {
                    if (prev == NULL)
                        lista = curr->next;
                    else prev->next = curr->next;

                    free(curr->teamName);
                    free(curr->players);
                    free(curr);

                    n_echipe--;
                    break;
                }
                prev = curr;
                curr = curr->next;
            }
        }
    }

    Team* p = lista;
    while (p)
    {
        fprintf(f3, "%s\n", p->teamName);
        p = p->next;
    }

    fclose(f1);
    fclose(f2);
    fclose(f3);


    return 0;
}
