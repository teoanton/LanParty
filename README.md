Structura proiectului:
header.h - definitiile structurilor de date
functii.c - implementarea functiilor
main.c - rezolvarea proiectului
Makefile - faciliteaza compilarea

TASK 1:
a. Se citesc datele participantilor din fisier si se creeaza o lista de echipe, inserandu-le la inceputul listei.
b. Punctajul initial al unei echipe este calculat ca media aritmetica a punctajelor individuale ale membrilor.
c. Deoarece turneul necesita un numar de echipe care sa fie putere a lui 2, se elimina echipele cu cel mai mic punctaj din lista.
d. Se elibereaza structurile echipelor eliminate din memorie, pentru eficienta.

TASK 2:
a. Echipele ramase sunt adaugate intr-o coada. In fiecare runda, sunt extrase cate doua echipe pentru a concura.
b. Echipa castigatoare fiecarui meci primeste un punct bonus la fiecare jucator, se recalculeaza punctajul echipei (1.b), iar echipa este salvata intr-o stiva.
c. Echipele invinse sunt eliberate din memorie.
d. La finalul fiecarei runde, castigatorii sunt extrasi din stiva si adaugati inapoi in coada pentru runda urmatoare.
e. Cand in turneu raman exact 8 echipe, se salveaza copiile acestora intr-o lista separata, pentru urmatorul task.

TASK 3:
a. Se creeaza un arbore binar de cautare (BST), cu cele 8 echipe salvate anterior.
b. Echipele sunt inserate in functie de punctajul obtinut. Daca cele doua echipe au punctaje egale, se insereaza in ordine alfabetica a numelor echipelor.
c. Arborele este parcurs in ordine DRS pentru a genera clasamentul final.

COMPILARE SI RULARE:
make build
make run
./checker.sh
