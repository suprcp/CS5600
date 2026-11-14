#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include "common_threads.h"

sem_t s; 

void *child(void *arg) {
    sleep(1);          // 题目要求：让 child 晚一点，确认 parent 真的在等
    printf("child\n");
    Sem_post(&s);      // child 完成，发信号
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t p;
    printf("parent: begin\n");
    Sem_init(&s, 0);   // 初值 0：一开始没有资源可给
    Pthread_create(&p, NULL, child, NULL);
    Sem_wait(&s);      // 等 child 结束
    printf("parent: end\n");
    return 0;
}
