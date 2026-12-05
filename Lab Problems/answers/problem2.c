

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <unistd.h>

#define BREAD   0
#define CHEESE  1
#define LETTUCE 2

static const char *ING_NAME[3]   = { "Bread", "Cheese", "Lettuce" };
static const char *MAKER_NAME[3] = { "A", "B", "C" };

static int   ingredient1;
static int   ingredient2;
static int   target_maker;

static pthread_mutex_t table_mutex;
static sem_t maker_sem[3];
static sem_t supplier_sem;

static int N;

void *supplier(void *arg)
{
    (void)arg;
    for (int round = 0; round < N; round++) {

        int m = rand() % 3;

        int first = -1, second = -1;
        for (int ing = 0; ing < 3; ing++) {
            if (ing == m) continue;
            if (first == -1) first = ing;
            else             second = ing;
        }

        pthread_mutex_lock(&table_mutex);
        ingredient1  = first;
        ingredient2  = second;
        target_maker = m;
        printf("Supplier places: %s and %s\n",
               ING_NAME[first], ING_NAME[second]);
        pthread_mutex_unlock(&table_mutex);

        sem_post(&maker_sem[m]);
        sem_wait(&supplier_sem);

        if (round < N - 1)
            printf("\n");
    }
    pthread_exit(NULL);
}

void *maker(void *arg)
{
    int id = *(int *)arg;

    while (1) {
        sem_wait(&maker_sem[id]);

        pthread_mutex_lock(&table_mutex);
        printf("Maker %s picks up %s and %s\n",
               MAKER_NAME[id], ING_NAME[ingredient1], ING_NAME[ingredient2]);
        printf("Maker %s is making the sandwich...\n", MAKER_NAME[id]);
        printf("Maker %s finished making the sandwich and eats it\n",
               MAKER_NAME[id]);
        printf("Maker %s signals Supplier\n", MAKER_NAME[id]);
        pthread_mutex_unlock(&table_mutex);

        sem_post(&supplier_sem);
    }
    return NULL;
}

int main(void)
{

    if (scanf("%d", &N) != 1 || N <= 0) {
        fprintf(stderr, "N must be a positive integer.\n");
        return 1;
    }

    srand((unsigned)time(NULL));

    pthread_mutex_init(&table_mutex, NULL);
    sem_init(&supplier_sem, 0, 0);
    for (int i = 0; i < 3; i++)
        sem_init(&maker_sem[i], 0, 0);

    pthread_t maker_tid[3];
    int ids[3] = { 0, 1, 2 };
    for (int i = 0; i < 3; i++)
        pthread_create(&maker_tid[i], NULL, maker, &ids[i]);

    pthread_t supplier_tid;
    pthread_create(&supplier_tid, NULL, supplier, NULL);
    pthread_join(supplier_tid, NULL);

    for (int i = 0; i < 3; i++)
        pthread_cancel(maker_tid[i]);
    for (int i = 0; i < 3; i++)
        pthread_join(maker_tid[i], NULL);

    pthread_mutex_destroy(&table_mutex);
    sem_destroy(&supplier_sem);
    for (int i = 0; i < 3; i++)
        sem_destroy(&maker_sem[i]);

    return 0;
}
