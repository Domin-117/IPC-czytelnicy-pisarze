#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <time.h>

#define N 5
#define K 3
#define KEY 98765

struct dzielo_t {
    int autor_pid;
    char tekst[32];
};

struct bib_t {
    int czyt_cnt;
    int role[N];
    int liczniki[K];
    bool zajete[K];
    bool czytal_to[N][K];
    struct dzielo_t polka[K];
};

void wej_czyt(void) {
    printf("[%d] wej_czyt()\n", getpid());
}

void wyj_czyt(void) {
    printf("[%d] wyj_czyt()\n", getpid());
}

void wej_pis(void) {
    printf("[%d] wej_pis()\n", getpid());
}

void wyj_pis(void) {
    printf("[%d] wyj_pis()\n", getpid());
}

void czeka_na_pub(void) {
    printf("[%d] czeka_na_pub()\n", getpid());
}

void jest_pis(void) {
    printf("[%d] jest_pis()\n", getpid());
}

void jest_czyt(void) {
    printf("[%d] jest_czyt()\n", getpid());
}

void s_op(int id, int num, int op) {
    struct sembuf sb = {num, op, 0};
    semop(id, &sb, 1);
}

int main(void) {
    srand((unsigned int)(time(NULL) ^ getpid()));
    semctl(semget(KEY, 1, 0), 0, IPC_RMID, 0);
    shmctl(shmget(KEY, 1, 0), IPC_RMID, NULL);

    int shmid = shmget(KEY, sizeof(struct bib_t), IPC_CREAT | 0600);
    struct bib_t *b = (struct bib_t *)shmat(shmid, NULL, 0);
    b->czyt_cnt =0;
    for (int i=0; i<K; i++) {
        b->zajete[i] = false;
        b->liczniki[i] = 0;
    }
    for (int i =0; i<N; i++) {
        b->role[i]= (i%2);
        for (int j=0; j<K; j++) {
            b->czytal_to[i][j] = false;
        }
    }
    int sem = semget(KEY, 4, IPC_CREAT | 0600);
    semctl(sem, 0, SETVAL, 1);
    semctl(sem, 1, SETVAL, 1);
    semctl(sem, 2, SETVAL, K);
    semctl(sem, 3, SETVAL, 1);

    for (int i =0; i<N; i++) {
        if (fork() == 0) {
            int p_idx=i;
            int rola =b->role[p_idx];
            while (1) {
                sleep((unsigned int)(rand() % 2 + 1));
                if (rand()%10< 3) {
                    rola = 1-rola;
                    b->role[p_idx] = rola;
                    if (rola ==1) {
                        jest_pis();
                    } else {
                        jest_czyt();
                    }
                }
                if (rola ==0) {
                    s_op(sem, 0, -1);
                    b->czyt_cnt++;
                    if (b->czyt_cnt == 1) {
                        s_op(sem, 1, -1);
                    }
                    s_op(sem, 0, 1);
                    wej_czyt();



                    s_op(sem, 3, -1);
                    for (int j = 0; j < K; j++) {
                        if (b->zajete[j] && !b->czytal_to[p_idx][j]) {
                            printf("[%d] Czytam dzielo\n", getpid());
                            b->czytal_to[p_idx][j] = true;
                            b->liczniki[j]--;

                            if (b->liczniki[j] == 0) {
                                b->zajete[j] = false;
                                s_op(sem, 2, 1);
                            }
                            break;
                        }
                    }
                    s_op(sem, 3, 1);
                    wyj_czyt();

                    s_op(sem, 0, -1);
                    b->czyt_cnt--;
                    if (b->czyt_cnt == 0) {
                        s_op(sem, 1, 1);
                    }
                    s_op(sem, 0, 1);
                    for (int j=0; j< K; j++) {
                        b->czytal_to[p_idx][j] = false;
                    }

                } else {
                    s_op(sem, 1, -1);
                    wej_pis();

                    s_op(sem, 3, -1);
                    for (int j= 0; j<K; j++) {
                        if (b->zajete[j] && !b->czytal_to[p_idx][j]) {
                            printf("[%d] Pisarz czyta\n", getpid());
                            b->czytal_to[p_idx][j] = true;
                            b->liczniki[j]--;


                            if (b->liczniki[j] == 0) {
                                b->zajete[j]= false;
                                s_op(sem, 2, 1);
                            }
                            break;
                        }
                    }
                    s_op(sem, 3, 1);
                    wyj_pis();
                    s_op(sem, 1, 1);
                    int val = semctl(sem, 2, GETVAL);
                    if (val == 0) {
                        czeka_na_pub();
                    }
                    s_op(sem, 2, -1);
                    s_op(sem, 3, -1);
                    int slot = -1;
                    for (int j =0; j<K; j++) {
                        if (!b->zajete[j]) {
                            slot=j;
                            break;
                        }
                    }

                    if (slot != -1) {
                        int num_czyt= 0;
                        for (int r = 0; r <N; r++) {
                            if (b->role[r] == 0) {
                                num_czyt++;
                            }
                        }
                        if (num_czyt > 0) {
                            b->polka[slot].autor_pid = getpid();
                            b->liczniki[slot] = num_czyt;
                            b->zajete[slot] = true;

                            printf("[%d] Opublikowal dzielo\n", getpid());
                        } else {
                            s_op(sem, 2, 1);
                        }
                    }
                    s_op(sem, 3, 1);


                    for (int j = 0; j<K; j++) {
                        b->czytal_to[p_idx][j] = false;
                    }
                }
            }
            exit(EXIT_SUCCESS);
        }
    }

    for (int i = 0; i < N; i++) {
        wait(NULL);
    }

    shmdt((void *)b);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(sem, 0, IPC_RMID, 0);

    return EXIT_SUCCESS;
}