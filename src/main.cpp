/*
 * My-Async-Profiler
 * 阶段 1：最简单的采样器
 *
 * 目标：
 *   - 注册 SIGPROF 信号处理器
 *   - 用 setitimer 定时中断
 *   - 打印当前 PC 地址
 *
 * 编译：
 *   g++ -std=c++11 -o simple_profiler main.cpp
 *
 * 运行：
 *   ./simple_profiler 5
 */

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>
#include <ucontext.h>
#include <ctime>

// 全局统计
static int sample_count = 0;
static int duration = 5;  // 默认采样 5 秒

// SIGPROF 信号处理器
void sigprof_handler(int sig, siginfo_t* info, void* ucontext) {
    // 获取当前 PC 地址
    ucontext_t* ctx = (ucontext_t*)ucontext;

    // x86_64: PC 在 REG_RIP 寄存器
    // 注意：寄存器编号在不同平台可能不同
    unsigned long pc = ctx->uc_mcontext.gregs[REG_RIP];

    // 打印地址（简单的十六进制）
    // 注意：信号处理器中只能调用异步信号安全函数
    // printf 不是异步信号安全的，但用于演示目的
    char buf[64];
    int len = snprintf(buf, sizeof(buf), "%d: %lx\n", sample_count++, pc);
    write(STDOUT_FILENO, buf, len);

    // 如果采样够了，停止定时器
    if (sample_count >= 100) {
        struct itimerval timer = {0};
        setitimer(ITIMER_PROF, &timer, NULL);
    }
}

int main(int argc, char** argv) {
    printf("=== 最简单的采样器 ===\n");

    if (argc > 1) {
        duration = atoi(argv[1]);
    }
    printf("采样时长: %d 秒\n", duration);
    printf("采样频率: 约 100 Hz (每秒 100 次)\n\n");

    // 1. 注册信号处理器
    struct sigaction sa;
    sa.sa_sigaction = sigprof_handler;
    sa.sa_flags = SA_RESTART | SA_SIGINFO;
    sigemptyset(&sa.sa_mask);

    if (sigaction(SIGPROF, &sa, NULL) < 0) {
        perror("sigaction failed");
        return 1;
    }

    printf("信号处理器已注册\n");

    // 2. 设置定时器
    // ITIMER_PROF: 当进程在用户态或内核态执行时递减
    // 适合 CPU 采样
    struct itimerval timer;
    timer.it_interval.tv_sec = 0;
    timer.it_interval.tv_usec = 10000;  // 10ms = 100 Hz
    timer.it_value = timer.it_interval;

    if (setitimer(ITIMER_PROF, &timer, NULL) < 0) {
        perror("setitimer failed");
        return 1;
    }

    printf("定时器已启动\n");
    printf("\n开始采样...\n");

    // 3. 做一些 CPU 密集的工作（模拟被采样的程序）
    volatile long count = 0;
    time_t start = time(NULL);

    while (time(NULL) - start < duration) {
        // 斐波那契计算
        long a = 0, b = 1;
        for (int i = 0; i < 30; i++) {
            long temp = a + b;
            a = b;
            b = temp;
        }
        count++;
    }

    printf("\n\n=== 采样结束 ===\n");
    printf("总样本数: %d\n", sample_count);
    printf("计算次数: %ld\n", count);

    return 0;
}
