#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include "common_threads.h"

//
// Here, you have to write (almost) ALL the code. Oh no!
// How can you show that a thread does not starve
// when attempting to acquire this mutex you build?
//
// 实现：Morris 算法（Downey《The Little Book of Semaphores》4.3 节）。
// 两个"房间"、两道闸门：
//   - 线程先进 room1 排队；
//   - 一批线程依次穿过 t1 进入 room2；当 room1 空了，最后一个人关上 t1、打开 t2；
//   - room2 里的线程依次通过 t2 进入临界区；room2 空了，再重新打开 t1 放下一批。
// 新来的线程只能进 room1，而 room1 要等当前这一批全部做完才会放行，
// 所以任何正在等的线程都不会被后来者无限次插队 —— 不会饿死。
//

typedef struct __ns_mutex_t {     // 注：原骨架少了 struct，无法编译
    int room1;          // 在 room1 等待的线程数
    int room2;          // 在 room2 等待的线程数
    sem_t mutex;        // 保护 room1
    sem_t t1;           // 第一道闸门，初值 1（打开）
    sem_t t2;           // 第二道闸门，初值 0（关闭）
} ns_mutex_t;

void ns_mutex_init(ns_mutex_t *m) {
    m->room1 = 0;
    m->room2 = 0;
    Sem_init(&m->mutex, 1);
    Sem_init(&m->t1, 1);
    Sem_init(&m->t2, 0);
}

void ns_mutex_acquire(ns_mutex_t *m) {
    Sem_wait(&m->mutex);
    m->room1++;                 // 进入 room1
    Sem_post(&m->mutex);

    Sem_wait(&m->t1);           // 穿过第一道闸门
    m->room2++;                 // 进入 room2（持有 t1，所以 room2 受 t1 保护）
    Sem_wait(&m->mutex);
    m->room1--;
    if (m->room1 == 0) {        // 我是这一批最后一个：关 t1，开 t2
        Sem_post(&m->mutex);
        Sem_post(&m->t2);
    } else {                    // 后面还有人：把 t1 传给下一个
        Sem_post(&m->mutex);
        Sem_post(&m->t1);
    }

    Sem_wait(&m->t2);           // 穿过第二道闸门
    m->room2--;                 // 持有 t2，所以安全
    // 返回后进入临界区（仍持有 t2）
}

void ns_mutex_release(ns_mutex_t *m) {
    // 注：common_threads.h 的宏自带分号，if/else 必须加花括号
    if (m->room2 == 0) {        // 这一批全部完成：重新打开 t1 放下一批
        Sem_post(&m->t1);
    } else {                    // room2 还有人：把 t2 传给下一个
        Sem_post(&m->t2);
    }
}

//
// 测试：N 个线程各自获取锁 loops 次。
// 用全局计数 cs_count 记录临界区总共被进入了多少次。
// 线程开始等锁时记下 cs_count，进入后再看一次，差值就是
// "我等待期间有多少次别人抢在我前面进去了"（bypass）。
// 对无饥饿锁，这个值应该有一个和线程数 N 相关的上界，不会随 loops 增长；
// 用普通 pthread mutex 对比（mode=1），可以看到它可能大得多。
//

ns_mutex_t m;
pthread_mutex_t pm = PTHREAD_MUTEX_INITIALIZER;
int mode = 0;          // 0 = ns_mutex, 1 = pthread mutex（对照组）
int loops;
int counter = 0;       // 被保护的共享数据
int cs_count = 0;      // 临界区被进入的总次数

typedef struct __tinfo_t {
    int id;
    int max_bypass;    // 最坏情况下被插队的次数
} tinfo_t;

static void lock(void)   { if (mode == 0) { ns_mutex_acquire(&m); } else { Pthread_mutex_lock(&pm); } }
static void unlock(void) { if (mode == 0) { ns_mutex_release(&m); } else { Pthread_mutex_unlock(&pm); } }

void *worker(void *arg) {
    tinfo_t *t = (tinfo_t *) arg;
    t->max_bypass = 0;
    for (int i = 0; i < loops; i++) {
        int before = __atomic_load_n(&cs_count, __ATOMIC_SEQ_CST);
        lock();
        int bypass = cs_count - before;   // 我等待期间别人进入了几次
        if (bypass > t->max_bypass)
            t->max_bypass = bypass;
        cs_count++;
        counter++;
        unlock();
    }
    return NULL;
}

// 用法: ./mutex-nostarve <num_threads> <loops> [mode]
//   mode 0（默认）= 本文件实现的无饥饿锁；mode 1 = pthread mutex 对照
int main(int argc, char *argv[]) {
    assert(argc == 3 || argc == 4);
    int num_threads = atoi(argv[1]);
    loops = atoi(argv[2]);
    if (argc == 4) mode = atoi(argv[3]);
    assert(num_threads > 0 && loops > 0);

    pthread_t p[num_threads];
    tinfo_t t[num_threads];

    printf("parent: begin (%s, %d threads, %d loops)\n",
           mode == 0 ? "ns_mutex" : "pthread_mutex", num_threads, loops);
    ns_mutex_init(&m);

    for (int i = 0; i < num_threads; i++) {
        t[i].id = i;
        Pthread_create(&p[i], NULL, worker, &t[i]);
    }
    for (int i = 0; i < num_threads; i++)
        Pthread_join(p[i], NULL);

    int worst = 0;
    for (int i = 0; i < num_threads; i++) {
        printf("thread %d: max bypass = %d\n", t[i].id, t[i].max_bypass);
        if (t[i].max_bypass > worst) worst = t[i].max_bypass;
    }
    printf("worst-case bypass = %d\n", worst);
    printf("parent: end (counter = %d, expected %d)\n",
           counter, num_threads * loops);
    return 0;
}
