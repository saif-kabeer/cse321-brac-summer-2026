

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct {
    int n;
} GenArgs;

typedef struct {
    long long *seq;
    int n;
    int *queries;
    int num_queries;
    long long *results;
} SearchArgs;

void *generate_fibonacci(void *arg)
{
    GenArgs *a = (GenArgs *)arg;
    int n = a->n;

    long long *seq = (long long *)malloc((n + 1) * sizeof(long long));
    if (seq == NULL) {
        perror("malloc failed");
        pthread_exit(NULL);
    }

    for (int i = 0; i <= n; i++) {
        if (i == 0)
            seq[i] = 0;
        else if (i == 1)
            seq[i] = 1;
        else
            seq[i] = seq[i - 1] + seq[i - 2];
    }

    pthread_exit((void *)seq);
}

void *search_fibonacci(void *arg)
{
    SearchArgs *a = (SearchArgs *)arg;

    for (int i = 0; i < a->num_queries; i++) {
        int idx = a->queries[i];
        if (idx >= 0 && idx <= a->n)
            a->results[i] = a->seq[idx];
        else
            a->results[i] = -1;
    }

    pthread_exit(NULL);
}

int main(void)
{
    int n;

    printf("Enter the term of fibonacci sequence:\n");
    if (scanf("%d", &n) != 1) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }
    if (n < 0 || n > 40) {
        fprintf(stderr, "n must be in the range 0 <= n <= 40.\n");
        return 1;
    }

    pthread_t gen_tid;
    GenArgs gargs = { n };
    long long *seq = NULL;

    pthread_create(&gen_tid, NULL, generate_fibonacci, &gargs);
    pthread_join(gen_tid, (void **)&seq);

    if (seq == NULL) {
        fprintf(stderr, "Failed to generate Fibonacci sequence.\n");
        return 1;
    }

    int num_queries;
    printf("How many numbers you are willing to search?:\n");
    if (scanf("%d", &num_queries) != 1 || num_queries <= 0) {
        fprintf(stderr, "The number of searches must be greater than 0.\n");
        free(seq);
        return 1;
    }

    int *queries = (int *)malloc(num_queries * sizeof(int));
    long long *results = (long long *)malloc(num_queries * sizeof(long long));
    if (queries == NULL || results == NULL) {
        perror("malloc failed");
        free(seq); free(queries); free(results);
        return 1;
    }

    for (int i = 0; i < num_queries; i++) {
        printf("Enter search %d:\n", i + 1);
        if (scanf("%d", &queries[i]) != 1) {
            fprintf(stderr, "Search indices must be integers.\n");
            free(seq); free(queries); free(results);
            return 1;
        }
    }

    pthread_t search_tid;
    SearchArgs sargs = { seq, n, queries, num_queries, results };
    pthread_create(&search_tid, NULL, search_fibonacci, &sargs);
    pthread_join(search_tid, NULL);

    for (int i = 0; i <= n; i++)
        printf("a[%d] = %lld\n", i, seq[i]);

    for (int i = 0; i < num_queries; i++)
        printf("result of search #%d = %lld\n", i + 1, results[i]);

    free(seq);
    free(queries);
    free(results);

    return 0;
}
