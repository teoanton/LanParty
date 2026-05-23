#include "header.h"

int main(int argc, char* argv[])
{
    if (argc < 4)
        return 1;

    FILE *f1 = fopen(argv[1], "r"), *f2 = fopen(argv[2], "r"), *f3 = fopen(argv[3], "w");
    int v[5], n_echipe;

    //citesc setarile pt taskuri din c.in
    for (int i = 0; i < 5; i++)
        fscanf(f1, "%d", &v[i]);

    Team* lista = NULL;
    fscanf(f2, "%d", &n_echipe);
    //populez lista cu echipele
    for (int i = 0; i < n_echipe; i++)
        inserare_echipa(&lista, f2);

    //elimin pana la putere de 2
    if (v[0] == 1)
    {
        int tgt = calc_putere(n_echipe);
        while (n_echipe > tgt)
        {
            float min = 1000.0;
            Team* it = lista;
            //minim pct pt eliminare
            while (it)
            {
                if (it->teamPoints < min)
                    min = it->teamPoints;
                it = it->next;
            }

            //elimin
            Team *x = lista, *prev = NULL;
            while (x)
            {
                if (x->teamPoints == min)
                {
                    if (prev == NULL)
                        lista = x->next;
                    else
                        prev->next = x->next;

                    free(x->teamName);
                    for (int j = 0; j < x->playerNumb; j++)
                    {
                        free(x->players[j].firstName);
                        free(x->players[j].secondName);
                    }
                    free(x->players);
                    free(x);

                    n_echipe--;
                    break;
                }
                prev = x;
                x = x->next;
            }
        }
    }

    //pun in fisier echipele ramase
    Team* p = lista;
    while (p)
    {
        fprintf(f3, "%s\n", p->teamName);
        p = p->next;
    }

    Team* lista_top8 = NULL;

    if (v[1] == 1)
    {
        Queue* coada_meciuri = createQueue();
        Node* stiva_castigatori = NULL;

        //pun echipele ramase in coada de turneu
        Team* q = lista;
        while(q)
        {
            enQueue(coada_meciuri, q);
            q = q->next;
        }

        int runda = 1;
        while (n_echipe > 1)
        {
            fprintf(f3, "\n--- ROUND NO:%d\n", runda);
            //dequeue la 2 echipe sa concureze
            while (!isQueueEmpty(coada_meciuri))
            {
                Team* t1 = deQueue(coada_meciuri);
                Team* t2 = deQueue(coada_meciuri);
                //afisare meci
                fprintf(f3, "%-33s-%33s\n", t1->teamName, t2->teamName);

                //bonus la castigator si push la echipa
                if (t1->teamPoints > t2->teamPoints)
                {
                    punctbonus(t1);
                    push(&stiva_castigatori, t1);

                    //free la pierzator
                    free(t2->teamName);
                    for (int j = 0; j < t2->playerNumb; j++)
                    {
                        free(t2->players[j].firstName);
                        free(t2->players[j].secondName);
                    }
                    free(t2->players);
                    free(t2);
                }
                else
                {
                    punctbonus(t2);
                    push(&stiva_castigatori, t2);

                    //free la pierzator
                    free(t1->teamName);
                    for (int j = 0; j < t1->playerNumb; j++)
                    {
                        free(t1->players[j].firstName);
                        free(t1->players[j].secondName);
                    }
                    free(t1->players);
                    free(t1);
                }
            }

            fprintf(f3, "\nWINNERS OF ROUND NO:%d\n", runda);
            n_echipe /= 2;

            //iau castigatorii din stiva si ii pun in coada de invingatori
            while (!isStackEmpty(stiva_castigatori))
            {
                Team* c = pop(&stiva_castigatori);
                fprintf(f3, "%-34s-  %.2f\n", c->teamName, c->teamPoints);
                enQueue(coada_meciuri, c);

                //daca am ajuns la runda unde raman fix 8 echipe, le salvez in lista speciala
                if (n_echipe == 8)
                {
                    adauga_in_lista(&lista_top8, c);
                }
            }
            runda++;
        }

        //eliberez si campioana ramasa din coada la final de tot
        Team* champ = deQueue(coada_meciuri);
        if(champ != NULL)
        {
            free(champ->teamName);
            free(champ);
        }
        free(coada_meciuri);
    }

    if (v[2] == 1)
    {
        fprintf(f3, "\nTOP 8 TEAMS:\n");
        BSTNode* root_bst = NULL;

        Team* temp = lista_top8;
        while (temp != NULL)
        {
            root_bst = insert_bst(root_bst, temp);
            temp = temp->next;
        }

        afis(root_bst, f3);
    }


    fclose(f1);
    fclose(f2);
    fclose(f3);

    return 0;
}
