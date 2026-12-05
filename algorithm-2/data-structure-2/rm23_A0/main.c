#include <stdlib.h>
#include <stdio.h>

/* Structs */

typedef struct teddy_machine{
    unsigned int id;
    unsigned int probability;

    struct teddy_machine *next;
    struct teddy_machine *previous;
} teddy_machine;

/* List functions */

void cria_maquina(teddy_machine *list,unsigned int machines) {
    teddy_machine *aux;

    for (unsigned int i = 2; i <= machines; i++) {
        teddy_machine *tmp = malloc(sizeof(struct teddy_machine));

        if (tmp == NULL) return;

        tmp->id = i;
        tmp->probability = 5;

        if (i == 2) {
            tmp->next = list;
            tmp->previous = list;
            list->next = tmp;
        } else {
            aux->next = tmp;
            tmp->previous = aux;
            tmp->next = list;
        }
        list->previous = tmp;
        aux = tmp;
    }
    return;
}

teddy_machine* create_list (unsigned int machines){ 
    teddy_machine *maquina = malloc(sizeof(struct teddy_machine));

    if (maquina == NULL) {
        printf("Alocamento deu erro!!");
        return NULL;
    }

    maquina->id = 1;
    maquina->probability = 5;
    maquina->next = maquina;
    maquina->previous = maquina;

    if (machines > 1) cria_maquina(maquina, machines);
    return maquina;
}

teddy_machine* select_machine (teddy_machine *list, unsigned int place){
    teddy_machine *tmp = list;
    unsigned int i = 0;

    if (!list) return NULL;

    while (i < place) {
        tmp = tmp->next;
        i++;
    }
    return tmp;
}

teddy_machine* remove_machine (teddy_machine *list, teddy_machine *remove) {
    teddy_machine *aux = list;
    if (!list) return NULL;

    if (list == list->next) {
        free(list);
        return NULL;
    } else if (remove == list) {
        aux = list->next;
    }

    remove->previous->next = remove->next;
    remove->next->previous = remove->previous;
    free(remove);

    return aux;
}

void destroy_list (teddy_machine *list){
    while ((list = remove_machine(list, list))){}
}

/* Randomization functions */

unsigned int get_place(unsigned int machines){
    return rand() % machines;
}

unsigned int get_attempt(){
    return rand() % 100 + 1;
}

/* Printing functions */

void print_attempt(teddy_machine *machine, unsigned int attempt){

    if (attempt <= machine->probability) printf("O URSO DA MAQUINA %u [FOI] OBTIDO!\n", machine->id);
    else printf("O URSO DA MAQUINA %u [NAO FOI] OBTIDO!\n", machine->id);
}
void print_available_machines(teddy_machine *list){

    if (!list) printf("NAO HA MAQUINAS DISPONIVEIS!\n");
    else{
        teddy_machine *i = list;
        do {
            printf("PROBABILIDADE DA MAQUINA %u: %u\n", i->id, i->probability);
            i = (teddy_machine*) i->next;
        } while((i) && (i != list));
    }

}

/* Main function */

int main(int argc, char *argv[]){
    unsigned int machines, rounds, seed;
    int rv = 0;

    if (argc != 4) rv = -1;
    else {
        machines = atoi(argv[1]);
        if (!machines) rv = -2;
        else {
            rounds = atoi(argv[2]);
            if (!rounds) rv = -3;
            else {
                seed = atoi(argv[3]);
                if (!seed) rv = -4;
            }
        }
    }

    if (rv){
        printf("USO: main [NR. DE MAQUINAS] [NR. DE RODADAS] [SEMENTE DE RAND.]\n");
        return rv;
    }

    teddy_machine *list = create_list(machines);
    srand(seed);
    teddy_machine *aux;

    unsigned int machine_place, machine_attempt;
    for (unsigned int r = 0; r < rounds; r++){
        if (list) {
            printf("\n============================ ROUND %u ============================\n", r+1);
            machine_place = get_place(machines); /* Define a localiza��o da m�quina da rodada, n�o considera m�quinas sem urso */
            machine_attempt = get_attempt(); /* Define a tentativa da rodada; se for menor ou igual � probabilidade da m�quina selecionada, o urso foi pego */

            /* INSTRU��O: Implemente a l�gica do seu programa aqui */
            /* INSTRU��O: Utilize a fun��o "print_attempt" antes do "print_available_machines"! */
            aux = select_machine(list, machine_place);
            print_attempt(aux, machine_attempt);
            if (machine_attempt <= aux->probability) {
                list = remove_machine(list, aux);
            } else {
                aux->probability += 2;
            }

            print_available_machines(list);

            printf("==================================================================\n");
        } else {
            break;
        }
    }

    destroy_list(list);
    return 0;
}
